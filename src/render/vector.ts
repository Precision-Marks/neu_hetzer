// Vector-scan monitor style renderer.
//
// Game code submits line segments in 640x464 logical coordinates: the original 640x400
// screen, made taller because the 3D view is enlarged to the full width (see view3d.ts).
// Each frame the segments are drawn sharp into an offscreen "beam" canvas, blurred into a
// half-resolution glow canvas, and composited additively over a slowly fading copy of the
// previous frame (phosphor persistence).

export const SCREEN_W = 640;
export const SCREEN_H = 464;

/** Line colors. */
export const Color = {
  Green: 0,
  White: 1,
} as const;
export type Color = (typeof Color)[keyof typeof Color];

const LEVELS = 16; // brightness quantization for batching

// Phosphor colors (RGB) for full brightness.
const PALETTE: Array<[number, number, number]> = [
  [70, 255, 120], // Green
  [215, 255, 225], // White
];

/** Rectangle in CSS pixels. */
export interface Rect {
  x: number;
  y: number;
  w: number;
  h: number;
}

export interface VectorStyle {
  /** Beam width in logical pixels. */
  beamWidth: number;
  /** Glow blur radius in logical pixels. */
  glowRadius: number;
  /** Glow intensity multiplier. */
  glowGain: number;
  /** Fraction of the previous frame kept each frame (0 = none). */
  persistence: number;
  /** Diameter of a beam dwell spot (vertex), in beam widths. */
  dwellSize: number;
  /** Diameter of a blip (isolated spot) in logical pixels. */
  blipSize: number;
  /** Peak level of the halo added to the glow around a blip, 0..1. */
  blipHalo: number;
}

export const DEFAULT_STYLE: VectorStyle = {
  beamWidth: 1.15,
  glowRadius: 3.5,
  glowGain: 1.1,
  persistence: 0.35,
  dwellSize: 1.25,
  blipSize: 2.8,
  blipHalo: 0.25,
};

/** Blip halo: a Gaussian as wide as the glow blur, cut off at this many sigmas. */
const HALO_SIGMAS = 2.5;
const HALO_STOPS = 8;

export class VectorRenderer {
  readonly style: VectorStyle = { ...DEFAULT_STYLE };
  /** Screen flash (hit/explosion): background green brightness, 0..1. */
  flashLevel = 0;
  /** Area to fit the screen into, in CSS pixels; null = the whole window. */
  fitArea: (() => Rect) | null = null;

  private ctx: CanvasRenderingContext2D;
  private beam = document.createElement('canvas');
  private beamCtx: CanvasRenderingContext2D;
  private glow = document.createElement('canvas');
  private glowCtx: CanvasRenderingContext2D;

  // Segment buckets: index = color * LEVELS + level, each a flat [x1,y1,x2,y2,...] list.
  private buckets: number[][] = [];
  // Dwell-spot buckets, indexed the same way, each a flat [x,y,...] list.
  private spots: number[][] = [];
  // Blip buckets, the same layout as the dwell spots.
  private blips: number[][] = [];

  // Uniform scale and offset applied to submitted coordinates (see setTransform).
  private tk = 1;
  private tx = 0;
  private ty = 0;

  private scale = 1;
  private offX = 0;
  private offY = 0;
  /** Upper limit of the device pixel ratio used for the canvas (lowered on phones). */
  maxDpr = Infinity;
  private drawW = SCREEN_W;
  private drawH = SCREEN_H;

  constructor(private canvas: HTMLCanvasElement) {
    this.ctx = canvas.getContext('2d')!;
    this.beamCtx = this.beam.getContext('2d')!;
    this.glowCtx = this.glow.getContext('2d')!;
    for (let i = 0; i < 2 * LEVELS; i++) {
      this.buckets.push([]);
      this.spots.push([]);
      this.blips.push([]);
    }
    this.resize();
    window.addEventListener('resize', () => this.resize());
  }

  /** Fit the logical screen into the window (or fitArea), centered, keeping its aspect ratio. */
  resize(): void {
    const dpr = Math.min(this.maxDpr, window.devicePixelRatio || 1);
    const a = this.fitArea?.() ?? { x: 0, y: 0, w: window.innerWidth, h: window.innerHeight };
    const s = Math.min(a.w / SCREEN_W, a.h / SCREEN_H);
    const cssW = Math.floor(SCREEN_W * s);
    const cssH = Math.floor(SCREEN_H * s);
    this.canvas.style.width = `${cssW}px`;
    this.canvas.style.height = `${cssH}px`;
    this.canvas.style.left = `${Math.floor(a.x + (a.w - cssW) / 2)}px`;
    this.canvas.style.top = `${Math.floor(a.y + (a.h - cssH) / 2)}px`;
    this.drawW = Math.max(1, Math.round(cssW * dpr));
    this.drawH = Math.max(1, Math.round(cssH * dpr));
    this.canvas.width = this.drawW;
    this.canvas.height = this.drawH;
    this.beam.width = this.drawW;
    this.beam.height = this.drawH;
    this.glow.width = Math.max(1, this.drawW >> 1);
    this.glow.height = Math.max(1, this.drawH >> 1);
    this.scale = this.drawW / SCREEN_W;
    this.offX = 0;
    this.offY = 0;
    this.ctx.fillStyle = '#000';
    this.ctx.fillRect(0, 0, this.drawW, this.drawH);
  }

  /** Logical screen coordinates of a point given in CSS pixels of the window. */
  toLogical(clientX: number, clientY: number): { x: number; y: number } {
    const rect = this.canvas.getBoundingClientRect();
    return {
      x: ((clientX - rect.left) / rect.width) * SCREEN_W,
      y: ((clientY - rect.top) / rect.height) * SCREEN_H,
    };
  }

  /**
   * Map later coordinates to (x * k + ox, y * k + oy) until the next call. Only the
   * positions are mapped; the beam width stays the same. Call with no arguments to reset.
   */
  setTransform(k = 1, ox = 0, oy = 0): void {
    this.tk = k;
    this.tx = ox;
    this.ty = oy;
  }

  /** Add one line segment. brightness: 0..1. */
  line(x1: number, y1: number, x2: number, y2: number, brightness = 1, color: Color = Color.Green): void {
    if (brightness <= 0) return;
    const level = Math.min(LEVELS - 1, Math.max(0, Math.round(brightness * (LEVELS - 1))));
    const b = this.buckets[color * LEVELS + level];
    const { tk, tx, ty } = this;
    b.push(x1 * tk + tx, y1 * tk + ty, x2 * tk + tx, y2 * tk + ty);
  }

  /**
   * Bright spot where the beam dwells (a stroke's start, end or corner) or crosses itself,
   * added over the lines like on a vector monitor. brightness: 0..1, added to the line's.
   */
  vertex(x: number, y: number, brightness = 1, color: Color = Color.Green): void {
    if (brightness <= 0) return;
    const level = Math.min(LEVELS - 1, Math.max(0, Math.round(brightness * (LEVELS - 1))));
    this.spots[color * LEVELS + level].push(x * this.tk + this.tx, y * this.tk + this.ty);
  }

  rect(x1: number, y1: number, x2: number, y2: number, brightness = 1, color: Color = Color.Green): void {
    this.line(x1, y1, x2, y1, brightness, color);
    this.line(x2, y1, x2, y2, brightness, color);
    this.line(x2, y2, x1, y2, brightness, color);
    this.line(x1, y2, x1, y1, brightness, color);
  }

  /**
   * Isolated round spot with a halo (radar blips): the beam resting on one point. The glow
   * blur spreads such a small area so thin that it all but vanishes, so flush() adds a halo
   * of its own to the glow.
   */
  blip(x: number, y: number, brightness = 1, color: Color = Color.Green): void {
    if (brightness <= 0) return;
    const level = Math.min(LEVELS - 1, Math.max(0, Math.round(brightness * (LEVELS - 1))));
    this.blips[color * LEVELS + level].push(x * this.tk + this.tx, y * this.tk + this.ty);
  }

  /** Small square dot (e.g. particles). */
  dot(x: number, y: number, size = 1, brightness = 1, color: Color = Color.Green): void {
    const h = size / 2;
    this.line(x - h, y, x + h, y, brightness, color);
    if (size > 1) this.line(x - h, y + h, x + h, y + h, brightness, color);
  }

  /** Composite all submitted segments to the screen and clear the buckets. */
  flush(): void {
    const { beamCtx, glowCtx, ctx, style } = this;
    const s = this.scale;

    // 1. Sharp beam lines.
    beamCtx.setTransform(1, 0, 0, 1, 0, 0);
    beamCtx.clearRect(0, 0, this.drawW, this.drawH);
    beamCtx.setTransform(s, 0, 0, s, this.offX, this.offY);
    beamCtx.lineCap = 'round';
    beamCtx.lineJoin = 'round';
    beamCtx.lineWidth = style.beamWidth;
    for (let c = 0; c < 2; c++) {
      const [r, g, bl] = PALETTE[c];
      for (let lv = 0; lv < LEVELS; lv++) {
        const segs = this.buckets[c * LEVELS + lv];
        if (segs.length === 0) continue;
        const a = (lv + 1) / LEVELS;
        beamCtx.strokeStyle = `rgba(${r},${g},${bl},${a})`;
        beamCtx.beginPath();
        for (let i = 0; i < segs.length; i += 4) {
          beamCtx.moveTo(segs[i], segs[i + 1]);
          beamCtx.lineTo(segs[i + 2], segs[i + 3]);
        }
        beamCtx.stroke();
        segs.length = 0;
      }
    }
    this.drawBlips();

    // 2. Glow: blurred, half resolution.
    glowCtx.setTransform(1, 0, 0, 1, 0, 0);
    glowCtx.clearRect(0, 0, this.glow.width, this.glow.height);
    glowCtx.filter = `blur(${(style.glowRadius * s) / 2}px)`;
    glowCtx.drawImage(this.beam, 0, 0, this.glow.width, this.glow.height);
    glowCtx.filter = 'none';
    this.drawBlipHalos();

    // 3. Fade previous frame, then add glow and beam.
    ctx.setTransform(1, 0, 0, 1, 0, 0);
    ctx.globalCompositeOperation = 'source-over';
    ctx.globalAlpha = 1;
    ctx.fillStyle = `rgba(0,0,0,${1 - style.persistence})`;
    ctx.fillRect(0, 0, this.drawW, this.drawH);
    ctx.globalCompositeOperation = 'lighter';
    if (this.flashLevel > 0) {
      // Persistence keeps part of the earlier frames' flash, which adds up to
      // 1 / (1 - persistence) times the level; scale it so the background shows flashLevel.
      const [r, g, b] = PALETTE[Color.Green];
      ctx.fillStyle = `rgba(${r},${g},${b},${this.flashLevel * (1 - style.persistence)})`;
      ctx.fillRect(0, 0, this.drawW, this.drawH);
    }
    let gain = style.glowGain;
    while (gain > 0) {
      ctx.globalAlpha = Math.min(1, gain);
      ctx.drawImage(this.glow, 0, 0, this.drawW, this.drawH);
      gain -= 1;
    }
    ctx.globalAlpha = 1;
    ctx.drawImage(this.beam, 0, 0);

    // 4. Dwell spots, added after the glow so that they brighten the beam only and do not
    // swell the glow (which would saturate the green toward white). One fill per bucket.
    ctx.setTransform(s, 0, 0, s, this.offX, this.offY);
    const rad = (style.beamWidth * style.dwellSize) / 2;
    for (let c = 0; c < 2; c++) {
      const [r, g, bl] = PALETTE[c];
      for (let lv = 0; lv < LEVELS; lv++) {
        const pts = this.spots[c * LEVELS + lv];
        if (pts.length === 0) continue;
        ctx.fillStyle = `rgba(${r},${g},${bl},${(lv + 1) / LEVELS})`;
        ctx.beginPath();
        for (let i = 0; i < pts.length; i += 2) {
          ctx.moveTo(pts[i] + rad, pts[i + 1]);
          ctx.arc(pts[i], pts[i + 1], rad, 0, Math.PI * 2);
        }
        ctx.fill();
        pts.length = 0;
      }
    }
    ctx.setTransform(1, 0, 0, 1, 0, 0);
    ctx.globalCompositeOperation = 'source-over';
  }

  /** Blip cores, on the beam canvas. */
  private drawBlips(): void {
    const { beamCtx } = this;
    const rad = this.style.blipSize / 2;
    for (let i = 0; i < this.blips.length; i++) {
      const pts = this.blips[i];
      if (pts.length === 0) continue;
      const [r, g, b] = PALETTE[Math.floor(i / LEVELS)];
      beamCtx.fillStyle = `rgba(${r},${g},${b},${((i % LEVELS) + 1) / LEVELS})`;
      beamCtx.beginPath();
      for (let j = 0; j < pts.length; j += 2) {
        beamCtx.moveTo(pts[j] + rad, pts[j + 1]);
        beamCtx.arc(pts[j], pts[j + 1], rad, 0, Math.PI * 2);
      }
      beamCtx.fill();
    }
  }

  /** Blip halos, added to the blurred glow canvas (half resolution). Clears the blips. */
  private drawBlipHalos(): void {
    const { glowCtx, style } = this;
    const s = this.scale / 2;
    const rad = style.glowRadius * HALO_SIGMAS;
    glowCtx.globalCompositeOperation = 'lighter';
    for (let i = 0; i < this.blips.length; i++) {
      const pts = this.blips[i];
      if (pts.length === 0) continue;
      const [r, g, b] = PALETTE[Math.floor(i / LEVELS)];
      const peak = (style.blipHalo * ((i % LEVELS) + 1)) / LEVELS;
      // The gradient is centered on the origin, which is moved to each blip in turn.
      const halo = glowCtx.createRadialGradient(0, 0, 0, 0, 0, rad);
      for (let k = 0; k <= HALO_STOPS; k++) {
        const d = (k / HALO_STOPS) * HALO_SIGMAS;
        const a = k === HALO_STOPS ? 0 : peak * Math.exp((-d * d) / 2);
        halo.addColorStop(k / HALO_STOPS, `rgba(${r},${g},${b},${a.toFixed(4)})`);
      }
      glowCtx.fillStyle = halo;
      for (let j = 0; j < pts.length; j += 2) {
        glowCtx.setTransform(s, 0, 0, s, pts[j] * s, pts[j + 1] * s);
        glowCtx.fillRect(-rad, -rad, rad * 2, rad * 2);
      }
      pts.length = 0;
    }
    glowCtx.globalCompositeOperation = 'source-over';
  }
}
