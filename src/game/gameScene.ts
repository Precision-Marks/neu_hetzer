// Top-level flow: demo (attract mode), play, pause (original main / demo_loop).

import type { Scene } from '../scene';
import { Color, type VectorRenderer } from '../render/vector';
import { Input, IN_FIRE, PAUSE_KEYS } from '../core/input';
import { K, STEP_SEC } from '../core/timing';
import { Game } from './world';
import { TextScreen } from './textScreen';
import { initRound, gameStep, StepResult } from './round';
import { playerTurretInput } from './player';
import { drawGame, hudControlAt, type DrawOptions, type HudState } from '../render/gameRender';
import { Beep } from '../audio/beep';
import { parseFxPreset, spawnImpactFx } from './effects';
import { cos256, sin256 } from '../core/angle';
import { insertEntry, rankFor, MAX_SCORE, type ScoreEntry } from './hiscoreTable';
import { loadInitials, loadLocalScores, saveInitials, saveLocalScores } from './hiscoreStore';
import { InitialsEntry, VIEW_TEXT_FIRST, VIEW_TEXT_LAST, YOUR_TITLE, drawRanking, worldTitle } from './hiscoreScreens';
import { fetchWorld, postWorld, type WorldBoard } from '../net/worldScores';

const CONTROLS_GUIDE = '↑↓←→: MOVE   Z/X: TURRET   SPACE: FIRE';
const START_PROMPT = 'PRESS SPACE TO START';
// Touch screens: the on-screen controls (src/ui/touchControls.ts) instead of the keys.
const CONTROLS_GUIDE_TOUCH = 'STICK: MOVE   ◁ ▷: TURRET';
const START_PROMPT_TOUCH = 'PRESS FIRE TO START';
const FX_TEST_PERIOD = 48;
const COPYRIGHT = 'COPYRIGHT(C) 1989-2026 TAKESHI INOUE';
const PAUSE_MSG = 'PAUSED';
/** Centered on the 80-column text screen, on the original STOPPED row. */
const PAUSE_COL = TextScreen.centerCol(PAUSE_MSG.length);
const PAUSE_ROW = 0x10;
/**
 * Mission layout of the demo after start-up (a change: the original used mission 0, whose
 * single HQ stands straight ahead). Mission 6 has four HQs, two ahead to the left and
 * right, which also send out a BLITZ (the demo stays at level 0, so never a PIKE).
 * After a game over the demo keeps the mission reached, as in the original.
 */
const STARTUP_DEMO_MISSION = 6;
/** Seconds each ranking page stays on screen (docs/hiscore.md). */
const RANK_PAGE_SEC = 6;
/** FIRE does not start a game in the first second of the ranking (no carry-over from the entry). */
const RANK_FIRE_GUARD_SEC = 1;
/** The demo refetches the WORLD HI-SCORE at most this often. */
const WORLD_REFRESH_MS = 5 * 60_000;
/**
 * After this many refetches with no game in between (the demo left running), the demo
 * refetches only every WORLD_IDLE_REFRESH_MS, to spare the API's daily request quota.
 */
const WORLD_IDLE_REFETCHES = 3;
const WORLD_IDLE_REFRESH_MS = 2 * 60 * 60_000;

/** What the scene shows: the game (or demo), the initials entry or the ranking pages. */
type Mode = 'game' | 'entry' | 'ranking';
/** A ranking page; `posted`: the WORLD page right after this player's entry was sent. */
type RankingPage = { kind: 'your'; highlight: number | null } | { kind: 'world'; posted: boolean };

/** localStorage key of the hidden line removal toggle ('1' = on, '0' = off; default on). */
const HIDDEN_LINES_KEY = 'neu_hetzer_hidden_lines';
/** The browser's language is Japanese: picks the language of the hints and the About page. */
const LANG_JA = navigator.language.toLowerCase().startsWith('ja');
/**
 * About page opened by the info icon on the HUD, relative to the game page.
 * tools/aboutPages.ts builds it from README.md / README.en.md.
 */
const ABOUT_URL = LANG_JA ? 'ja/about/' : 'about/';

/** Tooltips of the HUD controls (additions to the original), after the browser's language. */
const HINTS = LANG_JA
  ? {
      score: 'スコア（1 万点で 1 機、以後 10 万点ごとに 1 機増える）',
      lastScore: '前回のゲームのスコア',
      hiScore: 'ハイスコア',
      showRanking: 'ハイスコア。クリックでランキングを表示',
      radar: 'レーダー表示。扇状の部分が砲塔の向き（見ている向き）を表す',
      lives: 'HETZER の残り台数',
      hqDirection: '敵司令部への方向',
      damage: 'ダメージ警告パネル',
      blocked: '衝突警告パネル',
      // What a click does: turn hidden line removal off when it is on, and on when off.
      turnHiddenLinesOff: '陰線処理を OFF にする（すべての線を表示）',
      turnHiddenLinesOn: '陰線処理を ON にする（物体の陰になる線を消す）',
      info: 'このゲームの紹介と遊び方を開く',
      enterFullscreen: '全画面にする',
      exitFullscreen: '全画面を終了（Esc キーでも終了）',
    }
  : {
      score: 'Score (extra tank at 10,000, then every 100,000)',
      lastScore: 'Score of the last game',
      hiScore: 'High score',
      showRanking: 'High score. Click to show the rankings',
      radar: 'Radar. The fan shows where the turret (your view) is facing.',
      lives: 'Spare HETZERs',
      hqDirection: 'Direction to the enemy HQ',
      damage: 'Damage warning panel',
      blocked: 'Collision warning panel',
      turnHiddenLinesOff: 'Turn off hidden line removal (show all lines)',
      turnHiddenLinesOn: 'Turn on hidden line removal (hide lines behind objects)',
      info: 'About this game and how to play',
      enterFullscreen: 'Full screen',
      exitFullscreen: 'Exit full screen (Esc also works)',
    };

export class GameScene implements Scene {
  private beep = new Beep();
  private g = new Game(this.beep);
  private paused = false;
  /** The WEB link was pressed; it opens on release (a press grants no user activation on touch). */
  private infoPressed = false;
  private debug: boolean;
  /** ?noworld=1: scores never enter the WORLD HI-SCORE (the author's own play). */
  private noWorld: boolean;
  /** Debug: input bits forced on every step (?hold=N). */
  private hold = 0;
  /** Debug: spawn impact effects ahead of the player every FX_TEST_PERIOD steps (?fxtest=1). */
  private fxTest = false;
  private fxTestCount = 0;

  private touch: boolean;

  // ---- high scores (docs/hiscore.md) ----
  private mode: Mode = 'game';
  private localScores: ScoreEntry[] = loadLocalScores();
  /** Last WORLD HI-SCORE table fetched (null: none yet; a failed refetch keeps the old one). */
  private world: WorldBoard | null = null;
  private worldFetchedAt = -Infinity;
  /** Demo refetches since the last game started (the first fetch of the session not counted). */
  private demoRefetches = 0;
  /** Started when the last tank is lost; the entry decides with its result. */
  private gameOverFetch: Promise<void> | null = null;
  /** Result of gameOverFetch: undefined while it runs, null when it failed. */
  private gameOverBoard: WorldBoard | null | undefined = undefined;
  private entry: InitialsEntry | null = null;
  private pages: RankingPage[] = [];
  private pageIndex = 0;
  private pageT = 0;
  private rankingT = 0;
  /** State of the POST of this player's entry, and its rank in the reply. */
  private worldPost: 'sending' | 'done' | 'failed' = 'done';
  private worldPostRank: number | null = null;
  private drawOpts: DrawOptions = { hiddenLines: localStorage.getItem(HIDDEN_LINES_KEY) !== '0' };

  constructor(private input: Input, opts: { touch?: boolean } = {}) {
    this.touch = opts.touch ?? false;
    const q = new URLSearchParams(location.search);
    this.debug = q.get('debug') === '1';
    this.noWorld = q.get('noworld') === '1';
    this.g.fxPreset = parseFxPreset(q.get('fx'));
    // ?hlr=1 / ?hlr=0 sets hidden line removal for this visit, without saving it.
    const hlr = q.get('hlr');
    if (hlr === '1' || hlr === '0') this.drawOpts.hiddenLines = hlr === '1';
    input.onAnyKey(() => this.beep.unlock());
    this.g.hiScore = this.localScores[0]?.s ?? 0;
    this.g.mission = STARTUP_DEMO_MISSION;
    this.startDemo();
    if (this.debug) {
      this.hold = Number(q.get('hold') ?? 0);
      this.fxTest = q.get('fxtest') === '1';
      if (q.get('start') === '1') this.startGame();
      // &entry=N: the initials entry for score N; &ranking=1: the demo's ranking pages.
      const entryScore = Number(q.get('entry') ?? 0);
      if (entryScore > 0) {
        this.g.demo = false;
        this.g.score = entryScore;
        void fetchWorld().then((b) => {
          this.gameOverBoard = b;
          this.gameOver();
        });
      } else if (q.get('ranking') === '1') {
        void fetchWorld().then((b) => {
          this.world = b;
          this.showRanking([{ kind: 'your', highlight: null }, { kind: 'world', posted: false }]);
        });
      }
    }
  }

  private resetScore(): void {
    this.g.score = 0;
    this.g.nextExtra = 10000;
  }

  private startDemo(): void {
    const g = this.g;
    this.setMode('game');
    this.refreshWorld();
    g.demo = true;
    initRound(g, true);
    // The score is not cleared here but at the start of a game (startGame), so the last
    // game's score stays on show through the demo.
    g.level = 0;
    g.invincible = false;
    g.lives = 3;
    // Title one row below the original row 9, inside the top of the 3D view.
    g.text.put(0x21, 10, 'HOVER TANK HETZER');
    // Start prompt above the sight (row 12, where the original had PUSH TRIGGER TO START),
    // controls guide below it.
    g.text.putCentered(12, this.touch ? START_PROMPT_TOUCH : START_PROMPT, Color.White);
    g.text.putCentered(21, this.touch ? CONTROLS_GUIDE_TOUCH : CONTROLS_GUIDE, Color.White);
    g.text.putCentered(24, COPYRIGHT, Color.Green);
  }

  private startGame(): void {
    const g = this.g;
    this.setMode('game');
    this.gameOverFetch = null;
    this.demoRefetches = 0;
    g.demo = false;
    g.level = 0;
    g.mission = 0;
    g.invincible = false;
    g.lives = 3;
    this.resetScore();
    initRound(g, true);
  }

  update(): void {
    const g = this.g;
    const pressed = this.input.takePressed();
    const typed = this.input.takeTyped();
    this.beep.step(STEP_SEC);

    if (this.paused) {
      if (pressed.length > 0) {
        this.paused = false;
        g.text.put(PAUSE_COL, PAUSE_ROW, ' '.repeat(PAUSE_MSG.length));
        // Any key resumes.
        if (this.debug && pressed.includes('KeyC')) this.finishRound(StepResult.RoundClear);
        if (this.debug && pressed.includes('KeyU')) g.invincible = !g.invincible;
      }
      return;
    }

    // gameStep (which fades the screen flash) does not run on the high score screens: fade
    // it here, or the flash of the last hit would stay on behind them.
    if (this.mode !== 'game' && g.flashTimer > 0) g.flashTimer = Math.max(0, g.flashTimer - K);

    if (this.mode === 'entry') {
      this.updateEntry(pressed, typed);
      return;
    }
    if (this.mode === 'ranking') {
      this.updateRanking(pressed);
      return;
    }

    const bits = this.input.bits() | this.hold;
    if (g.demo) {
      if (bits & IN_FIRE) {
        this.startGame();
        return;
      }
    } else if (pressed.some((k) => PAUSE_KEYS.includes(k))) {
      this.pause();
      return;
    }

    playerTurretInput(g.player, {
      left: this.input.turretLeft(),
      right: this.input.turretRight(),
    });
    const res = gameStep(g, bits);
    // The last tank is lost: fetch the WORLD HI-SCORE now, while G A M E   O V E R is on
    // screen (about 10 s), so the entry decides with this month's latest table.
    if (!g.demo && g.lives === 0 && this.gameOverFetch === null) {
      this.gameOverBoard = undefined;
      this.gameOverFetch = fetchWorld().then((b) => {
        this.gameOverBoard = b;
        if (b) this.world = b;
        this.worldFetchedAt = performance.now();
      });
    }
    if (res !== StepResult.Continue) this.finishRound(res);
    if (this.fxTest) this.spawnTestImpact();
  }

  /** Pause the game (P / Pause, or the page going to the background or leaving full screen). */
  pause(): void {
    if (this.g.demo || this.paused || this.mode !== 'game') return;
    this.paused = true;
    this.g.text.put(PAUSE_COL, PAUSE_ROW, PAUSE_MSG, Color.White);
  }

  /**
   * HUD controls shown now. The full screen toggle is for desktops only: touch screens go
   * full screen by themselves (see main.ts), and iPhone Safari has no Fullscreen API.
   */
  private get hud(): HudState {
    return {
      blankView: this.mode !== 'game',
      fullscreen: this.touch || !document.fullscreenEnabled ? null : document.fullscreenElement !== null,
    };
  }

  /** In the demo (also during its ranking), the high score on the HUD starts the ranking pages. */
  private get rankingClickable(): boolean {
    return this.g.demo && this.mode !== 'entry';
  }

  tap(x: number, y: number): boolean {
    const control = hudControlAt(x, y, this.hud);
    if (control === 'hiScore' && this.rankingClickable) {
      this.refreshWorld();
      // On the YOUR page, go on to the WORLD page; otherwise start over from YOUR.
      const page = this.mode === 'ranking' ? this.pages[this.pageIndex] : undefined;
      if (page?.kind === 'your' && this.world) this.showRanking([{ kind: 'world', posted: false }]);
      else this.showRanking([{ kind: 'your', highlight: null }, { kind: 'world', posted: false }]);
      return true;
    }
    if (control === 'hiddenLines') {
      const on = !this.drawOpts.hiddenLines;
      this.drawOpts.hiddenLines = on;
      localStorage.setItem(HIDDEN_LINES_KEY, on ? '1' : '0');
      return true;
    }
    if (control === 'info') {
      this.infoPressed = true;
      return true;
    }
    if (control === 'fullscreen') {
      // A mouse press carries user activation, so this can run on press.
      if (document.fullscreenElement) document.exitFullscreen().catch(() => {});
      else document.documentElement.requestFullscreen().catch(() => {});
      return true;
    }
    return false;
  }

  release(x: number, y: number): void {
    if (!this.infoPressed) return;
    this.infoPressed = false;
    if (hudControlAt(x, y, this.hud) === 'info') {
      window.open(ABOUT_URL, '_blank', 'noopener');
    }
  }

  hover(x: number, y: number): { hint: string; clickable: boolean } {
    const hud = this.hud;
    switch (hudControlAt(x, y, hud)) {
      case 'score':
        return { hint: this.g.demo || this.mode !== 'game' ? HINTS.lastScore : HINTS.score, clickable: false };
      case 'hiScore':
        return this.rankingClickable
          ? { hint: HINTS.showRanking, clickable: true }
          : { hint: HINTS.hiScore, clickable: false };
      case 'radar':
        return { hint: HINTS.radar, clickable: false };
      case 'lives':
        return { hint: HINTS.lives, clickable: false };
      case 'hqDirection':
        return { hint: HINTS.hqDirection, clickable: false };
      case 'damage':
        return { hint: HINTS.damage, clickable: false };
      case 'blocked':
        return { hint: HINTS.blocked, clickable: false };
      case 'hiddenLines':
        return { hint: this.drawOpts.hiddenLines ? HINTS.turnHiddenLinesOff : HINTS.turnHiddenLinesOn, clickable: true };
      case 'info':
        return { hint: HINTS.info, clickable: true };
      case 'fullscreen':
        return { hint: hud.fullscreen ? HINTS.exitFullscreen : HINTS.enterFullscreen, clickable: true };
      default:
        return { hint: '', clickable: false };
    }
  }

  /** Alternate armor and hard impacts 1200 units in front of the view. */
  private spawnTestImpact(): void {
    if (this.fxTestCount++ % FX_TEST_PERIOD !== 0) return;
    const g = this.g;
    const p = g.player;
    const x = p.x + cos256(p.viewAngle) * 1200;
    const y = p.y + sin256(p.viewAngle) * 1200;
    const kind = (this.fxTestCount / FX_TEST_PERIOD) & 1 ? 'hard' : 'armor';
    spawnImpactFx(g, x, y, kind);
  }

  private finishRound(res: StepResult): void {
    const g = this.g;
    if (g.demo) {
      this.showRanking([{ kind: 'your', highlight: null }, { kind: 'world', posted: false }]);
      return;
    }
    if (res === StepResult.RoundClear) {
      g.mission++;
      initRound(g, true);
    } else if (g.lives === 0) {
      this.gameOver();
    } else {
      initRound(g, false);
    }
  }

  // ---- high scores (docs/hiscore.md) ----

  /**
   * Switch what the scene shows. The high score screens blank the 3D view and its text
   * rows (G A M E   O V E R, the demo's prompts) and write on the overlay.
   */
  private setMode(mode: Mode): void {
    this.mode = mode;
    this.g.overlay.clear();
    if (mode !== 'game') this.g.text.clearRows(VIEW_TEXT_FIRST, VIEW_TEXT_LAST);
  }

  /**
   * Refetch the WORLD HI-SCORE for the demo's ranking, at most every WORLD_REFRESH_MS, or
   * every WORLD_IDLE_REFRESH_MS once the demo has refetched WORLD_IDLE_REFETCHES times.
   */
  private refreshWorld(): void {
    const now = performance.now();
    const interval = this.demoRefetches >= WORLD_IDLE_REFETCHES ? WORLD_IDLE_REFRESH_MS : WORLD_REFRESH_MS;
    if (now - this.worldFetchedAt < interval) return;
    if (Number.isFinite(this.worldFetchedAt)) this.demoRefetches++;
    this.worldFetchedAt = now;
    void fetchWorld().then((b) => {
      // A failed refetch keeps the table shown so far: the next try may be hours away.
      if (b) this.world = b;
    });
  }

  /** After G A M E   O V E R: the initials entry if the score makes a table, else the demo. */
  private gameOver(): void {
    const score = Math.min(this.g.score, MAX_SCORE);
    // A fetch still running (it times out after 5 s, well within the game over) counts as failed.
    const board = this.gameOverBoard ?? null;
    const localRank = rankFor(this.localScores, score);
    // A debug session (?debug=1: invincibility, round skip, &entry=N) never makes the WORLD
    // table, except on the dev server, whose API is an in-memory store; ?noworld=1 never does.
    const worldOk = board !== null && !this.noWorld && (!this.debug || import.meta.env.DEV);
    const worldRank = worldOk ? rankFor(board.scores, score) : null;
    if (localRank === null && worldRank === null) {
      this.startDemo();
      return;
    }
    this.entry = new InitialsEntry({ score, localRank, worldRank }, loadInitials());
    this.setMode('entry');
    this.entry.draw(this.g.overlay, this.touch);
  }

  private updateEntry(pressed: string[], typed: string[]): void {
    const entry = this.entry;
    if (!entry) return;
    const initials = entry.update(
      { pressed, typed, left: this.input.isDown('ArrowLeft'), right: this.input.isDown('ArrowRight') },
      STEP_SEC,
    );
    if (initials === null) entry.draw(this.g.overlay, this.touch);
    else this.register(initials, entry);
  }

  /**
   * Save the entry in the tables it made and show one of them: the WORLD page when it made
   * the WORLD table (even if it also made YOUR), else the YOUR page.
   */
  private register(initials: string, entry: InitialsEntry): void {
    saveInitials(initials);
    this.entry = null;
    const { score, localRank, worldRank } = entry.info;
    const e: ScoreEntry = { n: initials, s: score };
    const pages: RankingPage[] = [];
    if (localRank !== null) {
      const { list, rank } = insertEntry(this.localScores, e);
      this.localScores = list;
      saveLocalScores(list);
      this.g.hiScore = Math.max(this.g.hiScore, list[0]?.s ?? 0);
      if (worldRank === null) pages.push({ kind: 'your', highlight: rank });
    }
    if (worldRank !== null) {
      this.worldPost = 'sending';
      this.worldPostRank = null;
      void postWorld(e).then((res) => {
        if (!res) {
          this.worldPost = 'failed';
          return;
        }
        this.world = res.board;
        this.worldFetchedAt = performance.now();
        this.worldPostRank = res.rank;
        this.worldPost = 'done';
      });
      pages.push({ kind: 'world', posted: true });
    }
    this.showRanking(pages);
  }

  private showRanking(pages: RankingPage[]): void {
    this.setMode('ranking');
    this.pages = pages;
    this.pageIndex = -1;
    this.rankingT = 0;
    this.nextPage();
  }

  /** Go to the next page that can be shown; the demo once there is none left. */
  private nextPage(): void {
    this.pageT = 0;
    for (this.pageIndex++; this.pageIndex < this.pages.length; this.pageIndex++) {
      const page = this.pages[this.pageIndex];
      // The demo's WORLD page needs a table; the page after an entry shows the POST state.
      if (page.kind === 'your' || page.posted || this.world) {
        this.drawRankingPage();
        return;
      }
    }
    this.startDemo();
  }

  private updateRanking(pressed: string[]): void {
    this.rankingT += STEP_SEC;
    if (this.rankingT >= RANK_FIRE_GUARD_SEC && pressed.includes('Space')) {
      this.startGame();
      return;
    }
    const page = this.pages[this.pageIndex];
    // The WORLD page waits for the POST (it times out after 5 s).
    const waiting = page.kind === 'world' && page.posted && this.worldPost === 'sending';
    if (!waiting) this.pageT += STEP_SEC;
    if (this.pageT >= RANK_PAGE_SEC) this.nextPage();
    else this.drawRankingPage();
  }

  private drawRankingPage(): void {
    const page = this.pages[this.pageIndex];
    const prompt = this.touch ? START_PROMPT_TOUCH : START_PROMPT;
    if (page.kind === 'your') {
      drawRanking(this.g.overlay, {
        title: YOUR_TITLE,
        entries: this.localScores,
        colorOf: (i) => (i === page.highlight ? Color.White : Color.Green),
        prompt,
      });
      return;
    }
    // WORLD: this player's scores in white: the new entry, and the entries also in YOUR
    // HI-SCORE (same initials and score; a stranger's equal entry may match too).
    const yours = new Set(this.localScores.map((e) => `${e.n}:${e.s}`));
    const posted = page.posted ? this.worldPost : null;
    const highlight = posted === 'done' ? this.worldPostRank : null;
    const board = this.world;
    drawRanking(this.g.overlay, {
      title: board ? worldTitle(board.month) : 'WORLD HI-SCORE',
      entries: board?.scores ?? [],
      colorOf: (i, e) => (i === highlight || yours.has(`${e.n}:${e.s}`) ? Color.White : Color.Green),
      message: posted === 'sending' ? 'TRANSMITTING...' : posted === 'failed' ? 'TRANSMISSION FAILED' : undefined,
      prompt,
    });
  }

  draw(r: VectorRenderer): void {
    drawGame(r, this.g, this.drawOpts, this.hud);
    if (this.debug) {
      const g = this.g;
      const p = g.player;
      document.title = JSON.stringify({
        mode: this.mode, f: Math.round(g.frames), st: p.status, heli: g.heli.state, cam: Math.round(g.camHeight),
        pos: [Math.round(p.x), Math.round(p.y)], v: [Math.round(p.vx), Math.round(p.vy)],
        view: Math.round(p.viewAngle), hq: g.hqs.map((h) => h.status), linx: g.linx.length,
        blitz: g.blitz.length, pike: g.pike.length, shells: g.shells.length, lives: g.lives, score: g.score,
      });
    }
  }
}
