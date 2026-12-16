// Initials entry and ranking screens (additions to the original; docs/hiscore.md).
// Both are written on Game.overlay, whose rows are the display's own 16 px rows (the 3D
// view covers rows 9-28), so that the table rows are evenly spaced. The scene blanks the
// 3D view and its text rows meanwhile.

import { Color } from '../render/vector';
import { TABLE_SIZE, type ScoreEntry } from './hiscoreTable';
import { TextColor, TextScreen } from './textScreen';

/** Rows of the text screen (original numbering) on the 3D view, blanked for these screens. */
export const VIEW_TEXT_FIRST = 9;
export const VIEW_TEXT_LAST = 23;

// ---- ranking ----

// Display rows (Game.overlay).
const RANK_TITLE_ROW = 11;
const RANK_FIRST_ROW = 13;
const RANK_ROWS = 10;
/** Three columns of 15 characters, 7 apart, centered on the 80 columns. */
const RANK_FIRST_COL = 11;
const RANK_COL_STEP = 22;
const RANK_MESSAGE_ROW = 17;
const RANK_PROMPT_ROW = 25;
const MONTHS = ['JAN', 'FEB', 'MAR', 'APR', 'MAY', 'JUN', 'JUL', 'AUG', 'SEP', 'OCT', 'NOV', 'DEC'];

export interface RankingView {
  title: string;
  entries: readonly ScoreEntry[];
  /** Color of entry i (empty slots are always dim). */
  colorOf: (i: number, e: ScoreEntry) => TextColor;
  /** Shown instead of the table (TRANSMITTING... and the like). */
  message?: string;
  prompt: string;
}

/** 'WORLD HI-SCORE  DEC.2026' from the board month 2026-12. */
export function worldTitle(month: string): string {
  const [y, m] = month.split('-');
  return `WORLD HI-SCORE  ${MONTHS[Number(m) - 1] ?? '???'}.${y}`;
}

export const YOUR_TITLE = 'YOUR HI-SCORE';

export function drawRanking(text: TextScreen, v: RankingView): void {
  text.clear();
  text.putCentered(RANK_TITLE_ROW, v.title);
  if (v.message) {
    text.putCentered(RANK_MESSAGE_ROW, v.message, Color.White);
  } else {
    for (let i = 0; i < TABLE_SIZE; i++) {
      const e = v.entries[i];
      const col = RANK_FIRST_COL + Math.floor(i / RANK_ROWS) * RANK_COL_STEP;
      const row = RANK_FIRST_ROW + (i % RANK_ROWS);
      const name = e ? e.n : '...';
      const score = String(e ? e.s : 0).padStart(6, '0');
      text.put(col, row, `${String(i + 1).padStart(2)}  ${name}  ${score}`, e ? v.colorOf(i, e) : TextColor.DimGreen);
    }
  }
  text.putCentered(RANK_PROMPT_ROW, v.prompt, Color.White);
}

// ---- initials entry ----

/** Characters of the initials, in the order ← / → cycles through them. */
export const INITIAL_CHARS = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ.';
const SLOTS = 3;
const ENTRY_SEC = 30;
/** Holding ← / →: first repeat after REPEAT_DELAY s, then every REPEAT_INTERVAL s. */
const REPEAT_DELAY = 0.4;
const REPEAT_INTERVAL = 0.1;

// Display rows (Game.overlay).
const ENTRY_TITLE_ROW = 11;
const ENTRY_ASK_ROW = 13;
const ENTRY_INFO_ROW = 15;
const ENTRY_CHARS_ROW = 18;
const ENTRY_CURSOR_ROW = 19;
const ENTRY_GUIDE_ROW = 22;
const ENTRY_TIME_ROW = 24;
/** The three letters, two blanks apart, centered ("A  B  C"). */
const ENTRY_CHARS_COL = TextScreen.centerCol(SLOTS * 3 - 2);

const GUIDE_KEYS = '←→: SELECT   SPACE: ENTER   ↓: BACK   OR TYPE A-Z';
const GUIDE_TOUCH = 'STICK ←→: SELECT   FIRE: ENTER   STICK ↓: BACK';

export interface EntryInfo {
  score: number;
  /** Rank the score takes (0-based), null when it does not make that table. */
  localRank: number | null;
  worldRank: number | null;
}

export interface EntryKeys {
  /** Edge-triggered key codes (Input.takePressed). */
  pressed: readonly string[];
  /** Typed keys (Input.takeTyped). */
  typed: readonly string[];
  left: boolean;
  right: boolean;
}

/** 1ST, 2ND, 3RD, 4TH ... 11TH, 12TH, 13TH ... 21ST. */
export function ordinal(n: number): string {
  const teen = n % 100 >= 11 && n % 100 <= 13;
  const suffix = teen ? 'TH' : (['TH', 'ST', 'ND', 'RD'][n % 10] ?? 'TH');
  return `${n}${suffix}`;
}

export class InitialsEntry {
  private chars: string[];
  private slot = 0;
  private timeLeft = ENTRY_SEC;
  private repeatDir = 0;
  private repeatT = 0;

  constructor(readonly info: EntryInfo, initials: string) {
    this.chars = [...initials].map((c) => (INITIAL_CHARS.includes(c) ? c : 'A'));
  }

  /** Advance by dt seconds; returns the initials once entered, otherwise null. */
  update(keys: EntryKeys, dt: number): string | null {
    for (const k of keys.typed) {
      if (k === 'Enter') return this.result();
      if (k === 'Backspace') this.back();
      else if (k.length === 1 && INITIAL_CHARS.includes(k.toUpperCase())) {
        this.chars[this.slot] = k.toUpperCase();
        if (this.next()) return this.result();
      }
    }
    for (const code of keys.pressed) {
      if (code === 'ArrowLeft') this.cycle(-1);
      else if (code === 'ArrowRight') this.cycle(1);
      else if (code === 'ArrowDown') this.back();
      else if (code === 'Space' && this.next()) return this.result();
    }
    // Auto repeat while ← / → is held (the press itself was handled above).
    const dir = keys.right ? 1 : keys.left ? -1 : 0;
    if (dir !== this.repeatDir) {
      this.repeatDir = dir;
      this.repeatT = REPEAT_DELAY;
    } else if (dir !== 0) {
      this.repeatT -= dt;
      while (this.repeatT <= 0) {
        this.cycle(dir);
        this.repeatT += REPEAT_INTERVAL;
      }
    }
    this.timeLeft -= dt;
    return this.timeLeft <= 0 ? this.result() : null;
  }

  private result(): string {
    return this.chars.join('');
  }

  private cycle(d: number): void {
    const n = INITIAL_CHARS.length;
    const i = INITIAL_CHARS.indexOf(this.chars[this.slot]);
    this.chars[this.slot] = INITIAL_CHARS[(i + d + n) % n];
  }

  /** Move to the next slot; true when the last slot was confirmed. */
  private next(): boolean {
    if (this.slot === SLOTS - 1) return true;
    this.slot++;
    return false;
  }

  private back(): void {
    this.slot = Math.max(0, this.slot - 1);
  }

  draw(text: TextScreen, touch: boolean): void {
    const { score, localRank, worldRank } = this.info;
    text.clear();
    const title = worldRank === 0 ? 'THE GREATEST PANZER COMMANDER IN THE WORLD!' : 'OUTSTANDING, PANZER COMMANDER!';
    text.putCentered(ENTRY_TITLE_ROW, title, Color.White);
    text.putCentered(ENTRY_ASK_ROW, 'ENTER YOUR INITIALS', Color.White);
    let info = `SCORE ${String(score).padStart(6, '0')}`;
    if (worldRank !== null) info += `   WORLD ${ordinal(worldRank + 1)}`;
    if (localRank !== null) info += `   YOUR ${ordinal(localRank + 1)}`;
    text.putCentered(ENTRY_INFO_ROW, info);
    for (let i = 0; i < SLOTS; i++) {
      text.put(ENTRY_CHARS_COL + i * 3, ENTRY_CHARS_ROW, this.chars[i], i === this.slot ? Color.White : Color.Green);
    }
    // The cursor blinks at 2 Hz.
    if (Math.floor(this.timeLeft * 4) % 2 === 0) text.put(ENTRY_CHARS_COL + this.slot * 3, ENTRY_CURSOR_ROW, '^', Color.White);
    text.putCentered(ENTRY_GUIDE_ROW, touch ? GUIDE_TOUCH : GUIDE_KEYS);
    text.putCentered(ENTRY_TIME_ROW, `TIME ${String(Math.max(0, Math.ceil(this.timeLeft))).padStart(2, '0')}`);
  }
}
