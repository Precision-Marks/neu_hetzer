// Cosmetic shell-impact effects (not in the original; see docs/changes.md): ricochet
// streaks plus debris chips, chosen to keep a vector-graphics look.
// Visual only: they never change game state, never use the game RNG (Math.random instead)
// and run on real time in seconds rather than original frames. The original impact logic
// (the shell slot held for 4 frames) is left untouched in shells.ts.

import type { Game } from './world';

/** Which effects to use (?fx=...). 'orig' keeps the original white dot pattern. */
export const FxPreset = {
  Original: 'orig',
  /** Ricochet streaks + debris. */
  StreaksDebris: 'ce',
} as const;
export type FxPreset = (typeof FxPreset)[keyof typeof FxPreset];

export function parseFxPreset(v: string | null): FxPreset {
  return v === FxPreset.Original ? FxPreset.Original : FxPreset.StreaksDebris;
}

/** What the shell hit: indestructible objects, damageable targets, or the player. */
export type HitKind = 'hard' | 'armor' | 'player';

/** World height of the ground and of a flying shell (model units, eye level = 0). */
export const GROUND_U = -128;
const SHELL_U = 32;
const GRAVITY = 1400; // units/s^2, stylized (stronger than real scale)

/** Streaks fly in all horizontal directions, up to this elevation above or below level. */
const STREAK_MAX_ELEVATION = Math.PI / 3;
/** Streak travel distance relative to the first tuning (shortened to 2/3). */
const STREAK_SPEED_SCALE = 2 / 3;

interface Base {
  x: number;
  y: number;
  u: number;
  t: number;
  life: number;
}
export interface StreakFx extends Base {
  kind: 'streak';
  /** Unit direction. */
  dx: number;
  dy: number;
  du: number;
  /** Segment length (constant) and outward speed in units/s. */
  segLen: number;
  speed: number;
}
export interface DebrisFx extends Base {
  kind: 'debris';
  vx: number;
  vy: number;
  vu: number;
  /** Heading of the plane the triangle spins in, radians. */
  heading: number;
  spinAngle: number;
  spinRate: number;
  size: number;
  bounced: boolean;
}
export type Effect = StreakFx | DebrisFx;

const rnd = (a: number, b: number): number => a + Math.random() * (b - a);

/**
 * Random unit direction, uniform over the band of the sphere within +-maxEl of level
 * (sin(elevation) uniform, so directions are evenly spread by solid angle).
 */
function uniformDir(maxEl: number): [number, number, number] {
  const h = rnd(0, Math.PI * 2);
  const s = Math.sin(maxEl);
  const du = rnd(-s, s);
  const c = Math.sqrt(1 - du * du);
  return [Math.cos(h) * c, Math.sin(h) * c, du];
}

/** Spawn the impact effects for a shell that hit something at (x, y). */
export function spawnImpactFx(g: Game, x: number, y: number, kind: HitKind): void {
  // The original pattern is drawn from the shell record; impacts on the player happen at
  // the camera and only get the screen flash.
  if (g.fxPreset === FxPreset.Original || kind === 'player') return;
  const fx = g.effects;
  const u = SHELL_U;

  // Ricochet streaks: fixed-length segments flying out evenly in all directions at full
  // brightness, switched off at the end of their life (vector-monitor style, no fading).
  for (let i = 0; i < 7; i++) {
    const [dx, dy, du] = uniformDir(STREAK_MAX_ELEVATION);
    fx.push({
      kind: 'streak', x, y, u, dx, dy, du,
      segLen: rnd(70, 110), speed: rnd(700, 1000) * STREAK_SPEED_SCALE, t: 0, life: rnd(0.22, 0.32),
    });
  }

  // Debris chips, only from targets that take damage.
  if (kind === 'armor') {
    for (let i = 0; i < 4; i++) {
      const h = rnd(0, Math.PI * 2);
      const v = rnd(120, 350);
      fx.push({
        kind: 'debris', x, y, u,
        vx: Math.cos(h) * v, vy: Math.sin(h) * v, vu: rnd(250, 550),
        heading: rnd(0, Math.PI * 2), spinAngle: rnd(0, Math.PI * 2), spinRate: rnd(-12, 12),
        size: rnd(18, 32), bounced: false, t: 0, life: rnd(0.9, 1.3),
      });
    }
  }
}

/** Advance all effects by `dt` seconds. */
export function effectsUpdate(g: Game, dt: number): void {
  const fx = g.effects;
  for (let i = fx.length - 1; i >= 0; i--) {
    const e = fx[i];
    e.t += dt;
    if (e.t >= e.life) {
      fx.splice(i, 1);
      continue;
    }
    if (e.kind !== 'debris') continue;
    e.vu -= GRAVITY * dt;
    e.x += e.vx * dt;
    e.y += e.vy * dt;
    e.u += e.vu * dt;
    e.spinAngle += e.spinRate * dt;
    if (e.u < GROUND_U) {
      e.u = GROUND_U;
      if (!e.bounced) {
        // One damped bounce, then the chip slides to a stop.
        e.bounced = true;
        e.vu = -e.vu * 0.35;
        e.vx *= 0.6;
        e.vy *= 0.6;
        e.spinRate *= 0.5;
      } else {
        e.vu = 0;
        e.vx *= 0.9;
        e.vy *= 0.9;
        e.spinRate *= 0.9;
      }
    }
  }
}
