// Game state and shared helpers.
//
// Positions are absolute world coordinates (the original kept everything relative to the
// player; the result is the same). The player starts every round at the origin.
// All velocities are per original frame and timers count original frames; each 60 Hz step
// advances K original frames (see core/timing.ts).

import { Rng } from '../core/rng';
import { sin256, cos256 } from '../core/angle';
import { Camera, DISPLAY_ROWS } from '../render/view3d';
import { TextScreen } from './textScreen';
import { TABLES } from '../data/data';
import { FxPreset, type Effect } from './effects';

export const SOUND_FIRE = 2;
export const SOUND_HIT = 3;
export const SOUND_COLLIDE = 4;
export const SOUND_EXPLODE = 6;

/** Obstacles repeat with this period (original wrapped relative coords by 0x3fff). */
export const WORLD_PERIOD = 0x3fff;

/** BLITZ and PIKE kills that score, per HQ of the mission (port change, see addTankScore). */
export const SCORED_TANKS_PER_HQ = 6;

export interface SoundSink {
  trigger(id: number): void;
}

export const PL_NORMAL = 0;
export const PL_DESTROYED = 1;
export const PL_DROPPING = 2;
export const PL_DOCKING = 3;

export class Player {
  status = PL_DROPPING;
  counter = 0x14;
  x = 0;
  y = 0;
  hullAngle = 0x40;
  viewAngle = 0x40;
  velAngle = 0x40;
  speed = 0x60;
  vx = 0;
  vy = 0x60;
  armor = 100;
  fwdMax = 0x80;
  revMax = 0x60;
  fwdMaxSq = 0x100;
  revMaxSq = 0x90;
  rudder = 3;
  turretMax = 3;
  reloadTime = 10;
  reloadCnt = 0;
  turnRate = 0;
  turretRate = 0;
  /** 0 = left (CCW), 1 = right. Toggles each time the turret keys are released. */
  turretDir = 1;
  turretTurning = false;
  sightOn = true;
  collided = false;
  prevCollided = false;
  /** Original frame (Game.frame) of the last collision sound trigger. */
  collideSoundFrame = -1;
  blockedTimer = 0;
  warnTimer = 0;
  warnOn = false;
}

export interface Hq {
  status: number; // 0 none, 1 dying, 2 idle, 3 alert
  x: number;
  y: number;
  timer: number;
  hp: number;
  antenna: number;
}

export interface Linx {
  status: number; // 1-4 patrol, 5 turn, 6 scout, 7-10 evade, 11 attack, 12 dying
  angle: number;
  x: number;
  y: number;
  timer: number;
  hp: number;
  hqIndex: number;
  reload: number;
  /** Visible in the 3D view during the last update (original aux bit 7). */
  visible: boolean;
  /** Target angle for the current scripted turn (patrol/scout). */
  turnTarget: number;
}

export interface Tank {
  status: number; // 1 attack, 2/3 evade, 4 dying
  angle: number;
  turret: number;
  x: number;
  y: number;
  timer: number;
  hp: number;
  reload: number;
}

export interface Shell {
  owner: 1 | 2; // 1 = player, 2 = enemy
  angle: number;
  x: number;
  y: number;
  vx: number; // absolute displacement per original frame
  vy: number;
  life: number;
  power: number;
  impact: boolean;
  impactT: number;
  drawn: boolean;
}

export interface Explosion {
  x: number;
  y: number;
  angle: number;
  t: number; // 0..16 original frames
  height: number; // extra height (original units, /4 for world)
}

export interface Heli {
  state: number; // 0 gone, 1 dropping player, 2 leaving, 3 approaching, 4 docking
  angle: number;
  x: number; // relative to the player (the original never subtracted player motion here)
  y: number;
  timer: number;
  alt: number;
}

export class Game {
  readonly rng = new Rng();
  readonly text = new TextScreen();
  /**
   * Text on the display's own row grid, over the 3D view: the high score screens (an
   * addition, docs/hiscore.md). Only the scene writes it.
   */
  readonly overlay = new TextScreen(DISPLAY_ROWS, (row) => row);
  readonly cam = new Camera();

  demo = true;
  firstInit = true;
  lives = 3;
  score = 0;
  /** HUD high score: the best of the YOUR HI-SCORE table (the scene sets it). */
  hiScore = 0;
  nextExtra = 10000;
  level = 0;
  mission = 0;
  invincible = false;

  /** Original frame counter (fractional). */
  frames = 0;

  player = new Player();
  heli: Heli = { state: 0, angle: 0x40, x: 0, y: 0, timer: 0, alt: 0 };
  obstacles: Array<{ x: number; y: number }> = [];
  hqs: Hq[] = [];
  hqCount = 0;
  /** BLITZ and PIKE kills that have scored in this mission (kept when the player respawns). */
  scoredTanks = 0;
  /** Spare-tank icons shown in the HUD (the original printed ' *' per spare life). */
  livesShown = 0;

  /** Cosmetic impact effects (not in the original) and which set to use. */
  effects: Effect[] = [];
  fxPreset: FxPreset = FxPreset.StreaksDebris;
  linx: Linx[] = [];
  blitz: Tank[] = [];
  pike: Tank[] = [];
  shells: Shell[] = [];
  explosions: Explosion[] = [];

  /** Camera height offset in original units (127e); world units = value / 4. */
  camHeight = 0;
  flashTimer = 0;
  /** An enemy is within +-3 of the view direction (sight highlight). */
  inSight = false;
  /** Nearest HQ for the HUD direction display (null when all destroyed). */
  nearestHq: Hq | null = null;

  enemiesAlive = true;
  allHqDestroyed = false;

  /** Dots for the radar this frame, as player-relative positions. */
  radar: Array<{ x: number; y: number }> = [];

  constructor(public sound: SoundSink) {}

  get frame(): number {
    return Math.floor(this.frames);
  }

  rand(): number {
    return this.rng.rand();
  }

  // ---- coordinates ----

  // The original kept these coordinates as int16 relative to the player, so they
  // wrap with a 65536 period: no object is ever more than 0x8000 away.
  relX(x: number): number {
    return wrap16(x - this.player.x);
  }

  relY(y: number): number {
    return wrap16(y - this.player.y);
  }

  /** Player-relative obstacle position, wrapped into +-0x2000. */
  obstacleRel(o: { x: number; y: number }): [number, number] {
    return [wrapRel(o.x - this.player.x), wrapRel(o.y - this.player.y)];
  }

  // ---- collision boxes (original cur_hits_*) ----

  /** Enemy at relative (rx, ry) within box r+0xe0 of the player. Marks the player as collided. */
  hitsPlayer(rx: number, ry: number, r: number): boolean {
    if (this.player.status !== PL_NORMAL) return false;
    const s = r + 0xe0;
    if (Math.abs(rx) <= s && Math.abs(ry) <= s) {
      this.player.collided = true;
      return true;
    }
    return false;
  }

  hitsObstacle(rx: number, ry: number, r: number): boolean {
    const s = r + 0x80;
    for (const o of this.obstacles) {
      const [ox, oy] = this.obstacleRel(o);
      if (Math.abs(rx - ox) <= s && Math.abs(ry - oy) <= s) return true;
    }
    return false;
  }

  /** Note: the original scanned the first hqCount slots even if destroyed; we test live HQs. */
  hitsHq(rx: number, ry: number, r: number): boolean {
    const s = r + 0x100;
    for (const h of this.hqs) {
      if (h.status === 0) continue;
      if (Math.abs(rx - this.relX(h.x)) <= s && Math.abs(ry - this.relY(h.y)) <= s) return true;
    }
    return false;
  }

  /** Flag the sight highlight if `angle` (from the player) is within +-3 of the view. */
  checkInSight(angle: number): void {
    const d = (((angle - this.player.viewAngle) % 256) + 256 + 128) % 256 - 128;
    if (Math.abs(d) < 4) this.inSight = true;
  }

  // ---- events ----

  /**
   * Score a destroyed BLITZ or PIKE. Port change: only the first SCORED_TANKS_PER_HQ per
   * HQ of the mission score, so that waiting beside an HQ for its tanks cannot pay without
   * end (the original scored every tank).
   */
  addTankScore(n: number): void {
    if (this.demo) return;
    if (this.scoredTanks >= this.hqs.length * SCORED_TANKS_PER_HQ) return;
    this.scoredTanks++;
    this.addScore(n);
  }

  addScore(n: number): void {
    // The demo scores nothing, so the last game's score stays on show until the next game
    // (the original scored in the demo and cleared the score at every demo round).
    if (this.demo) return;
    const prevLevel = this.level;
    this.score += n;
    if (this.score >= this.nextExtra && this.lives !== 0) {
      this.lives++;
      this.nextExtra = this.nextExtra === 10000 ? 100000 : this.nextExtra + 100000;
      // Refresh the spare-tank icons together with the score. The original only redrew
      // them from player_update, which does not run while docking, so an extra life from
      // the mission bonus showed up only in the next round.
      this.livesShown = Math.min(3, Math.max(0, this.lives - 1));
    }
    // The HUD high score follows the score at once; it is saved with the initials at the
    // game over (YOUR HI-SCORE table, docs/hiscore.md).
    if (this.score > this.hiScore) this.hiScore = this.score;
    const th = TABLES.level_score;
    if (this.level < th.length && this.score >= th[this.level]) this.level++;
    void prevLevel;
  }

  playSound(id: number): void {
    if (!this.demo) this.sound.trigger(id);
  }

  flash(): void {
    this.flashTimer = 10;
  }

  spawnExplosion(x: number, y: number, angle: number, height: number): void {
    this.playSound(SOUND_EXPLODE);
    if (this.explosions.length < 10) this.explosions.push({ x, y, angle, t: 0, height });
  }

  /**
   * Fire a shell (original fire(speed, power, life)). Player shells (owner 1) go along the
   * view direction and inherit the player's velocity.
   */
  fireShell(x: number, y: number, angle: number, speed: number, power: number, life: number, owner: 1 | 2): void {
    if (this.shells.length >= 6) return;
    const half = speed >> 1;
    let vx = mulBig(cos256(angle), half);
    let vy = mulBig(sin256(angle), half);
    if (owner === 1) {
      vx += this.player.vx / 2;
      vy += this.player.vy / 2;
    }
    // Two half steps per original frame, in the player-relative frame; absolute = 2 * half.
    // The player-relative subtraction of the player's own motion cancels the +v/2 * 2 part.
    this.shells.push({
      owner, angle, x, y, vx: vx * 2, vy: vy * 2, life, power, impact: false, impactT: 0, drawn: false,
    });
    this.playSound(SOUND_FIRE);
  }
}

/** Wrap a relative coordinate into [-0x2000, 0x2000) with the original period. */
/** Wrap into [-0x8000, 0x8000), like int16 overflow in the original. */
export function wrap16(v: number): number {
  return v - Math.floor((v + 0x8000) / 0x10000) * 0x10000;
}

export function wrapRel(v: number): number {
  while (v >= 0x2000) v -= WORLD_PERIOD;
  while (v < -0x2000) v += WORLD_PERIOD;
  return v;
}

/** Chebyshev distance (original cur_dist_cheb). */
export function cheb(rx: number, ry: number): number {
  return Math.max(Math.abs(rx), Math.abs(ry));
}

/**
 * Original mul_sin_big/mul_cos_big: ((v >> 6) * sinTable) >> 2.
 * The magnitude is quantized to multiples of 64, which sets the effective speeds.
 */
export function mulBig(trig: number, v: number): number {
  return Math.floor(v / 64) * 63.75 * trig;
}

/** Move by `v` (original units, quantized like mul_big) along `angle`, scaled by `k`. */
export function moveBig(o: { x: number; y: number }, angle: number, v: number, k: number): void {
  o.x += mulBig(cos256(angle), v) * k;
  o.y += mulBig(sin256(angle), v) * k;
}
