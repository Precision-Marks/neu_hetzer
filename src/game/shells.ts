// Shells, hit tests and damage (original 1000:2e12-3299), explosion timers.

import { K } from '../core/timing';
import { cos256, sin256, wrap256 } from '../core/angle';
import { TABLES } from '../data/data';
import { Game, Shell, SOUND_HIT, PL_DOCKING, PL_NORMAL, wrap16 } from './world';
import { directionFactor, playerHit } from './player';
import { inViewCone } from '../render/view3d';
import { DRAW_DIST } from './enemies';
import { spawnImpactFx, type HitKind } from './effects';

const HB = TABLES.hitbox;

function idx64(a: number): number {
  return (Math.floor(wrap256(a)) & 0xff) % 0x40;
}

/** Coarse box test (original 3032): half size by the shell's heading, +0x20. */
function boxHit(s: Shell, table: number[], tx: number, ty: number): boolean {
  const half = table[idx64(s.angle)] + 0x20;
  return Math.abs(wrap16(tx - s.x)) <= half && Math.abs(wrap16(ty - s.y)) <= half;
}

/** Precise test in the shell's frame against a rotated square (original 2f9a). */
function preciseHit(s: Shell, table: number[], tx: number, ty: number, targetAngle: number): boolean {
  const b = s.angle - 0x40;
  const dx = wrap16(tx - s.x);
  const dy = wrap16(ty - s.y);
  const r = table[idx64(targetAngle - s.angle)];
  const u = cos256(b) * dx + sin256(b) * dy;
  if (Math.abs(u) > r) return false;
  const v = -sin256(b) * dx + cos256(b) * dy;
  return Math.abs(v) <= r;
}

function damageOf(s: Shell): number {
  return Math.ceil(s.life) * 2 + s.power;
}

/** Returns what the shell hit, or null (original 3132). Coordinates are absolute. */
function collide(g: Game, s: Shell): HitKind | null {
  // Obstacles (positions wrapped around the player).
  for (const o of g.obstacles) {
    const [rx, ry] = g.obstacleRel(o);
    const ox = g.player.x + rx;
    const oy = g.player.y + ry;
    if ((s.drawn && preciseHit(s, HB.obstacle, ox, oy, 0)) || boxHit(s, HB.obstacle, ox, oy)) return 'hard';
  }
  // HQs: no hit-direction factor.
  for (const h of g.hqs) {
    if (h.status === 0) continue;
    if (boxHit(s, HB.hq, h.x, h.y)) {
      const dmg = damageOf(s);
      if (dmg < h.hp) {
        h.hp -= dmg;
      } else {
        h.status = 1;
        h.timer = 6;
      }
      return 'armor';
    }
  }
  if (s.owner === 1) {
    for (const e of g.linx) {
      if (e.status === 12 || !e.visible) continue;
      if (boxHit(s, HB.linx, e.x, e.y)) {
        const dmg = directionFactor(damageOf(s), s.angle, e.angle);
        if (dmg < e.hp) e.hp -= dmg;
        else {
          e.status = 12;
          e.timer = 0;
          g.addScore(500);
          g.flash();
        }
        return 'armor';
      }
    }
    for (const e of g.blitz) {
      if (e.status === 4) continue;
      if (boxHit(s, HB.blitz, e.x, e.y)) {
        const dmg = directionFactor(damageOf(s), s.angle, e.angle);
        if (dmg < e.hp) e.hp -= dmg;
        else {
          e.status = 4;
          e.timer = 0;
          g.addTankScore(1000);
          g.flash();
        }
        return 'armor';
      }
    }
    for (const e of g.pike) {
      if (e.status === 4) continue;
      if (boxHit(s, HB.pike, e.x, e.y)) {
        const dmg = directionFactor(damageOf(s), s.angle, e.angle);
        if (dmg < e.hp) e.hp -= dmg;
        else {
          e.status = 4;
          e.timer = 0;
          g.addTankScore(1500);
          g.flash();
        }
        return 'armor';
      }
    }
    return null;
  }
  // Enemy shell against the player.
  const p = g.player;
  if (p.status === PL_DOCKING) return null;
  if (boxHit(s, HB.player, p.x, p.y)) {
    if (p.status === PL_NORMAL || g.invincible) playerHit(g, damageOf(s), s);
    else g.flash();
    return 'player';
  }
  return null;
}

export function shellsUpdate(g: Game): void {
  for (let i = g.shells.length - 1; i >= 0; i--) {
    const s = g.shells[i];
    if (s.impact) {
      s.impactT += K;
      if (s.impactT >= 4) g.shells.splice(i, 1);
      continue;
    }
    s.x += s.vx * K;
    s.y += s.vy * K;
    const hit = collide(g, s);
    if (hit) {
      s.impact = true;
      s.impactT = 0;
      g.playSound(SOUND_HIT);
      spawnImpactFx(g, s.x, s.y, hit);
      continue;
    }
    s.life -= K;
    if (s.life <= 0) {
      g.shells.splice(i, 1);
      continue;
    }
    const rx = g.relX(s.x);
    const ry = g.relY(s.y);
    s.drawn = inViewCone(g.cam, rx, ry);
    if (Math.max(Math.abs(rx), Math.abs(ry)) < DRAW_DIST) g.radar.push({ x: rx, y: ry });
  }
}

export function explosionsUpdate(g: Game): void {
  for (let i = g.explosions.length - 1; i >= 0; i--) {
    const e = g.explosions[i];
    e.t += K;
    if (e.t >= 16) g.explosions.splice(i, 1);
  }
  if (g.flashTimer > 0) g.flashTimer = Math.max(0, g.flashTimer - K);
}
