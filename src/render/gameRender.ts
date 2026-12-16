// Draws the game screen from the Game state: 3D view, radar, sight and HUD.

import { VectorRenderer, Color } from './vector';
import { VIEW, beginView, endView, drawViewFrame, drawModel, project, setModelSink, type Model } from './view3d';
import { cos256, sin256, wrap256 } from '../core/angle';
import { MODELS, TABLES } from '../data/data';
import { Game, PL_DESTROYED, PL_DOCKING, PL_DROPPING } from '../game/world';
import { DRAW_DIST } from '../game/enemies';
import { heliHeight } from '../game/heli';
import { FxPreset } from '../game/effects';
import { drawEffects } from './effectsRender';
import { HiddenLineRenderer } from './hiddenLine';
import { drawTextAt } from './font';

/** Display options chosen by the player (not part of the game state). */
export interface DrawOptions {
  /** Hide lines behind objects (not in the original). */
  hiddenLines: boolean;
}

const hiddenLine = new HiddenLineRenderer();

const MOUNTAIN_Y = (() => {
  const h = [0x100];
  for (const s of TABLES.mountain_steps) h.push(h[h.length - 1] + 8 * s);
  return h; // 129 entries, periodic (h[128] == h[0])
})();

/** Which HUD controls the scene shows (additions to the original HUD). */
export interface HudState {
  /** Link to the project page (the scene shows it in the demo and while paused only). */
  webLink: boolean;
  /** Full screen toggle: null = hidden, otherwise whether the page is full screen now. */
  fullscreen: boolean | null;
}

/** Draws the game screen with the HUD controls in `hud`. */
export function drawGame(r: VectorRenderer, g: Game, opts: DrawOptions, hud: HudState): void {
  const cam = g.cam;
  cam.viewAngle = g.player.viewAngle;
  cam.heightOffset = g.camHeight / 4;
  cam.update();

  // Frames: 3D view and radar.
  drawViewFrame(r);
  // Radar top edge on the original pixel row 0, whose center is y = 0.5; at y = 0 half
  // of the beam would fall off the top of the screen.
  r.rect(RADAR_LEFT, 0.5, RADAR_RIGHT, RADAR_BOTTOM, 0.85);

  // Everything on the 3D view is drawn in the original view coordinates.
  beginView(r);
  // With hidden line removal, the mountains and models are collected and drawn together;
  // the impact effects stay in front of everything.
  const hl = opts.hiddenLines ? hiddenLine : null;
  if (hl) {
    hl.begin();
    setModelSink(hl);
  }
  drawMountains(r, g, hl);
  drawObjects(r, g);
  if (hl) {
    setModelSink(null);
    hl.flush(r);
  }
  drawImpactEffects(r, g);
  drawVelocityMarker(r, g);
  drawSight(r, g);
  if (g.player.status === PL_DESTROYED) drawCracks(r, g);
  endView(r);

  drawRadar(r, g);
  drawLives(r, g);
  drawCheckbox(r, CHECKBOX_COL, CHECKBOX_ROW, CHECKBOX_LABEL, opts.hiddenLines);
  if (hud.webLink) drawWebLink(r, WEB_LINK_COL, WEB_LINK_ROW);
  if (hud.fullscreen !== null) drawFullscreenToggle(r, FULLSCREEN_COL, FULLSCREEN_ROW, hud.fullscreen);

  g.text.put(1, 1, String(Math.min(999999, g.score)).padStart(6, '0'));
  g.text.put(74, 1, String(Math.min(999999, g.hiScore)).padStart(6, '0'));
  g.text.draw(r);
  // Original flash_start/flash_step (18ef/18d2): the background palette is set to green
  // 9/15 and lowered by 1/15 a frame. flashTimer starts at 10, one above the first level.
  r.flashLevel = Math.max(0, g.flashTimer - 1) / 15;
}

/**
 * Spare-tank icon (replaces the original's '*'), in logical pixels with (0, 0) at the
 * bottom-left: a right triangle with the right angle at the bottom right (base a little
 * longer than its height), its top cut off at 3/4 of the height to make a trapezoid,
 * and the gun barrel running left, level, from the sloped side at half the uncut height.
 */
const LIFE_W = 12;
const LIFE_SLOPE_H = 10; // height of the uncut triangle
const LIFE_H = LIFE_SLOPE_H * 0.75;
const LIFE_TOP_X = (LIFE_W * LIFE_H) / LIFE_SLOPE_H; // where the cut meets the slope
const LIFE_ICON: Array<[number, number, number, number]> = [
  [0, 0, LIFE_W, 0], // base
  [LIFE_W, 0, LIFE_W, LIFE_H], // rear (vertical) side
  [LIFE_W, LIFE_H, LIFE_TOP_X, LIFE_H], // top
  [LIFE_TOP_X, LIFE_H, 0, 0], // sloped front
  [LIFE_W / 2, LIFE_SLOPE_H / 2, 0, LIFE_SLOPE_H / 2], // barrel
];

/** Spare lives at the original's text position (row 3, the '*' cells at columns 0x47+2i). */
function drawLives(r: VectorRenderer, g: Game): void {
  for (let i = 0; i < g.livesShown; i++) {
    const cx = (LIVES_COL - 1 + 2 * i) * 8 + 4; // center of the original '*' cell
    const x0 = cx - LIFE_W / 2;
    const y0 = (LIVES_ROW - 1) * 16 + 8 + LIFE_SLOPE_H / 2; // base line (the uncut triangle centered in row 3)
    for (const [ax, ay, bx, by] of LIFE_ICON) r.line(x0 + ax, y0 - ay, x0 + bx, y0 - by, 0.95);
  }
}

/** Hidden line removal checkbox, under the spare tanks (an addition to the HUD). */
const CHECKBOX_COL = 0x47;
const CHECKBOX_ROW = 5;
const CHECKBOX_LABEL = 'SOLID';
const CHECKBOX_BRIGHTNESS = 0.95;

/** Link to the project page (globe icon), two rows under the checkbox (an addition to the HUD). */
const WEB_LINK_COL = CHECKBOX_COL;
const WEB_LINK_ROW = CHECKBOX_ROW + 2;

/** Full screen toggle, right of the globe on the same row (an addition to the HUD). */
const FULLSCREEN_COL = WEB_LINK_COL + 3;
const FULLSCREEN_ROW = WEB_LINK_ROW;

/** Radar frame (original screen coordinates). */
const RADAR_LEFT = 0x100;
const RADAR_RIGHT = 0x17f;
const RADAR_BOTTOM = 0x7f;

/** HUD items under the mouse: the controls, and the scores and radar (tooltips only). */
export type HudControl =
  | 'hiddenLines'
  | 'webLink'
  | 'fullscreen'
  | 'score'
  | 'hiScore'
  | 'radar'
  | 'lives'
  | HudPanel;

/** Text panels of the original HUD (tooltips only, also while they are blank). */
type HudPanel = 'hqDirection' | 'damage' | 'blocked';
const HUD_PANELS: ReadonlyArray<{ id: HudPanel; col: number; row: number; cols: number; rows: number }> = [
  // "E N E M Y / TO FRONT" (hqDirectionHud in enemies.ts)
  { id: 'hqDirection', col: 9, row: 3, cols: 9, rows: 2 },
  // "W A R N" and ENGINE / RUDDER / TURRET / GUN (original hud_damage_panel)
  { id: 'damage', col: 0x16, row: 2, cols: 7, rows: 5 },
  // "MOVEMENT / BLOCKED / BY OBJECT" (original player_collide)
  { id: 'blocked', col: 0x34, row: 3, cols: 9, rows: 3 },
];

/** Spare-tank icons: row 3 from column 0x47 (see drawLives). */
const LIVES_COL = 0x47;
const LIVES_ROW = 3;

/** Score (columns 1-6) and high score (74-79) on row 1, with a little margin. */
const SCORE_AREA_RIGHT = 7 * 8;
const HI_SCORE_AREA_LEFT = 72 * 8;
const SCORE_AREA_BOTTOM = 20;

/** HUD item under a logical screen point, for clicks, taps and tooltips. */
export function hudControlAt(x: number, y: number, hud: HudState): HudControl | null {
  // Generous areas (two rows high, from two columns left of the icon to the right edge)
  // so that they are easy to hit on phones. They meet but do not overlap.
  const hit = (col: number, row: number, endCol = Infinity): boolean => {
    const top = (row - 1.5) * 16;
    return x >= (col - 2) * 8 && x < (endCol - 2) * 8 && y >= top && y < top + 2 * 16;
  };
  if (y >= 0 && y < SCORE_AREA_BOTTOM) {
    if (x < SCORE_AREA_RIGHT) return 'score';
    if (x >= HI_SCORE_AREA_LEFT) return 'hiScore';
  }
  if (x >= RADAR_LEFT && x <= RADAR_RIGHT && y >= 0 && y <= RADAR_BOTTOM) return 'radar';
  for (const p of HUD_PANELS) {
    const left = (p.col - 1) * 8;
    const top = (p.row - 1) * 16;
    if (x >= left && x < left + p.cols * 8 && y >= top && y < top + p.rows * 16) {
      return p.id;
    }
  }
  if (hit(LIVES_COL, LIVES_ROW)) return 'lives';
  if (hit(CHECKBOX_COL, CHECKBOX_ROW)) return 'hiddenLines';
  // The globe and the full screen toggle share a row; the toggle's area starts where
  // the globe's ends.
  const fullscreen = hud.fullscreen !== null;
  if (hud.webLink && hit(WEB_LINK_COL, WEB_LINK_ROW, fullscreen ? FULLSCREEN_COL : Infinity)) return 'webLink';
  if (fullscreen && hit(FULLSCREEN_COL, FULLSCREEN_ROW)) return 'fullscreen';
  return null;
}

/** Square box in a text cell, with a check mark when on, and the label after a space. */
function drawCheckbox(r: VectorRenderer, col: number, row: number, label: string, on: boolean): void {
  const cx = (col - 1) * 8 + 4;
  const cy = (row - 1) * 16 + 8;
  const h = 4.5;
  r.rect(cx - h, cy - h, cx + h, cy + h, CHECKBOX_BRIGHTNESS);
  if (on) {
    r.line(cx - 2.5, cy, cx - 0.5, cy + 2.5, 1, Color.White);
    r.line(cx - 0.5, cy + 2.5, cx + 3, cy - 2.5, 1, Color.White);
  }
  drawTextAt(r, col + 2, row, label, CHECKBOX_BRIGHTNESS);
}

/** Globe icon in a text cell (outline, meridian, equator and two parallels). */
function drawWebLink(r: VectorRenderer, col: number, row: number): void {
  const cx = (col - 1) * 8 + 4;
  const cy = (row - 1) * 16 + 8;
  const rad = 6;
  const b = CHECKBOX_BRIGHTNESS;
  const ellipse = (rx: number): void => {
    const n = 16;
    for (let i = 0; i < n; i++) {
      const a0 = (i / n) * 2 * Math.PI;
      const a1 = ((i + 1) / n) * 2 * Math.PI;
      r.line(cx + rx * Math.cos(a0), cy + rad * Math.sin(a0), cx + rx * Math.cos(a1), cy + rad * Math.sin(a1), b);
    }
  };
  ellipse(rad);
  ellipse(rad * 0.45);
  r.line(cx - rad, cy, cx + rad, cy, b);
  const py = rad * 0.55;
  const px = Math.sqrt(rad * rad - py * py);
  r.line(cx - px, cy - py, cx + px, cy - py, b);
  r.line(cx - px, cy + py, cx + px, cy + py, b);
}

/**
 * Full screen toggle icon in a text cell: four corner brackets, the same size as the globe.
 * Not full screen: brackets on the corners of a square (enter). Full screen: brackets
 * near the center with their corners pointing inward (exit).
 */
function drawFullscreenToggle(r: VectorRenderer, col: number, row: number, fullscreen: boolean): void {
  const cx = (col - 1) * 8 + 4;
  const cy = (row - 1) * 16 + 8;
  const b = CHECKBOX_BRIGHTNESS;
  const corner = fullscreen ? 2.5 : 6; // distance of each bracket's corner from the center
  const arm = fullscreen ? 3.5 : -3.5; // arm end, relative to the corner (+ outward, - inward)
  for (const sx of [-1, 1]) {
    for (const sy of [-1, 1]) {
      const x = cx + sx * corner;
      const y = cy + sy * corner;
      r.line(x, y, x + sx * arm, y, b);
      r.line(x, y, x, y + sy * arm, b);
    }
  }
}

/** Background mountain line brightness (0.55 x 2/3 x 1/2). */
const MOUNTAIN_BRIGHTNESS = 0.55 * (2 / 3) * 0.5;

function drawMountains(r: VectorRenderer, g: Game, hl: HiddenLineRenderer | null): void {
  const p0 = wrap256(-g.player.viewAngle) / 2; // profile index at the left edge
  const yAt = (p: number): number => {
    const i = Math.floor(p);
    const f = p - i;
    const a = MOUNTAIN_Y[((i % 128) + 128) % 128];
    const b = MOUNTAIN_Y[((i % 128) + 128) % 128 + 1];
    return a + (b - a) * f;
  };
  const xAt = (p: number): number => VIEW.left + (p - p0) * 16;
  let px = p0;
  let x1 = xAt(px);
  let y1 = yAt(px);
  const end = p0 + 32;
  for (let p = Math.floor(p0) + 1; ; p++) {
    const pn = Math.min(p, end);
    const x2 = xAt(pn);
    const y2 = yAt(pn);
    if (hl) hl.addFarLine(x1, y1, x2, y2, MOUNTAIN_BRIGHTNESS);
    else r.line(x1, y1, x2, y2, MOUNTAIN_BRIGHTNESS);
    x1 = x2;
    y1 = y2;
    px = pn;
    if (pn >= end) break;
  }
}

function drawObjects(r: VectorRenderer, g: Game): void {
  const cam = g.cam;
  const rel = (o: { x: number; y: number }): [number, number] => [g.relX(o.x), g.relY(o.y)];
  const near = (rx: number, ry: number): boolean => Math.max(Math.abs(rx), Math.abs(ry)) < DRAW_DIST;

  for (const o of g.obstacles) {
    const [rx, ry] = g.obstacleRel(o);
    drawModel(r, cam, MODELS.obstacle, rx, ry, 0);
  }
  for (const h of g.hqs) {
    if (h.status === 0) continue;
    const [rx, ry] = rel(h);
    if (!near(rx, ry)) continue;
    if (h.status > 1) drawModel(r, cam, MODELS.hqAntenna, rx, ry, h.antenna);
    drawModel(r, cam, MODELS.hqBase, rx, ry, 0xc0);
  }
  for (const e of g.blitz) {
    const [rx, ry] = rel(e);
    if (near(rx, ry)) drawModel(r, cam, MODELS.blitz, rx, ry, e.angle);
  }
  for (const e of g.linx) {
    const [rx, ry] = rel(e);
    if (near(rx, ry)) drawModel(r, cam, MODELS.linx, rx, ry, e.angle);
  }
  for (const e of g.pike) {
    const [rx, ry] = rel(e);
    if (!near(rx, ry)) continue;
    drawModel(r, cam, MODELS.pikeHull, rx, ry, e.angle);
    drawModel(r, cam, MODELS.pikeTurret, rx, ry, e.turret);
  }
  const h = g.heli;
  if (h.state === 2 || h.state === 3) {
    drawModel(r, cam, MODELS.heli, h.x, h.y, h.angle, { yOffset: heliHeight(g) });
    g.radar.push({ x: h.x, y: h.y });
  }
  const frame = g.frame;
  for (const s of g.shells) {
    if (s.impact) continue;
    const [rx, ry] = rel(s);
    // Shells in white; brightness still falls off with depth like the green objects.
    drawModel(r, cam, MODELS.shellFrames[frame & 3], rx, ry, s.angle, { color: Color.White });
  }
  for (const e of g.explosions) drawExplosion(r, g, e);
}

/** Shell impacts: the original sparks or the added effects, never hidden. */
function drawImpactEffects(r: VectorRenderer, g: Game): void {
  if (g.fxPreset === FxPreset.Original) {
    for (const s of g.shells) {
      if (s.impact) drawImpact(r, g, g.relX(s.x), g.relY(s.y), Math.min(3, Math.floor(s.impactT)));
    }
  }
  drawEffects(r, g);
}

/** Shell impact sparks (original 2eca): white points at the shell's depth. */
function drawImpact(r: VectorRenderer, g: Game, rx: number, ry: number, set: number): void {
  const cam = g.cam;
  const dep = Math.max(256, cam.depth(rx, ry));
  const lat = cam.lateral(rx, ry);
  for (const [px, py] of TABLES.impact_particles[set]) {
    for (const sgn of [1, -1]) {
      const pt = project(lat + sgn * px * 8, py * 8, dep);
      if (pt && pt.sx >= VIEW.left && pt.sx <= VIEW.right && pt.sy >= VIEW.top && pt.sy <= VIEW.bottom) {
        r.dot(pt.sx, pt.sy, 1.5, 1, Color.White);
      }
    }
  }
}

/** Explosion debris: 8 pieces flying out on parabolas (original 432b). */
function drawExplosion(r: VectorRenderer, g: Game, e: { x: number; y: number; angle: number; t: number; height: number }): void {
  const n = e.t + 1;
  const h = n * 0x78;
  const q = n * 0x3c * cos256(0x20);
  const hgt1 = (n * 0x140 - 0x14 * n * n + 4 + e.height) / 4;
  const hgt2 = (n * 800 - 50 * n * n + 4 + e.height) / 4;
  const f = g.frame;
  const f2 = Math.floor(g.frames / 2);
  const fr = MODELS.debrisFrames;
  const rx = g.relX(e.x);
  const ry = g.relY(e.y);
  const pieces: Array<[number, number, number, number, Model]> = [
    [h, 0, 0x00, hgt1, fr[f2 & 3]],
    [-h, 0, 0x20, hgt1, fr[f2 & 3]],
    [q, q, 0x40, hgt2, fr[(f + 1) & 3]],
    [-q, -q, 0x60, hgt2, fr[(f + 1) & 3]],
    [0, h, 0x80, hgt1, fr[(f2 + 2) & 3]],
    [0, -h, 0xa0, hgt1, fr[(f2 + 2) & 3]],
    [-q, q, -0x40, hgt2, fr[(f + 3) & 3]],
    [q, -q, -0x20, hgt2, fr[(f + 3) & 3]],
  ];
  for (const [dx, dy, da, hy, m] of pieces) {
    drawModel(r, g.cam, m, rx + dx, ry + dy, e.angle + da, { yOffset: hy });
  }
}

function drawRadar(r: VectorRenderer, g: Game): void {
  const p = g.player;
  // View fan: turret direction +-45 deg, relative to the hull (hull = up).
  const relView = p.viewAngle - p.hullAngle;
  for (const off of [0x20, -0x20]) {
    const th = relView + off;
    const dx = -sin256(th);
    const dy = -cos256(th);
    const s = 63.5 / Math.max(Math.abs(dx), Math.abs(dy));
    r.line(0x140, 0x40, 0x140 + dx * s, 0x40 + dy * s, 0.8);
  }
  const b = p.hullAngle - 0x40;
  const cb = cos256(b);
  const sb = sin256(b);
  for (const d of g.radar) {
    const u = cb * d.x + sb * d.y;
    const v = -sb * d.x + cb * d.y;
    const sx = (u + 0x2000) / 0x80;
    const sy = (0x1fff - v) / 0x80;
    if (sx > 0 && sx < 0x7f && sy > 0 && sy < 0x7f) r.dot(0x100 + sx + 0.5, sy + 0.5, 2, 1, Color.White);
  }
}

/** '^' / 'v' marker showing the drift direction (original 2006). */
function drawVelocityMarker(r: VectorRenderer, g: Game): void {
  const p = g.player;
  const b = wrap256(p.velAngle - p.viewAngle);
  const forward = b < 0x40 || b > 0xc0;
  const tan128 = (a: number): number => 128 * Math.tan((a * Math.PI * 2) / 256);
  let u: number;
  if (b < 0x20) u = -tan128(b);
  else if (b < 0x40) u = -128;
  else if (b < 0x60) u = 127;
  else if (b < 0x80) u = tan128(0x80 - b);
  else if (b < 0xa0) u = -tan128(b - 0x80);
  else if (b < 0xc0) u = -128;
  else if (b < 0xe1) u = 127;
  else u = tan128(0x100 - b);
  u = Math.max(-128, Math.min(127, u));
  if ((u <= -128 || u >= 127) && (g.frame & 1)) return; // blink at the edge
  const sx = (x: number): number => (Math.max(-128, Math.min(127, x)) + 128) * 2 + 64;
  const sy = (y: number): number => (63 - y) * 2 + 128;
  const yTip = forward ? 0x2b : 0x27;
  const yBase = forward ? 0x27 : 0x2b;
  r.line(sx(u - 2), sy(yBase), sx(u), sy(yTip), 1, Color.White);
  r.line(sx(u), sy(yTip), sx(u + 2), sy(yBase), 1, Color.White);
}

/**
 * Gun sight (original 218c). Blinks while reloading. The original's turret-direction
 * arrow above the sight is dropped along with the Shift turret toggle it served.
 * Green while dropping from or docking with the helicopter (a change): the original
 * clears the in-sight flag only at the end of a normal player_update, so in these states
 * it stays set once anything has crossed the sight, and the sight stayed white.
 */
function drawSight(r: VectorRenderer, g: Game): void {
  const p = g.player;
  if (!p.sightOn) return;
  if (Math.ceil(p.reloadCnt) & 1) return;
  const heli = p.status === PL_DROPPING || p.status === PL_DOCKING;
  const c = g.inSight && !heli ? Color.White : Color.Green;
  const lines = [
    [0x128, 0x11c, 0x158, 0x11c], [0x128, 0xd8, 0x158, 0xd8],
    [0x140, 0xc6, 0x140, 0xd8], [0x140, 0x12e, 0x140, 0x11c],
    [0x128, 0xd8, 0x128, 0xe0], [0x158, 0xd8, 0x158, 0xe0],
    [0x128, 0x11c, 0x128, 0x114], [0x158, 0x11c, 0x158, 0x114],
  ];
  for (const [x1, y1, x2, y2] of lines) r.line(x1, y1, x2, y2, 1, c);
}

/**
 * Lines added per original frame. The original (08ed) adds 4 per frame; halved so the
 * glass visibly cracks (16 lines in 8 frames, about 0.7 s). Fractional frames are kept
 * so lines appear one at a time at 60 Hz.
 */
const CRACK_LINES_PER_FRAME = 2;

/** Cockpit cracks while destroyed (original 08ed), 16 lines in total. */
function drawCracks(r: VectorRenderer, g: Game): void {
  const n = Math.min(15, Math.floor(g.player.counter * CRACK_LINES_PER_FRAME));
  for (let i = 0; i <= n; i++) {
    const [x1, y1, x2, y2] = TABLES.crack_lines[i];
    r.line(x1 * 2 + 0x40, y1 * 2 + 0x80, x2 * 2 + 0x40, y2 * 2 + 0x80, 1);
  }
}

