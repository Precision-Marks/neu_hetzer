// Stroke (vector) font. Glyphs are polylines on a 4x6 grid (x right, y down).
// Each glyph string: polylines separated by ';', points "x,y" separated by spaces.

import { Color } from './vector';

/** Anything that takes line segments (the VectorRenderer, the touch-control overlay). */
export interface LineSink {
  line(x1: number, y1: number, x2: number, y2: number, brightness?: number, color?: Color): void;
  /** Optional bright spot where the beam dwells or crosses itself. */
  vertex?(x: number, y: number, brightness?: number, color?: Color): void;
}

const GLYPHS: Record<string, string> = {
  A: '0,6 0,2 2,0 4,2 4,6; 0,4 4,4',
  B: '0,3 0,0 3,0 4,1 4,2 3,3 0,3 0,6 3,6 4,5 4,4 3,3',
  C: '4,0 0,0 0,6 4,6',
  D: '0,0 0,6 2,6 4,4 4,2 2,0 0,0',
  E: '4,0 0,0 0,6 4,6; 0,3 3,3',
  F: '4,0 0,0 0,6; 0,3 3,3',
  G: '4,1 4,0 0,0 0,6 4,6 4,3 2,3',
  H: '0,0 0,6; 4,0 4,6; 0,3 4,3',
  I: '1,0 3,0; 2,0 2,6; 1,6 3,6',
  J: '4,0 4,6 2,6 0,4',
  K: '0,0 0,6; 4,0 0,3 4,6',
  L: '0,0 0,6 4,6',
  M: '0,6 0,0 2,2 4,0 4,6',
  N: '0,6 0,0 4,6 4,0',
  O: '0,0 4,0 4,6 0,6 0,0',
  P: '0,6 0,0 4,0 4,3 0,3',
  Q: '0,0 4,0 4,4 2,6 0,6 0,0; 2,4 4,6',
  R: '0,6 0,0 4,0 4,3 0,3; 1,3 4,6',
  S: '4,0 0,0 0,3 4,3 4,6 0,6',
  T: '0,0 4,0; 2,0 2,6',
  U: '0,0 0,6 4,6 4,0',
  V: '0,0 2,6 4,0',
  W: '0,0 0,6 2,4 4,6 4,0',
  X: '0,0 4,6; 4,0 0,6',
  Y: '0,0 2,2 4,0; 2,2 2,6',
  Z: '0,0 4,0 0,6 4,6',
  '0': '0,0 4,0 4,6 0,6 0,0; 4,0 0,6',
  '1': '1,1 2,0 2,6; 1,6 3,6',
  '2': '0,0 4,0 4,3 0,3 0,6 4,6',
  '3': '0,0 4,0 4,6 0,6; 1,3 4,3',
  '4': '0,0 0,3 4,3; 4,0 4,6',
  '5': '4,0 0,0 0,3 4,3 4,6 0,6',
  '6': '4,0 0,0 0,6 4,6 4,3 0,3',
  '7': '0,0 4,0 4,6',
  '8': '0,0 4,0 4,6 0,6 0,0; 0,3 4,3',
  '9': '4,3 0,3 0,0 4,0 4,6 0,6',
  '!': '2,0 2,4; 2,5.6 2,6',
  '*': '2,1 2,5; 0,2 4,4; 0,4 4,2',
  '.': '2,5.6 2,6',
  ':': '2,1.6 2,2; 2,4.6 2,5',
  '-': '1,3 3,3',
  '+': '2,1 2,5; 0,3 4,3',
  '%': '0,6 4,0; 0,0 1,0 1,1 0,1 0,0; 3,5 4,5 4,6 3,6 3,5',
  "'": '2,0 2,1.5',
  '/': '0,6 4,0',
  '?': '0,1 0,0 4,0 4,3 2,3 2,4; 2,5.6 2,6',
  ',': '2,5 1,7',
  '(': '3,0 1,2 1,4 3,6',
  ')': '1,0 3,2 3,4 1,6',
  '=': '0,2 4,2; 0,4 4,4',
  '>': '0,0 4,3 0,6',
  '<': '4,0 0,3 4,6',
  '^': '0,3 2,0 4,3',
  _: '0,6 4,6',
  '↑': '2,6 2,0; 0,2 2,0 4,2',
  '↓': '2,0 2,6; 0,4 2,6 4,4',
  // Horizontal arrows are inset so that '←→' does not read as one double arrow.
  '←': '3.5,3 0.5,3; 2,1.5 0.5,3 2,4.5',
  '→': '0.5,3 3.5,3; 2,1.5 3.5,3 2,4.5',
  // Turret buttons of the touch controls; inset like the arrows so that '◁▷' stays apart.
  '◁': '3.5,0.5 0.5,3 3.5,5.5 3.5,0.5',
  '▷': '0.5,0.5 3.5,3 0.5,5.5 0.5,0.5',
};

type Polyline = number[]; // flat x,y list
/** Point where a vector beam would glow brighter: [x, y, relative brightness]. */
type HotPoint = [number, number, number];

// On a vector monitor the beam lingers where a stroke starts and ends and where it turns,
// and lines that cross are drawn twice; those points light up brighter. Strokes are drawn
// at FONT_BASE of the requested brightness, and a hot point adds up to the rest, so the
// brightest points reach the full brightness and never go past the phosphor color.
export const FONT_BASE = 0.7;
const END_WEIGHT = 1;
const CORNER_WEIGHT = 0.6;
const CROSS_WEIGHT = 0.6;

/** Stroke ends, corners and crossings of a glyph (computed once, at load time). */
function hotPoints(polylines: Polyline[]): HotPoint[] {
  const pts = new Map<string, HotPoint>();
  const add = (x: number, y: number, w: number): void => {
    const k = `${x.toFixed(3)},${y.toFixed(3)}`;
    const p = pts.get(k);
    if (!p || p[2] < w) pts.set(k, [x, y, w]);
  };
  const segs: number[][] = [];
  for (const pl of polylines) {
    const n = pl.length / 2;
    // A closed outline ('O', '0') has no visible start, so it is all corners.
    const closed = n > 2 && pl[0] === pl[pl.length - 2] && pl[1] === pl[pl.length - 1];
    for (let i = 0; i < n; i++) {
      const end = !closed && (i === 0 || i === n - 1);
      add(pl[2 * i], pl[2 * i + 1], end ? END_WEIGHT : CORNER_WEIGHT);
      if (i > 0) segs.push([pl[2 * i - 2], pl[2 * i - 1], pl[2 * i], pl[2 * i + 1]]);
    }
  }
  for (let i = 0; i < segs.length; i++) {
    for (let j = i + 1; j < segs.length; j++) {
      const [ax, ay, bx, by] = segs[i];
      const [cx, cy, dx, dy] = segs[j];
      const den = (bx - ax) * (dy - cy) - (by - ay) * (dx - cx);
      if (den === 0) continue; // parallel
      const t = ((cx - ax) * (dy - cy) - (cy - ay) * (dx - cx)) / den;
      const u = ((cx - ax) * (by - ay) - (cy - ay) * (bx - ax)) / den;
      if (t < 0 || t > 1 || u < 0 || u > 1) continue;
      add(ax + (bx - ax) * t, ay + (by - ay) * t, CROSS_WEIGHT);
    }
  }
  return [...pts.values()];
}

interface Glyph {
  lines: Polyline[];
  hot: HotPoint[];
}

const COMPILED = new Map<string, Glyph>();
for (const [ch, def] of Object.entries(GLYPHS)) {
  const lines = def.split(';').map((pl) =>
    pl
      .trim()
      .split(/\s+/)
      .flatMap((p) => p.split(',').map(Number)),
  );
  COMPILED.set(ch, { lines, hot: hotPoints(lines) });
}

/** Text cell of the original PC-98 text screen. */
export const CELL_W = 8;
export const CELL_H = 16;

// Glyph placement inside a cell: 4x6 grid scaled to 6x12 px, offset (1, 2).
const GX = 1.5;
const GY = 2.0;
const OX = 1;
const OY = 2;

/** Draw text with its cell's top-left at logical (x, y). `scale` enlarges the cell. */
export function drawText(
  r: LineSink,
  x: number,
  y: number,
  text: string,
  brightness = 1,
  color: Color = Color.Green,
  scale = 1,
): void {
  let cx = x;
  for (const ch of text.toUpperCase()) {
    const glyph = COMPILED.get(ch);
    if (glyph) {
      for (const pl of glyph.lines) {
        for (let i = 0; i + 3 < pl.length; i += 2) {
          r.line(
            cx + (OX + pl[i] * GX) * scale,
            y + (OY + pl[i + 1] * GY) * scale,
            cx + (OX + pl[i + 2] * GX) * scale,
            y + (OY + pl[i + 3] * GY) * scale,
            brightness * FONT_BASE,
            color,
          );
        }
      }
      if (r.vertex) {
        for (const [px, py, w] of glyph.hot) {
          r.vertex(cx + (OX + px * GX) * scale, y + (OY + py * GY) * scale, brightness * (1 - FONT_BASE) * w, color);
        }
      }
    }
    cx += CELL_W * scale;
  }
}

/** Draw text at an original text-screen position (gotoxy: column and row start at 1). */
export function drawTextAt(
  r: LineSink,
  col: number,
  row: number,
  text: string,
  brightness = 1,
  color: Color = Color.Green,
): void {
  drawText(r, (col - 1) * CELL_W, (row - 1) * CELL_H, text, brightness, color);
}
