// Emulation of the PC-98 text screen (80x25) the original used for HUD messages via
// gotoxy()/cprintf(). Text persists until overwritten, exactly like text VRAM.
// Rows keep the original numbering; rows on the enlarged 3D view are drawn lower down
// (textDisplayRow).
//
// A TextScreen can also be made with the display's own row grid (DISPLAY_ROWS rows, no
// mapping): Game.overlay, for the high score screens, whose tables need evenly spaced
// rows (the enlarged view skips a display row every four text rows).

import type { VectorRenderer } from '../render/vector';
import { Color } from '../render/vector';
import { drawTextAt } from '../render/font';
import { textDisplayRow } from '../render/view3d';

export const TEXT_COLS = 80;
export const TEXT_ROWS = 25;

/**
 * Text colors: the phosphor colors plus a dimmed green (an addition, for the ranking
 * tables of docs/hiscore.md). Color values are TextColor values, so Color.* works here.
 */
export const TextColor = { Green: Color.Green, White: Color.White, DimGreen: 2 } as const;
export type TextColor = (typeof TextColor)[keyof typeof TextColor];
/** Brightness of DimGreen relative to the other text. */
const DIM_FACTOR = 0.45;

export class TextScreen {
  private rows: string[][] = [];
  /** Per-cell color (an extension: the original text screen here was all one color). */
  private colors: TextColor[][] = [];

  /**
   * @param rowCount number of rows
   * @param displayRow display row (1-based) of a row of this screen
   */
  constructor(
    private readonly rowCount = TEXT_ROWS,
    private readonly displayRow: (row: number) => number = textDisplayRow,
  ) {
    this.clear();
  }

  clear(): void {
    this.rows = Array.from({ length: this.rowCount }, () => new Array<string>(TEXT_COLS).fill(' '));
    this.colors = Array.from({ length: this.rowCount }, () => new Array<TextColor>(TEXT_COLS).fill(Color.Green));
  }

  /** Blank rows first..last (1-based, inclusive). */
  clearRows(first: number, last: number): void {
    for (let row = first; row <= last; row++) this.put(1, row, ' '.repeat(TEXT_COLS));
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
  putCentered(row: number, text: string, color: TextColor = Color.Green): void {
    this.put(TextScreen.centerCol(text.length), row, text, color);
  }

  /** Write text at (col, row), 1-based like gotoxy(). */
  put(col: number, row: number, text: string, color: TextColor = Color.Green): void {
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
    for (let row = 0; row < this.rowCount; row++) {
      const line = this.rows[row];
      const cols = this.colors[row];
      // Draw runs of non-space characters of one color.
      let start = -1;
      for (let c = 0; c <= TEXT_COLS; c++) {
        const ch = c < TEXT_COLS ? line[c] : ' ';
        if (start >= 0 && (ch === ' ' || cols[c] !== cols[start])) {
          const color = cols[start];
          const dim = color === TextColor.DimGreen;
          drawTextAt(r, start + 1, this.displayRow(row + 1), line.slice(start, c).join(''),
            dim ? brightness * DIM_FACTOR : brightness, dim ? Color.Green : color);
          start = -1;
        }
        if (ch !== ' ' && start < 0) start = c;
      }
    }
  }
}
