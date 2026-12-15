// Player hover tank (original player_update and helpers, 1000:0510-0e23).

import { K } from '../core/timing';
import { atan256, cos256, sin256, diff256, wrap256, turnToward } from '../core/angle';
import { IN_BACK, IN_FIRE, IN_FORWARD, IN_LEFT, IN_RIGHT } from '../core/input';
import { Color } from '../render/vector';
import {
  Game, Player, PL_DESTROYED, PL_DOCKING, PL_DROPPING, PL_NORMAL, SOUND_COLLIDE, SOUND_EXPLODE,
} from './world';

export function playerInit(g: Game): void {
  const p = new Player();
  if (g.demo) p.turnRate = (g.rand() & 4) === 0 ? 1 : -1;
  g.player = p;
}

/** Turret key state from the keyboard (Z / X). The original Shift toggle is dropped. */
export interface TurretKeys {
  left: boolean;
  right: boolean;
}

/** Original input-side turret handling (part of the key routine). */
export function playerTurretInput(p: Player, keys: TurretKeys): void {
  if (keys.left) {
    p.turretTurning = true;
    p.turretDir = 0;
  } else if (keys.right) {
    p.turretTurning = true;
    p.turretDir = 1;
  } else {
    // The turret stops as soon as the key is released, as in the original.
    p.turretTurning = false;
    p.turretRate = 0;
  }
}

/**
 * Length of the destroyed sequence on game over, in original frames. The original code
 * uses 0x1e + 0x10 (46 frames, 4.1 s at the nominal 11.3 fps). It is stretched to 112
 * frames (about 10 s) so that G A M E   O V E R stays on screen for a while.
 */
const GAME_OVER_END = 0x70;


/** Returns false when the player is lost (destroyed sequence finished). */
export function playerUpdate(g: Game, input: number): boolean {
  const alive = update(g, input);
  // The player always moves with its velocity (also while dropping or docking, and in the
  // demo where the original never ran player_move).
  const p = g.player;
  p.x += p.vx * K;
  p.y += p.vy * K;
  return alive;
}

function update(g: Game, input: number): boolean {
  const p = g.player;
  if (p.status === PL_DROPPING) {
    p.counter -= K;
    if (p.counter <= 0) p.status = PL_NORMAL;
    return true;
  }
  if (p.status === PL_DOCKING) {
    p.viewAngle = turnToward(p.viewAngle, p.hullAngle, 3 * K).angle;
    return true;
  }

  damagePanel(g);
  if (p.reloadCnt > 0) p.reloadCnt = Math.max(0, p.reloadCnt - K);

  if (p.status === PL_DESTROYED) {
    const before = p.counter;
    p.counter += K;
    // Retrigger once per original frame (not every 60 Hz step), so the sweep restarts
    // every ~5 VSYNC ticks and warbles like the original.
    if (before === 0 || Math.floor(p.counter) > Math.floor(before)) g.playSound(SOUND_EXPLODE);
    if (before < 0x10 && p.counter >= 0x10 && g.lives === 0) g.text.put(0x20, 0xf, 'G A M E   O V E R', Color.White);
    const end = g.lives === 0 ? GAME_OVER_END : 0x0a + 0x10;
    if (p.counter >= end) return false;
  }

  if (!g.demo) {
    move(p, input);
    turn(p, input);
    collide(g, p);
    if ((input & IN_FIRE) && p.reloadCnt <= 0 && p.status === PL_NORMAL) {
      p.reloadCnt = p.reloadTime;
      g.fireShell(p.x, p.y, p.viewAngle, 0x240, 0x1e, 0xf, 1);
    }
  } else if (p.status === PL_NORMAL) {
    // Demo: fire at random intervals and keep the turret spinning; no movement control.
    if (p.reloadCnt <= 0) {
      g.fireShell(p.x, p.y, p.viewAngle, 0x240, 0x1e, 0xf, 1);
      p.reloadCnt = (g.rand() % 0x1e) + 0x14;
      p.turnRate = p.turnRate < 1 ? 1 : -1;
    }
    p.viewAngle = wrap256(p.viewAngle + p.turnRate * K);
  }
  if (p.blockedTimer > 0) {
    p.blockedTimer -= K;
    if (p.blockedTimer <= 0) {
      g.text.put(0x34, 3, '        ');
      g.text.put(0x34, 4, '       ');
      g.text.put(0x34, 5, '         ');
    }
  }
  p.prevCollided = p.collided;
  p.collided = false;
  livesHud(g);
  g.inSight = false;
  return true;
}

/** Hover physics (original player_move). */
function move(p: Player, input: number): void {
  if (p.status !== PL_NORMAL) {
    if (p.speed > 3) p.speed -= 4 * K;
    p.vx = cos256(p.velAngle) * p.speed;
    p.vy = sin256(p.velAngle) * p.speed;
    return;
  }
  let s = p.speed > 0 ? Math.max(0, p.speed - 4 * K) : p.speed;
  p.vx = cos256(p.velAngle) * s;
  p.vy = sin256(p.velAngle) * s;
  const turning = (input & (IN_LEFT | IN_RIGHT)) !== 0;

  if (input & IN_FORWARD) {
    p.vx += cos256(p.hullAngle) * 0x20 * K;
    p.vy += sin256(p.hullAngle) * 0x20 * K;
    p.velAngle = atan256(p.vy, p.vx);
    s = Math.hypot(p.vx, p.vy);
    if (s * s >= p.fwdMaxSq * 64) {
      s = p.fwdMax;
      p.vx = cos256(p.velAngle) * s;
      p.vy = sin256(p.velAngle) * s;
    }
    if (!turning) alignSmall(p, p.hullAngle);
  } else if (input & IN_BACK) {
    if (s <= p.revMax) {
      p.vx -= cos256(p.hullAngle) * 0x20 * K;
      p.vy -= sin256(p.hullAngle) * 0x20 * K;
      p.velAngle = atan256(p.vy, p.vx);
      s = Math.hypot(p.vx, p.vy);
      if (s * s > p.revMaxSq * 64) {
        s = p.revMax;
        p.vx = cos256(p.velAngle) * s;
        p.vy = sin256(p.velAngle) * s;
      }
    }
    if (!turning) alignSmall(p, p.hullAngle + 0x80);
  } else {
    // Coasting: the velocity direction swings toward the hull direction at 1 unit/frame.
    if (s > 0) p.velAngle = atan256(p.vy, p.vx);
    const d = diff256(p.hullAngle, p.velAngle);
    if (Math.abs(d) < 128) p.velAngle = turnToward(p.velAngle, p.hullAngle, K).angle;
    p.vx = cos256(p.velAngle) * s;
    p.vy = sin256(p.velAngle) * s;
  }
  p.speed = s;
}

/** While thrusting, drift within +-15 units converges at 1 unit per 2 frames. */
function alignSmall(p: Player, target: number): void {
  const d = diff256(target, p.velAngle);
  if (d === 0 || Math.abs(d) > 0xf) return;
  p.velAngle = turnToward(p.velAngle, target, 0.5 * K).angle;
  p.vx = cos256(p.velAngle) * p.speed;
  p.vy = sin256(p.velAngle) * p.speed;
}

/** Hull and turret rotation (original player_turn). */
function turn(p: Player, input: number): void {
  if (p.status !== PL_NORMAL) {
    p.turnRate = decay(p.turnRate, 1 * K);
    p.hullAngle = wrap256(p.hullAngle + p.turnRate * K);
    p.viewAngle = wrap256(p.viewAngle + p.turnRate * K);
    return;
  }
  let r = p.turnRate;
  if (input & IN_RIGHT) {
    r = r > 0 ? 0 : Math.max(r - K, -p.rudder);
  } else if (input & IN_LEFT) {
    r = r < 0 ? 0 : Math.min(r + K, p.rudder);
  } else {
    r = decay(r, 2 * K);
  }
  p.turnRate = r;
  p.hullAngle = wrap256(p.hullAngle + r * K);
  p.viewAngle = wrap256(p.viewAngle + r * K);

  if (p.turretTurning) {
    if (p.turretDir === 0) {
      p.turretRate = p.turretRate >= 0 ? Math.min(p.turretRate + K, p.turretMax) : 0;
    } else {
      p.turretRate = p.turretRate <= 0 ? Math.max(p.turretRate - K, -p.turretMax) : 0;
    }
  }
  p.viewAngle = wrap256(p.viewAngle + p.turretRate * K);
}

function decay(v: number, step: number): number {
  if (v > 0) return Math.max(0, v - step);
  if (v < 0) return Math.min(0, v + step);
  return 0;
}

/** Bounce off obstacles, HQs and enemies (original player_collide). */
function collide(g: Game, p: Player): void {
  if (!p.collided && !g.hitsObstacle(0, 0, 0x100) && !g.hitsHq(0, 0, 0x100)) return;
  // Retrigger once per original frame (not every 60 Hz step). The original restarted the
  // sweep every ~5 VSYNC ticks while the contact lasted, so it warbles; retriggered on
  // every step it would hold one pitch.
  if (p.collideSoundFrame !== g.frame) {
    p.collideSoundFrame = g.frame;
    g.playSound(SOUND_COLLIDE);
  }
  p.collided = true;
  if (!p.prevCollided) {
    p.velAngle = wrap256(p.velAngle + 0x80);
    p.vx = -p.vx;
    p.vy = -p.vy;
  }
  p.blockedTimer = 5;
  g.text.put(0x34, 3, 'MOVEMENT');
  g.text.put(0x34, 4, 'BLOCKED');
  g.text.put(0x34, 5, 'BY OBJECT');
}

/** Damage warning panel (original hud_damage_panel). */
function damagePanel(g: Game): void {
  const p = g.player;
  if (p.armor === 100) return;
  if (p.warnTimer <= 0) {
    p.warnTimer = p.armor < 0x14 ? 0 : (p.armor - 0x14) / 0x10;
    g.text.put(0x16, 2, p.warnOn ? '       ' : 'W A R N');
    p.warnOn = !p.warnOn;
    // A zero period means toggling every frame.
    if (p.warnTimer <= 0) p.warnTimer = 1;
  } else {
    p.warnTimer -= K;
  }
  if (p.fwdMax < 0x80) g.text.put(0x16, 3, 'ENGINE');
  if (p.rudder < 3) g.text.put(0x16, 4, 'RUDDER');
  if (p.turretMax < 3) g.text.put(0x16, 5, 'TURRET');
  if (p.reloadTime > 10) g.text.put(0x16, 6, 'GUN');
}

/** Spare lives, up to 3 (original hud_lives; drawn as tank icons by the renderer). */
function livesHud(g: Game): void {
  g.livesShown = Math.min(3, Math.max(0, g.lives - 1));
}

/** Random part damage, one roll per 20 points (original player_damage_parts). */
function damageParts(g: Game, dmg: number): void {
  const p = g.player;
  for (let i = Math.floor(dmg / 0x14); i > 0; i--) {
    switch (g.rand() % 4) {
      case 0: {
        p.fwdMax -= (g.rand() % 0x20) + 0x10;
        if (p.fwdMax < 0x21) p.fwdMax = 0x20;
        const f = p.fwdMax >> 3;
        p.fwdMaxSq = f * f;
        p.revMax = Math.floor((p.fwdMax * 3) / 4);
        p.revMaxSq = (p.revMax >> 3) * f;
        break;
      }
      case 1:
        if (p.rudder > 1) p.rudder--;
        break;
      case 2:
        if (p.turretMax > 0) p.turretMax--;
        break;
      case 3:
        p.reloadTime += (g.rand() % 4) + 4;
        break;
    }
  }
}

/**
 * Apply an enemy shell hit. `shellAngle` is the shell's heading; returns nothing.
 * (Original player_check_hit after the box test.)
 */
export function playerHit(g: Game, damage: number, shell: { x: number; y: number; angle: number }): void {
  const p = g.player;
  g.flash();
  if (g.invincible || p.status !== PL_NORMAL) return;
  const dmg = directionFactor(damage, shell.angle, p.hullAngle);
  // Explosions are spawned from the shell record, as in the original.
  if (dmg < p.armor) {
    p.armor -= dmg;
    g.spawnExplosion(shell.x, shell.y, shell.angle, 0);
    damageParts(g, dmg);
  } else {
    p.status = PL_DESTROYED;
    p.sightOn = false;
    p.counter = 0;
    g.lives--;
    for (const [dx, dy] of [[0x140, 0x140], [-0x140, 0x140], [0x140, -0x140], [-0x140, -0x140]]) {
      g.spawnExplosion(shell.x + dx, shell.y + dy, shell.angle, 0);
    }
  }
}

/**
 * Hit-direction multiplier (original 30e5): shell heading nearly equal to the target's
 * heading means a hit from behind (x2), head-on x1, otherwise side x1.5.
 */
export function directionFactor(damage: number, shellAngle: number, targetAngle: number): number {
  const b = wrap256(Math.round(shellAngle - targetAngle));
  if (b < 0x21 || b > 0xdf) return damage * 2;
  if (b >= 0x60 && b < 0xa1) return damage;
  return (damage >> 1) + damage;
}

/** Start docking with the heli (original player_start_dock). */
export function playerStartDock(g: Game, heliAngle: number): void {
  const p = g.player;
  p.status = PL_DOCKING;
  p.hullAngle = heliAngle;
  p.vx = Math.floor(0xa0 / 64) * 63.75 * cos256(heliAngle);
  p.vy = Math.floor(0xa0 / 64) * 63.75 * sin256(heliAngle);
}
