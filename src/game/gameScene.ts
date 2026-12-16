// Top-level flow: demo (attract mode), play, pause (original main / demo_loop).

import type { Scene } from '../scene';
import { Color, type VectorRenderer } from '../render/vector';
import { Input, IN_FIRE } from '../core/input';
import { STEP_SEC } from '../core/timing';
import { Game } from './world';
import { TextScreen } from './textScreen';
import { initRound, gameStep, StepResult } from './round';
import { playerTurretInput } from './player';
import { drawGame, hudControlAt, type DrawOptions, type HudState } from '../render/gameRender';
import { Beep } from '../audio/beep';
import { parseFxPreset, spawnImpactFx } from './effects';
import { cos256, sin256 } from '../core/angle';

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
/** localStorage key of the hidden line removal toggle ('1' = on, '0' = off; default on). */
const HIDDEN_LINES_KEY = 'neu_hetzer_hidden_lines';
/** The browser's language is Japanese: picks the language of the hints and the About page. */
const LANG_JA = navigator.language.toLowerCase().startsWith('ja');
/**
 * About page opened by the WEB link on the HUD (demo and pause only), relative to the game
 * page. tools/aboutPages.ts builds it from README.md / README.en.md.
 */
const WEB_LINK_URL = LANG_JA ? 'ja/about/' : 'about/';

/** Tooltips of the HUD controls (additions to the original), after the browser's language. */
const HINTS = LANG_JA
  ? {
      score: 'スコア（1 万点で 1 機、以後 10 万点ごとに 1 機増える）',
      lastScore: '前回のゲームのスコア',
      hiScore: 'ハイスコア（このブラウザに保存）',
      radar: 'レーダー表示。扇状の部分が砲塔の向き（見ている向き）を表す',
      lives: 'HETZER の残り台数',
      hqDirection: '敵司令部への方向',
      damage: 'ダメージ警告パネル',
      blocked: '衝突警告パネル',
      // What a click does: turn hidden line removal off when it is on, and on when off.
      turnHiddenLinesOff: '陰線処理を OFF にする（すべての線を表示）',
      turnHiddenLinesOn: '陰線処理を ON にする（物体の陰になる線を消す）',
      webLink: 'このゲームの説明を開く',
      enterFullscreen: '全画面にする',
      exitFullscreen: '全画面を終了（Esc キーでも終了）',
    }
  : {
      score: 'Score (extra tank at 10,000, then every 100,000)',
      lastScore: 'Score of the last game',
      hiScore: 'High score (saved in this browser)',
      radar: 'Radar. The fan shows where the turret (your view) is facing.',
      lives: 'Spare HETZERs',
      hqDirection: 'Direction to the enemy HQ',
      damage: 'Damage warning panel',
      blocked: 'Collision warning panel',
      turnHiddenLinesOff: 'Turn off hidden line removal (show all lines)',
      turnHiddenLinesOn: 'Turn on hidden line removal (hide lines behind objects)',
      webLink: "Open this game's description",
      enterFullscreen: 'Full screen',
      exitFullscreen: 'Exit full screen (Esc also works)',
    };

export class GameScene implements Scene {
  private beep = new Beep();
  private g = new Game(this.beep);
  private paused = false;
  /** The WEB link was pressed; it opens on release (a press grants no user activation on touch). */
  private webLinkPressed = false;
  private debug: boolean;
  /** Debug: input bits forced on every step (?hold=N). */
  private hold = 0;
  /** Debug: spawn impact effects ahead of the player every FX_TEST_PERIOD steps (?fxtest=1). */
  private fxTest = false;
  private fxTestCount = 0;

  private touch: boolean;
  private drawOpts: DrawOptions = { hiddenLines: localStorage.getItem(HIDDEN_LINES_KEY) !== '0' };

  constructor(private input: Input, opts: { touch?: boolean } = {}) {
    this.touch = opts.touch ?? false;
    const q = new URLSearchParams(location.search);
    this.debug = q.get('debug') === '1';
    this.g.fxPreset = parseFxPreset(q.get('fx'));
    // ?hlr=1 / ?hlr=0 sets hidden line removal for this visit, without saving it.
    const hlr = q.get('hlr');
    if (hlr === '1' || hlr === '0') this.drawOpts.hiddenLines = hlr === '1';
    input.onAnyKey(() => this.beep.unlock());
    this.g.mission = STARTUP_DEMO_MISSION;
    this.startDemo();
    if (this.debug) {
      this.hold = Number(q.get('hold') ?? 0);
      this.fxTest = q.get('fxtest') === '1';
      if (q.get('start') === '1') this.startGame();
    }
  }

  private resetScore(): void {
    this.g.score = 0;
    this.g.nextExtra = 10000;
  }

  private startDemo(): void {
    const g = this.g;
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

    const bits = this.input.bits() | this.hold;
    if (g.demo) {
      if (bits & IN_FIRE) {
        this.startGame();
        return;
      }
    } else if (pressed.includes('Escape')) {
      this.pause();
      return;
    }

    playerTurretInput(g.player, {
      left: this.input.turretLeft(),
      right: this.input.turretRight(),
    });
    const res = gameStep(g, bits);
    if (res !== StepResult.Continue) this.finishRound(res);
    if (this.fxTest) this.spawnTestImpact();
  }

  /** Pause the game (Esc, or the page going to the background on touch screens). */
  pause(): void {
    if (this.g.demo || this.paused) return;
    this.paused = true;
    this.g.text.put(PAUSE_COL, PAUSE_ROW, PAUSE_MSG, Color.White);
  }

  /**
   * HUD controls shown now. The WEB link is shown in the demo and while paused, not during
   * play (no stray taps). The full screen toggle is for desktops only: touch screens go
   * full screen by themselves (see main.ts), and iPhone Safari has no Fullscreen API.
   */
  private get hud(): HudState {
    return {
      webLink: this.g.demo || this.paused,
      fullscreen: this.touch || !document.fullscreenEnabled ? null : document.fullscreenElement !== null,
    };
  }

  tap(x: number, y: number): boolean {
    const control = hudControlAt(x, y, this.hud);
    if (control === 'hiddenLines') {
      const on = !this.drawOpts.hiddenLines;
      this.drawOpts.hiddenLines = on;
      localStorage.setItem(HIDDEN_LINES_KEY, on ? '1' : '0');
      return true;
    }
    if (control === 'webLink') {
      this.webLinkPressed = true;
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
    if (!this.webLinkPressed) return;
    this.webLinkPressed = false;
    if (hudControlAt(x, y, this.hud) === 'webLink') {
      window.open(WEB_LINK_URL, '_blank', 'noopener');
    }
  }

  hover(x: number, y: number): { hint: string; clickable: boolean } {
    const hud = this.hud;
    switch (hudControlAt(x, y, hud)) {
      case 'score':
        return { hint: this.g.demo ? HINTS.lastScore : HINTS.score, clickable: false };
      case 'hiScore':
        return { hint: HINTS.hiScore, clickable: false };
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
      case 'webLink':
        return { hint: HINTS.webLink, clickable: true };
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
      this.startDemo();
      return;
    }
    if (res === StepResult.RoundClear) {
      g.mission++;
      initRound(g, true);
    } else if (g.lives === 0) {
      this.startDemo();
    } else {
      initRound(g, false);
    }
  }

  draw(r: VectorRenderer): void {
    drawGame(r, this.g, this.drawOpts, this.hud);
    if (this.debug) {
      const g = this.g;
      const p = g.player;
      document.title = JSON.stringify({
        f: Math.round(g.frames), st: p.status, heli: g.heli.state, cam: Math.round(g.camHeight),
        pos: [Math.round(p.x), Math.round(p.y)], v: [Math.round(p.vx), Math.round(p.vy)],
        view: Math.round(p.viewAngle), hq: g.hqs.map((h) => h.status), linx: g.linx.length,
        blitz: g.blitz.length, pike: g.pike.length, shells: g.shells.length, lives: g.lives, score: g.score,
      });
    }
  }
}
