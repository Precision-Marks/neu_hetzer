// On-screen controls for touch screens: a stick on the left (movement) and a button
// cluster on the right (turret and fire), drawn in the vector style on an overlay canvas.
//
// Every finger keeps its role from touch-down until it is lifted, so it can slide:
// the stick follows the finger anywhere on the screen (forward to back without lifting),
// and a finger that started on a button presses whichever button it is over.
// The controls only set keys on Input; the game sees them like keyboard keys.

import type { Input } from '../core/input';
import { SCREEN_H, SCREEN_W, Color, type Rect } from '../render/vector';
import { drawText, CELL_W, CELL_H, type LineSink } from '../render/font';

interface Circle {
  x: number;
  y: number;
  r: number;
}

interface Insets {
  t: number;
  r: number;
  b: number;
  l: number;
}

export interface TouchLayout {
  portrait: boolean;
  /** Area for the game screen (the renderer centers it inside). */
  screen: Rect;
  stick: Circle;
  fire: Circle;
  turretL: Circle;
  turretR: Circle;
  pause: Circle;
}

const BUTTONS = ['turretL', 'turretR', 'fire'] as const;
type ButtonId = (typeof BUTTONS)[number];

const BUTTON_KEY: Record<ButtonId, string> = {
  turretL: 'KeyZ',
  turretR: 'KeyX',
  fire: 'Space',
};

/** Stick: dead zone and the radius (in stick radii) where a touch-down grabs it. */
const STICK_DEAD = 0.25;
const STICK_GRAB = 1.5;
/** A button finger presses the nearest button within this many button radii. */
const BUTTON_REACH = 1.35;
/** Turret button radius, in stick radii. */
const TURRET_R = 0.5;
/** Half width of the button cluster (turret buttons' outer edges), in stick radii. */
const CLUSTER_HALF_W = 0.62 + TURRET_R;
/** Landscape: smallest game-screen size, relative to the full fit, to make room for the controls. */
const LANDSCAPE_MIN_SCALE = 0.85;

const clamp = (v: number, lo: number, hi: number): number => Math.max(lo, Math.min(hi, v));

/** Place the game screen and the controls for a window of ww x wh CSS pixels. */
export function computeLayout(ww: number, wh: number, s: Insets): TouchLayout {
  const aw = ww - s.l - s.r;
  const ah = wh - s.t - s.b;
  const portrait = wh > ww;
  const pad = 16;
  let screen: Rect;
  let R: number;
  let cy: number;
  let stickX: number;
  let clusterX: number;
  let pause: Circle;
  if (portrait) {
    // Screen on top, controls in the area below it.
    const sh = Math.min((aw * SCREEN_H) / SCREEN_W, ah * 0.5);
    screen = { x: s.l, y: s.t, w: aw, h: sh };
    const top = s.t + sh;
    const ch = wh - s.b - top;
    R = clamp(Math.min(aw * 0.2, ch * 0.3), 40, 90);
    // Lower half of the control area, where the thumbs rest.
    cy = Math.min(top + ch * 0.58, wh - s.b - R * 1.2 - pad);
    const side = Math.max(R * CLUSTER_HALF_W + pad, aw * 0.25);
    stickX = s.l + side;
    clusterX = ww - s.r - side;
    pause = { x: ww - s.r - pad - 18, y: top + pad + 18, r: 18 };
  } else {
    // Screen in the middle, controls in the bottom corners. The screen gives up to
    // LANDSCAPE_MIN_SCALE of its size to make room; past that the controls overlap it.
    R = clamp(ah * 0.18, 40, 80);
    const column = pad + R * 2 * CLUSTER_HALF_W;
    const full = Math.min(aw, (ah * SCREEN_W) / SCREEN_H);
    const sw = Math.max(Math.min(full, aw - 2 * column), full * LANDSCAPE_MIN_SCALE);
    screen = { x: s.l + (aw - sw) / 2, y: s.t, w: sw, h: ah };
    cy = wh - s.b - pad - R * 1.1;
    stickX = s.l + pad + R * 1.1;
    clusterX = ww - s.r - pad - R * CLUSTER_HALF_W;
    pause = { x: s.l + pad + 18, y: s.t + pad + 18, r: 18 };
  }
  return {
    portrait,
    screen,
    stick: { x: stickX, y: cy, r: R },
    // FIRE below, the two turret buttons above it.
    fire: { x: clusterX, y: cy + R * 0.45, r: R * 0.6 },
    turretL: { x: clusterX - R * 0.62, y: cy - R * 0.7, r: R * TURRET_R },
    turretR: { x: clusterX + R * 0.62, y: cy - R * 0.7, r: R * TURRET_R },
    pause,
  };
}

type Finger =
  | { kind: 'stick'; x: number; y: number }
  | { kind: 'button'; x: number; y: number; on: ButtonId | null }
  | { kind: 'other' };

const PHOSPHOR = [70, 255, 120];
const WHITE = [215, 255, 225];

export class TouchControls {
  private canvas = document.createElement('canvas');
  private ctx: CanvasRenderingContext2D;
  private probe = document.createElement('div');
  private fingers = new Map<number, Finger>();
  private layout: TouchLayout;
  private dpr = 1;
  /** Called after the layout changes (to refit the game screen). */
  onResize: () => void = () => {};
  /** Offered every new finger first (CSS pixels); return true to take it (HUD controls). */
  onScreenTap: (x: number, y: number) => boolean = () => false;

  constructor(private input: Input) {
    this.canvas.id = 'touch';
    document.body.appendChild(this.canvas);
    this.ctx = this.canvas.getContext('2d')!;
    // Reads the safe-area insets (notch, home indicator) through CSS env().
    this.probe.id = 'safe-area-probe';
    document.body.appendChild(this.probe);
    this.layout = this.measure();

    const c = this.canvas;
    c.addEventListener('pointerdown', (e) => this.down(e));
    c.addEventListener('pointermove', (e) => this.move(e));
    c.addEventListener('pointerup', (e) => this.up(e, true));
    c.addEventListener('pointercancel', (e) => this.up(e, false));
    c.addEventListener('contextmenu', (e) => e.preventDefault());
    // iOS only counts touchend (not pointerdown) as a gesture that may start audio.
    c.addEventListener('touchend', () => this.input.notifyGesture());
    // Block iOS pinch zoom.
    document.addEventListener('gesturestart', (e) => e.preventDefault());
    window.addEventListener('blur', () => this.releaseAll());
    window.addEventListener('resize', () => this.resize());
    // The safe area can change without a resize event, or after it (entering full screen
    // around a camera cutout); the probe's size follows the insets.
    new ResizeObserver(() => this.resize()).observe(this.probe, { box: 'border-box' });
    this.resize();
  }

  /** Current screen area for the renderer. */
  screenArea(): Rect {
    return this.layout.screen;
  }

  private measure(): TouchLayout {
    const cs = getComputedStyle(this.probe);
    const px = (v: string): number => parseFloat(v) || 0;
    const insets = { t: px(cs.paddingTop), r: px(cs.paddingRight), b: px(cs.paddingBottom), l: px(cs.paddingLeft) };
    return computeLayout(window.innerWidth, window.innerHeight, insets);
  }

  private resize(): void {
    this.layout = this.measure();
    this.dpr = Math.min(2, window.devicePixelRatio || 1);
    this.canvas.width = Math.round(window.innerWidth * this.dpr);
    this.canvas.height = Math.round(window.innerHeight * this.dpr);
    this.onResize();
    this.draw();
  }

  // --- Pointer handling -------------------------------------------------------------

  private down(e: PointerEvent): void {
    e.preventDefault();
    const L = this.layout;
    const x = e.clientX;
    const y = e.clientY;
    let f: Finger;
    if (this.onScreenTap(x, y)) {
      f = { kind: 'other' };
    } else if (Math.hypot(x - L.stick.x, y - L.stick.y) <= L.stick.r * STICK_GRAB) {
      f = { kind: 'stick', x, y };
    } else if (Math.hypot(x - L.pause.x, y - L.pause.y) <= L.pause.r * 1.6) {
      this.input.tap('Escape');
      f = { kind: 'other' };
    } else if (this.buttonAt(x, y)) {
      f = { kind: 'button', x, y, on: null };
      f.on = this.buttonAt(x, y);
    } else {
      // Anywhere else: a press with no key (resumes from pause).
      this.input.tap('Tap');
      f = { kind: 'other' };
    }
    this.fingers.set(e.pointerId, f);
    this.update();
  }

  private move(e: PointerEvent): void {
    const f = this.fingers.get(e.pointerId);
    if (!f || f.kind === 'other') return;
    e.preventDefault();
    f.x = e.clientX;
    f.y = e.clientY;
    if (f.kind === 'button') f.on = this.buttonAt(f.x, f.y);
    this.update();
  }

  private up(e: PointerEvent, gesture: boolean): void {
    this.fingers.delete(e.pointerId);
    this.update();
    if (gesture) this.input.notifyGesture();
  }

  private releaseAll(): void {
    this.fingers.clear();
    this.update();
  }

  /** Nearest button within reach of (x, y). */
  private buttonAt(x: number, y: number): ButtonId | null {
    let best: ButtonId | null = null;
    let bestD = Infinity;
    for (const id of BUTTONS) {
      const b = this.layout[id];
      const d = Math.hypot(x - b.x, y - b.y) / b.r;
      if (d <= BUTTON_REACH && d < bestD) {
        best = id;
        bestD = d;
      }
    }
    return best;
  }

  /** Stick keys for a finger at (x, y): 8 directions of 45 degrees, outside the dead zone. */
  private stickKeys(x: number, y: number): string[] {
    const s = this.layout.stick;
    const dx = x - s.x;
    const dy = y - s.y;
    if (Math.hypot(dx, dy) < s.r * STICK_DEAD) return [];
    const sector = Math.round(Math.atan2(-dy, dx) / (Math.PI / 4)) & 7; // 0 = right, 2 = up
    const keys: string[] = [];
    if (sector === 1 || sector === 2 || sector === 3) keys.push('ArrowUp');
    if (sector === 5 || sector === 6 || sector === 7) keys.push('ArrowDown');
    if (sector === 3 || sector === 4 || sector === 5) keys.push('ArrowLeft');
    if (sector === 7 || sector === 0 || sector === 1) keys.push('ArrowRight');
    return keys;
  }

  private update(): void {
    const keys = new Set<string>();
    for (const f of this.fingers.values()) {
      if (f.kind === 'stick') for (const k of this.stickKeys(f.x, f.y)) keys.add(k);
      else if (f.kind === 'button' && f.on) keys.add(BUTTON_KEY[f.on]);
    }
    this.input.setVirtual(keys);
    this.draw();
  }

  // --- Drawing ------------------------------------------------------------------------

  private draw(): void {
    const { ctx, layout: L } = this;
    ctx.setTransform(1, 0, 0, 1, 0, 0);
    ctx.clearRect(0, 0, this.canvas.width, this.canvas.height);
    ctx.setTransform(this.dpr, 0, 0, this.dpr, 0, 0);
    ctx.lineCap = 'round';
    ctx.lineJoin = 'round';
    ctx.lineWidth = 1.5;
    ctx.shadowBlur = 6;

    let stickFinger: { x: number; y: number } | null = null;
    const pressed = new Set<ButtonId>();
    for (const f of this.fingers.values()) {
      if (f.kind === 'stick') stickFinger = f;
      else if (f.kind === 'button' && f.on) pressed.add(f.on);
    }

    // Stick: ring, direction marks, and the knob following the finger.
    const s = L.stick;
    const active = stickFinger ? this.stickKeys(stickFinger.x, stickFinger.y) : [];
    this.circle(s, 0.45);
    const marks: Array<[string, number]> = [['ArrowRight', 0], ['ArrowUp', 2], ['ArrowLeft', 4], ['ArrowDown', 6]];
    for (const [key, sector] of marks) {
      const a = (sector * Math.PI) / 4;
      const ux = Math.cos(a);
      const uy = -Math.sin(a);
      const tip = s.r * 0.86;
      const base = s.r * 0.7;
      const w = s.r * 0.12;
      this.stroke(active.includes(key) ? 1 : 0.4, (c) => {
        c.moveTo(s.x + ux * base - uy * w, s.y + uy * base + ux * w);
        c.lineTo(s.x + ux * tip, s.y + uy * tip);
        c.lineTo(s.x + ux * base + uy * w, s.y + uy * base - ux * w);
      });
    }
    let kx = s.x;
    let ky = s.y;
    if (stickFinger) {
      const dx = stickFinger.x - s.x;
      const dy = stickFinger.y - s.y;
      const k = Math.min(1, (s.r * 0.55) / Math.max(1e-6, Math.hypot(dx, dy)));
      kx += dx * k;
      ky += dy * k;
    }
    this.circle({ x: kx, y: ky, r: s.r * 0.36 }, stickFinger ? 1 : 0.55, stickFinger ? 0.15 : 0);

    // Buttons.
    const labels: Record<ButtonId, string> = { turretL: '◁', turretR: '▷', fire: 'FIRE' };
    for (const id of BUTTONS) {
      const b = L[id];
      const on = pressed.has(id);
      this.circle(b, on ? 1 : 0.5, on ? 0.2 : 0);
      const scale = id === 'fire' ? Math.max(1, b.r / 22) : Math.max(1, b.r / 16);
      this.text(labels[id], b.x, b.y, scale, on ? 1 : 0.6, on ? Color.White : Color.Green);
    }
    const t = L.turretL;
    this.text('TURRET', (L.turretL.x + L.turretR.x) / 2, t.y - t.r - 10, 1, 0.45, Color.Green);

    // Pause.
    const p = L.pause;
    this.circle(p, 0.45);
    this.stroke(0.6, (c) => {
      c.moveTo(p.x - 4, p.y - 6);
      c.lineTo(p.x - 4, p.y + 6);
      c.moveTo(p.x + 4, p.y - 6);
      c.lineTo(p.x + 4, p.y + 6);
    });
  }

  private color(a: number, color: Color = Color.Green): string {
    const [r, g, b] = color === Color.White ? WHITE : PHOSPHOR;
    return `rgba(${r},${g},${b},${a})`;
  }

  private stroke(alpha: number, path: (c: CanvasRenderingContext2D) => void, color: Color = Color.Green): void {
    const c = this.ctx;
    c.strokeStyle = this.color(alpha, color);
    c.shadowColor = this.color(alpha, color);
    c.beginPath();
    path(c);
    c.stroke();
  }

  private circle(o: Circle, alpha: number, fill = 0): void {
    const c = this.ctx;
    if (fill > 0) {
      c.fillStyle = this.color(fill);
      c.beginPath();
      c.arc(o.x, o.y, o.r, 0, Math.PI * 2);
      c.fill();
    }
    this.stroke(alpha, (p) => p.arc(o.x, o.y, o.r, 0, Math.PI * 2));
  }

  /** Stroke-font text centered on (x, y). */
  private text(str: string, x: number, y: number, scale: number, alpha: number, color: Color): void {
    const segs: number[] = [];
    const sink: LineSink = { line: (x1, y1, x2, y2) => void segs.push(x1, y1, x2, y2) };
    drawText(sink, x - (str.length * CELL_W * scale) / 2, y - (CELL_H * scale) / 2, str, 1, color, scale);
    this.stroke(alpha, (c) => {
      for (let i = 0; i < segs.length; i += 4) {
        c.moveTo(segs[i], segs[i + 1]);
        c.lineTo(segs[i + 2], segs[i + 3]);
      }
    }, color);
  }
}
