// Emulation of the PC-98 text screen (80x25) the original used for HUD messages via
// gotoxy()/cprintf(). Text persists until overwritten, exactly like text VRAM.
// Rows keep the original numbering; rows on the enlarged 3D view are drawn lower down
// (textDisplayRow).

import type { VectorRenderer } from '../render/vector';
import { Color } from '../render/vector';
import { drawTextAt } from '../render/font';
import { textDisplayRow } from '../render/view3d';

export const TEXT_COLS = 80;
export const TEXT_ROWS = 25;

export class TextScreen {
  private rows: string[][] = [];
  /** Per-cell color (an extension: the original text screen here was all one color). */
  private colors: Color[][] = [];

  constructor() {
    this.clear();
  }

  clear(): void {
    this.rows = Array.from({ length: TEXT_ROWS }, () => new Array<string>(TEXT_COLS).fill(' '));
    this.colors = Array.from({ length: TEXT_ROWS }, () => new Array<Color>(TEXT_COLS).fill(Color.Green));
  }

  /**
   * Column (1-based) that centers `len` characters on the screen center (x = 320, the
   * sight's axis). Exact for even lengths; odd lengths sit half a cell left, as the
   * original's own centered messages do (e.g. 17 characters at column 0x20).
   */
  static centerCol(len: number): number {
    return TEXT_COLS / 2 + 1 - Math.ceil(len / 2);
  }

  /** Write text centered on the screen. */
  putCentered(row: number, text: string, color: Color = Color.Green): void {
    this.put(TextScreen.centerCol(text.length), row, text, color);
  }

  /** Write text at (col, row), 1-based like gotoxy(). */
  put(col: number, row: number, text: string, color: Color = Color.Green): void {
    const r = this.rows[row - 1];
    const cr = this.colors[row - 1];
    if (!r) return;
    for (let i = 0; i < text.length; i++) {
      const c = col - 1 + i;
      if (c >= 0 && c < TEXT_COLS) {
        r[c] = text[i];
        cr[c] = color;
      }
    }
  }

  draw(r: VectorRenderer, brightness = 0.95): void {
    for (let row = 0; row < TEXT_ROWS; row++) {
      const line = this.rows[row];
      const cols = this.colors[row];
      // Draw runs of non-space characters of one color.
      let start = -1;
      for (let c = 0; c <= TEXT_COLS; c++) {
        const ch = c < TEXT_COLS ? line[c] : ' ';
        if (start >= 0 && (ch === ' ' || cols[c] !== cols[start])) {
          drawTextAt(r, start + 1, textDisplayRow(row + 1), line.slice(start, c).join(''), brightness, cols[start]);
          start = -1;
        }
        if (ch !== ' ' && start < 0) start = c;
      }
    }
  }
}
