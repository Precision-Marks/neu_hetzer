// PC-98 beep sweep sounds (original VSYNC sound handler, 1000:4a8e-4c21).
// One square-wave voice; per VSYNC tick the highest-priority active sound sets the pitch.

import { VSYNC_HZ } from '../core/timing';
import type { SoundSink } from '../game/world';

/** 8253 counter #1 input clock (5/10 MHz-class machines). */
const BEEP_CLOCK = 2457600;
const VOLUME = 0.07;

/** Priority order as called by the original handler: fire, collide, explode, hit. */
const ORDER = [2, 4, 6, 3] as const;
const LENGTH: Record<number, number> = { 2: 0x1e, 3: 0x10, 4: 0x19, 6: 0x2f };

/** High byte of the divisor for sound `id` at remaining count `c`. */
function divisorHigh(id: number, c: number): number {
  switch (id) {
    case 2: return 0xff - c * 8;
    case 3: return 0xb4 - c * 8;
    case 4: return 0xb4 - c * 4;
    case 6: return 0xff - (c & 0xf) * 4 - (c & 0xf0) * 2;
  }
  return 0xff;
}

export class Beep implements SoundSink {
  private ctx: AudioContext | null = null;
  private osc: OscillatorNode | null = null;
  private gain: GainNode | null = null;
  private counters: Record<number, number> = { 2: 0, 3: 0, 4: 0, 6: 0 };
  private acc = 0;
  muted = false;

  /** Must be called from a user gesture (browser autoplay policy). */
  unlock(): void {
    if (this.ctx) {
      if (this.ctx.state === 'suspended') void this.ctx.resume();
      return;
    }
    const ctx = new AudioContext();
    const osc = ctx.createOscillator();
    osc.type = 'square';
    const gain = ctx.createGain();
    gain.gain.value = 0;
    osc.connect(gain).connect(ctx.destination);
    osc.start();
    this.ctx = ctx;
    this.osc = osc;
    this.gain = gain;
  }

  trigger(id: number): void {
    if (id in LENGTH) this.counters[id] = LENGTH[id];
  }

  /** Advance by `dt` seconds, running the original per-VSYNC logic. */
  step(dt: number): void {
    this.acc += dt * VSYNC_HZ;
    while (this.acc >= 1) {
      this.acc -= 1;
      this.tick();
    }
  }

  private tick(): void {
    let freq = 0;
    for (const id of ORDER) {
      const c = this.counters[id];
      if (c <= 0) continue;
      if (freq === 0) freq = BEEP_CLOCK / (Math.max(1, divisorHigh(id, c)) * 256);
      this.counters[id] = c - 1;
    }
    if (!this.ctx || !this.osc || !this.gain) return;
    const t = this.ctx.currentTime;
    if (freq > 0 && !this.muted) {
      this.osc.frequency.setValueAtTime(freq, t);
      this.gain.gain.setValueAtTime(VOLUME, t);
    } else {
      this.gain.gain.setValueAtTime(0, t);
    }
  }
}
