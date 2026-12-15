// Emulation of the PC-98 text screen (80x25) the original used for HUD messages via
// gotoxy()/cprintf(). Text persists until overwritten, exactly like text VRAM.

import type { VectorRenderer } from '../render/vector';
import { Color } from '../render/vector';
import { drawTextAt } from '../render/font';

export const TEXT_COLS = 80;
export const TEXT_ROWS = 25;

export class TextScreen {
  private rows: string[][] = [];
  /** Per-row brightness override (e.g. for highlighting); default 1. */
  constructor() {
    this.clear();
  }

  clear(): void {
    this.rows = Array.from({ length: TEXT_ROWS }, () => new Array<string>(TEXT_COLS).fill(' '));
  }

  /** Write text at (col, row), 1-based like gotoxy(). */
  put(col: number, row: number, text: string): void {
    const r = this.rows[row - 1];
    if (!r) return;
    for (let i = 0; i < text.length; i++) {
      const c = col - 1 + i;
      if (c >= 0 && c < TEXT_COLS) r[c] = text[i];
    }
  }

  draw(r: VectorRenderer, brightness = 0.95): void {
    for (let row = 0; row < TEXT_ROWS; row++) {
      const line = this.rows[row];
      // Draw runs of non-space characters.
      let start = -1;
      for (let c = 0; c <= TEXT_COLS; c++) {
        const ch = c < TEXT_COLS ? line[c] : ' ';
        if (ch !== ' ' && start < 0) start = c;
        if (ch === ' ' && start >= 0) {
          drawTextAt(r, start + 1, row + 1, line.slice(start, c).join(''), brightness, Color.Green);
          start = -1;
        }
      }
    }
  }
}
