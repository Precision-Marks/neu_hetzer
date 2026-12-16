// 3D view: view transform, projection and clipping, following the original pipeline
// (see docs/analysis.md 2.3) with floating point math and runtime model rotation.

import { cos256, sin256 } from '../core/angle';
import { VectorRenderer, Color, SCREEN_W, SCREEN_H } from './vector';
import { CELL_H } from './font';

export interface Model {
  /** Vertices as [forward, up, left] in world units (forward = object heading). */
  verts: number[][];
  edges: number[][];
  /** Faces for hidden line removal (not in the original data; see modelFaces.ts). */
  faces?: number[][];
}

/** 3D viewport on screen (original view coords x -128..127, y -64..63, scaled by 2). */
export const VIEW = {
  left: 64,
  right: 574,
  top: 128,
  bottom: 382,
  cx: 320,
  cy: 254,
};

/**
 * The 3D view is enlarged to the full screen width, keeping its aspect ratio (a change:
 * the original drew it 512x256 in the middle of the 640x400 screen). View drawing keeps
 * the original coordinates (VIEW and everything drawn inside it); beginView() makes the
 * renderer map them to the screen. The top edge stays at y = 128, under the radar.
 */
export const VIEW_SCALE = SCREEN_W / 512;
const VIEW_OX = -VIEW.left * VIEW_SCALE;
const VIEW_OY = VIEW.top - VIEW.top * VIEW_SCALE;

/** Draw in the original view coordinates until endView(). */
export function beginView(r: VectorRenderer): void {
  r.setTransform(VIEW_SCALE, VIEW_OX, VIEW_OY);
}

export function endView(r: VectorRenderer): void {
  r.setTransform();
}

/**
 * Frame around the enlarged 3D view, in screen coordinates (original 0x3f,0x7f-0x240,399).
 * As in the original, it runs to the bottom of the screen, leaving a strip below the
 * clipped view (original 382-399, here 446-463) where the bottom text rows sit.
 */
export function drawViewFrame(r: VectorRenderer, brightness = 0.85): void {
  r.rect(0.5, VIEW.top - 1, SCREEN_W - 0.5, SCREEN_H - 1, brightness);
}

/** First text row that lies on the 3D view (y >= 128). */
const VIEW_FIRST_ROW = VIEW.top / CELL_H + 1;
/** Text rows on the whole display (16 px cells, without the view's enlargement). */
export const DISPLAY_ROWS = SCREEN_H / CELL_H;

/**
 * Screen row for an original text row. Rows on the 3D view move down with the enlarged
 * view, so that messages keep their place relative to it (row 12 above the sight, etc.).
 */
export function textDisplayRow(row: number): number {
  if (row < VIEW_FIRST_ROW) return row;
  const center = VIEW.top + ((row - 0.5) * CELL_H - VIEW.top) * VIEW_SCALE;
  return Math.min(DISPLAY_ROWS, Math.floor(center / CELL_H) + 1);
}

/** Projection scale: screen offset = 2 * 128 * X / Z. */
export const PROJ = 256;
/** Near clip plane distance (original z' = 8 in depth/32 units). */
export const NEAR = 256;

export class Camera {
  /** View (turret) direction, 256 units. */
  viewAngle = 64;
  /** Added to every object's height; negative while the camera is lifted (heli drop). */
  heightOffset = 0;

  private ca = 1;
  private sa = 0;

  /** Call once per frame after changing viewAngle. */
  update(): void {
    const a = this.viewAngle - 64;
    this.ca = cos256(a);
    this.sa = sin256(a);
  }

  /** Lateral (right positive) coordinate of a player-relative world point. */
  lateral(x: number, y: number): number {
    return this.ca * x + this.sa * y;
  }

  /** Depth (forward positive) coordinate of a player-relative world point. */
  depth(x: number, y: number): number {
    return -this.sa * x + this.ca * y;
  }
}

/** Brightness by depth, after the original 16-color mode (palette 1..6 = green 15..10). */
export function depthBrightness(depth: number): number {
  const d = depth / 32;
  const idx = Math.min(6, Math.max(1, (d - 16) / 32));
  // Original range 15/15 .. 10/15, stretched a little for the vector-monitor look.
  return 1 - ((idx - 1) / 5) * 0.55;
}

/** True if a point (object center) passes the original visibility test. */
export function inViewCone(cam: Camera, x: number, y: number): boolean {
  const lat = cam.lateral(x, y);
  const dep = cam.depth(x, y);
  return dep > 0x7f && Math.abs(lat) < 0x1d1f && Math.abs(lat) <= dep + 0x140;
}

// Scratch buffers for transformed vertices.
let bufX = new Float64Array(64);
let bufY = new Float64Array(64);
let bufZ = new Float64Array(64);

function ensure(n: number): void {
  if (bufX.length < n) {
    bufX = new Float64Array(n);
    bufY = new Float64Array(n);
    bufZ = new Float64Array(n);
  }
}

/**
 * Receiver of transformed models in place of direct drawing (hidden line removal).
 * xs, ys, zs hold the view-space vertices; they are scratch buffers, valid only during
 * the call.
 */
export interface ModelSink {
  addModel(model: Model, xs: Float64Array, ys: Float64Array, zs: Float64Array, bright: number, color: Color): void;
}

let modelSink: ModelSink | null = null;

/** Send models drawn by drawModel() to `sink` instead of the renderer (null: draw them). */
export function setModelSink(sink: ModelSink | null): void {
  modelSink = sink;
}

export interface DrawOpts {
  /** Extra height in world units (e.g. heli altitude). */
  yOffset?: number;
  /** Override brightness (default: by depth). */
  brightness?: number;
  color?: Color;
  /** Skip the object-center visibility test (explosion debris). */
  noCull?: boolean;
}

/**
 * Draw a wireframe model at player-relative position (x, y) with the given heading.
 * Returns true if the model passed the visibility test (was drawn).
 */
export function drawModel(
  r: VectorRenderer,
  cam: Camera,
  model: Model,
  x: number,
  y: number,
  heading: number,
  opts: DrawOpts = {},
): boolean {
  if (!opts.noCull && !inViewCone(cam, x, y)) return false;
  const centerDepth = cam.depth(x, y);
  const bright = opts.brightness ?? depthBrightness(centerDepth);
  const color = opts.color ?? Color.Green;
  const ch = cos256(heading);
  const sh = sin256(heading);
  const yoff = (opts.yOffset ?? 0) + cam.heightOffset;
  const n = model.verts.length;
  ensure(n);
  for (let i = 0; i < n; i++) {
    const [f, u, l] = model.verts[i];
    const wx = x + f * ch - l * sh;
    const wy = y + f * sh + l * ch;
    bufX[i] = cam.lateral(wx, wy);
    bufZ[i] = cam.depth(wx, wy);
    bufY[i] = u + yoff;
  }
  if (modelSink) {
    modelSink.addModel(model, bufX, bufY, bufZ, bright, color);
    return true;
  }
  for (const [a, b] of model.edges) {
    drawEdge3(r, bufX[a], bufY[a], bufZ[a], bufX[b], bufY[b], bufZ[b], bright, color);
  }
  return true;
}

/** Draw a 3D segment in view space (X right, Y up, Z forward) with near and viewport clipping. */
export function drawEdge3(
  r: VectorRenderer,
  x1: number, y1: number, z1: number,
  x2: number, y2: number, z2: number,
  bright: number,
  color: Color,
): void {
  if (z1 < NEAR && z2 < NEAR) return;
  if (z1 < NEAR) {
    const t = (NEAR - z1) / (z2 - z1);
    x1 += (x2 - x1) * t; y1 += (y2 - y1) * t; z1 = NEAR;
  } else if (z2 < NEAR) {
    const t = (NEAR - z2) / (z1 - z2);
    x2 += (x1 - x2) * t; y2 += (y1 - y2) * t; z2 = NEAR;
  }
  const sx1 = VIEW.cx + (PROJ * x1) / z1;
  const sy1 = VIEW.cy - (PROJ * y1) / z1;
  const sx2 = VIEW.cx + (PROJ * x2) / z2;
  const sy2 = VIEW.cy - (PROJ * y2) / z2;
  viewLine(r, sx1, sy1, sx2, sy2, bright, color);
}

/** Project a view-space point to the screen; null if behind the near plane. */
export function project(x: number, y: number, z: number): { sx: number; sy: number } | null {
  if (z < NEAR) return null;
  return { sx: VIEW.cx + (PROJ * x) / z, sy: VIEW.cy - (PROJ * y) / z };
}

/** Screen-space line clipped to the 3D viewport (Liang-Barsky). */
export function viewLine(
  r: VectorRenderer,
  x1: number, y1: number, x2: number, y2: number,
  bright = 1,
  color: Color = Color.Green,
): void {
  const dx = x2 - x1;
  const dy = y2 - y1;
  let t0 = 0;
  let t1 = 1;
  const p = [-dx, dx, -dy, dy];
  const q = [x1 - VIEW.left, VIEW.right - x1, y1 - VIEW.top, VIEW.bottom - y1];
  for (let i = 0; i < 4; i++) {
    if (p[i] === 0) {
      if (q[i] < 0) return;
    } else {
      const t = q[i] / p[i];
      if (p[i] < 0) {
        if (t > t1) return;
        if (t > t0) t0 = t;
      } else {
        if (t < t0) return;
        if (t < t1) t1 = t;
      }
    }
  }
  r.line(x1 + dx * t0, y1 + dy * t0, x1 + dx * t1, y1 + dy * t1, bright, color);
}
