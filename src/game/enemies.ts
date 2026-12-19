// Enemy AI: LINX (scout), BLITZ (medium tank), PIKE (heavy tank), HQ.
// Ported from 1000:2694 (BLITZ), 2c79 (LINX), 394c (PIKE), 3d5f (HQ).

import { K } from '../core/timing';
import { atan256, cos256, sin256, turnToward, wrap256, diff256 } from '../core/angle';
import { TABLES } from '../data/data';
import { Game, Linx, Tank, Hq, HQ_TANK_LIMIT, cheb, moveBig } from './world';
import { inViewCone } from '../render/view3d';

/** Draw distance (Chebyshev) for enemies. */
export const DRAW_DIST = 0x2d40;

// ------------------------------------------------------------------ spawning

export function spawnLinx(g: Game, hqIndex: number, dir: number, x: number, y: number): void {
  if (g.linx.length >= 8) return;
  g.linx.push({
    status: (dir & 3) + 1,
    angle: (dir & 3) * 0x40 + 0x20,
    x, y,
    timer: 0x14,
    hp: 0x1e,
    hqIndex,
    reload: TABLES.linx_reload[g.level],
    visible: false,
    turnTarget: 0,
  });
}

/** Returns false when the slot is full and no BLITZ was sent out. */
function spawnBlitz(g: Game, angle: number, x: number, y: number): boolean {
  if (g.blitz.length >= 1) return false;
  const reload = TABLES.blitz_reload[g.level];
  g.blitz.push({ status: 1, angle, turret: angle, x, y, timer: reload, hp: 0x28, reload });
  return true;
}

/** Returns false when the slots are full and no PIKE was sent out. */
function spawnPike(g: Game, angle: number, x: number, y: number): boolean {
  if (g.pike.length >= 2) return false;
  const reload = TABLES.pike_reload[g.level];
  g.pike.push({ status: 1, angle, turret: angle, x, y, timer: reload, hp: 0x64, reload });
  return true;
}

// ------------------------------------------------------------------ common

interface Ctx {
  rx: number;
  ry: number;
  /** Angle from the player to the enemy. */
  a: number;
  d: number;
}

function ctxOf(g: Game, o: { x: number; y: number }): Ctx {
  const rx = g.relX(o.x);
  const ry = g.relY(o.y);
  return { rx, ry, a: atan256(ry, rx), d: cheb(rx, ry) };
}

function blocked(g: Game, o: { x: number; y: number }): boolean {
  const rx = g.relX(o.x);
  const ry = g.relY(o.y);
  return g.hitsObstacle(rx, ry, 0xa0) || g.hitsHq(rx, ry, 0xa0);
}

function plotIfNear(g: Game, o: { x: number; y: number }, d: number): void {
  if (d < DRAW_DIST) g.radar.push({ x: g.relX(o.x), y: g.relY(o.y) });
}

// ------------------------------------------------------------------ BLITZ

export function blitzUpdate(g: Game): boolean {
  for (let i = g.blitz.length - 1; i >= 0; i--) {
    const e = g.blitz[i];
    if (e.status === 4) {
      g.blitz.splice(i, 1);
      g.spawnExplosion(e.x, e.y, e.angle, 0);
      continue;
    }
    const c = ctxOf(g, e);
    if (c.d < 0x2fff) g.checkInSight(c.a);
    if (e.timer > 0) e.timer = Math.max(0, e.timer - K);
    if (e.status === 2 || e.status === 3) {
      evade(g, e, c, 3, 0x70, false);
    } else {
      const turn = g.level < 6 ? 3 : 4;
      if (!g.hitsPlayer(c.rx, c.ry, 0xc0)) moveBig(e, e.angle, 0x70, K);
      if (blocked(g, e)) {
        startEvade(g, e, 0x70);
        continue;
      }
      const t = turnToward(e.angle, c.a - 0x80, turn * K);
      e.angle = t.angle;
      if (t.reached && e.timer <= 0) {
        e.timer = e.reload;
        g.fireShell(e.x, e.y, e.angle, 0x200, 0x14, 0xe, 2);
      }
    }
    plotIfNear(g, e, c.d);
  }
  return g.blitz.length > 0;
}

/** Back off after bumping into something, then turn away (BLITZ/PIKE status 2/3). */
function startEvade(g: Game, e: Tank, speed: number): void {
  e.status = (g.rand() >> 1) & 1 ? 2 : 3;
  e.timer = 0x28;
  moveBig(e, e.angle, -speed, K);
}

function evade(g: Game, e: Tank, c: Ctx, turnStep: number, speed: number, turret: boolean): void {
  if (g.hitsPlayer(c.rx, c.ry, 0xc0) || e.timer <= 0) {
    e.status = 1;
  } else if (e.timer >= 0x15) {
    moveBig(e, e.angle, -speed, K);
  } else {
    const dir = e.status === 3 ? -1 : 1;
    e.angle = wrap256(e.angle + dir * turnStep * K);
    if (turret) e.turret = wrap256(e.turret + dir * turnStep * K);
  }
}

// ------------------------------------------------------------------ PIKE

export function pikeUpdate(g: Game): boolean {
  for (let i = g.pike.length - 1; i >= 0; i--) {
    const e = g.pike[i];
    if (e.status === 4) {
      g.pike.splice(i, 1);
      g.spawnExplosion(e.x, e.y, e.angle, 0);
      continue;
    }
    const c = ctxOf(g, e);
    if (c.d < 0x2fff) g.checkInSight(c.a);
    if (e.timer > 0) e.timer = Math.max(0, e.timer - K);
    if (e.status === 2 || e.status === 3) {
      evade(g, e, c, 2, 0x60, true);
    } else {
      pikeAttack(g, e, c);
    }
    plotIfNear(g, e, c.d);
  }
  return g.pike.length > 0;
}

function pikeAttack(g: Game, e: Tank, c: Ctx): void {
  const turn = (g.level < 5 ? 2 : 3) * K;
  if (!g.hitsPlayer(c.rx, c.ry, 0xc0)) moveBig(e, e.angle, 0x60, K);
  if (blocked(g, e)) {
    e.status = g.rand() & 2 ? 2 : 3;
    e.timer = 0x28;
    moveBig(e, e.angle, -0x60, K);
    return;
  }
  const old = e.angle;
  if (c.d < 0xfff) {
    // Circle around the player: head perpendicular to the line of sight.
    const side = (wrap256(Math.round(c.a - e.angle)) & 0x80) === 0 ? c.a - 0x40 : c.a + 0x40;
    e.angle = turnToward(e.angle, side, turn).angle;
  } else {
    e.angle = turnToward(e.angle, c.a + 0x80, turn).angle;
  }
  e.turret = wrap256(e.turret + diff256(e.angle, old));
  const t = turnToward(e.turret, c.a + 0x80, turn);
  e.turret = t.angle;
  if (t.reached && e.timer <= 0) {
    e.timer = e.reload;
    g.fireShell(e.x, e.y, e.turret, 0x220, 0x28, 0x11, 2);
  }
}

// ------------------------------------------------------------------ LINX

export function linxUpdate(g: Game): boolean {
  for (let i = g.linx.length - 1; i >= 0; i--) {
    const e = g.linx[i];
    if (e.status === 12) {
      g.linx.splice(i, 1);
      g.spawnExplosion(e.x, e.y, e.angle, 0);
      continue;
    }
    if (e.timer > 0) e.timer = Math.max(0, e.timer - K);
    const c = ctxOf(g, e);
    if (c.d < 0x2fff) g.checkInSight(c.a);
    const close = g.hitsPlayer(c.rx, c.ry, 0xc0);
    if (e.status <= 5) linxPatrol(g, e, close);
    else if (e.status === 6) linxScout(g, e, close, c);
    else if (e.status <= 10) linxEvade(e, close);
    else linxAttack(g, e, close, c);

    // Visibility for hit tests and attack behaviour (original aux bit 7).
    const rx = g.relX(e.x);
    const ry = g.relY(e.y);
    e.visible = c.d < DRAW_DIST && inViewCone(g.cam, rx, ry);
    plotIfNear(g, e, c.d);
  }
  return g.linx.length > 0;
}

/** Bump into an obstacle/HQ: back off and evade (original 2877). */
function linxBump(g: Game, e: Linx): boolean {
  if (!blocked(g, e)) return false;
  if (e.status === 11) e.status = g.rand() & 2 ? 9 : 10;
  else e.status = g.rand() & 2 ? 7 : 8;
  e.timer = 0x28;
  moveBig(e, e.angle, -0x90, K);
  return true;
}

/** Status 1-4: diagonal patrol legs; 5: turn to an axis direction. */
function linxPatrol(g: Game, e: Linx, close: boolean): void {
  if (close) {
    e.status = 11;
    e.timer = 0;
    return;
  }
  if (e.timer <= 0) {
    if (e.status === 5) {
      e.angle = wrap256(Math.round(e.turnTarget));
      e.status = 6;
      e.timer = 0x28;
      e.turnTarget = -1;
      return;
    }
    e.status = 5;
    e.timer = 0x18;
    e.turnTarget = wrap256(e.angle - 4 * 0x18); // 24 frames at -4/frame
  }
  if (e.status === 5) {
    e.angle = turnToward(e.angle, e.turnTarget, 4 * K).angle;
    return;
  }
  if (0x14 - e.timer > 5 && e.visible && linxBump(g, e)) return;
  const v = 0x90 * K;
  switch (e.status) {
    case 1: e.x += v; e.y += v; break;
    case 2: e.x -= v; e.y += v; break;
    case 3: e.x -= v; e.y -= v; break;
    case 4: e.x += v; e.y -= v; break;
  }
}

/** Status 6: axis-aligned square search; when heading toward the player's line, report to the HQ. */
function linxScout(g: Game, e: Linx, close: boolean, c: Ctx): void {
  if (close) {
    e.status = 11;
    e.timer = 0;
    return;
  }
  if (e.timer <= 0) {
    // Turn right until aligned to the next axis direction, then run another leg.
    if (e.turnTarget < 0) {
      e.turnTarget = wrap256((Math.ceil(e.angle / 0x40) - 1) * 0x40);
    }
    const t = turnToward(e.angle, e.turnTarget, 4 * K);
    e.angle = t.angle;
    if (t.reached) {
      e.turnTarget = -1;
      e.timer = 0x28;
    }
    return;
  }
  const v = 0x90 * K;
  const ax = Math.round(e.angle) & 0xff;
  // "Spotted": within 0x2000 and the player lies ahead along the travel axis.
  let spotted = false;
  const near = c.d < 0x2000;
  if (ax === 0x00) { e.x += v; spotted = near && g.relX(e.x) < 1; }
  else if (ax === 0x40) { e.y += v; spotted = near && g.relY(e.y) < 1; }
  else if (ax === 0x80) { e.x -= v; spotted = near && g.relX(e.x) > -1; }
  else if (ax === 0xc0) { e.y -= v; spotted = near && g.relY(e.y) > -1; }
  if (spotted) {
    e.status = 11;
    e.timer = 0;
    alertHq(g, e.hqIndex);
  }
}

/** Status 7-10: back off, turn 60 units, then resume scouting (7/8) or attacking (9/10). */
function linxEvade(e: Linx, close: boolean): void {
  if (close) {
    e.status = 11;
    return;
  }
  if (e.timer > 0x14) {
    moveBig(e, e.angle, -0x90, K);
    return;
  }
  if (e.timer > 0) {
    const dir = e.status === 8 || e.status === 10 ? -1 : 1;
    e.angle = wrap256(e.angle + dir * 3 * K);
    return;
  }
  if (e.status === 7 || e.status === 8) {
    e.status = 6;
    e.timer = 0;
    e.turnTarget = -1;
    return;
  }
  e.status = 11;
}

/** Status 11: attack; turn away to reposition while reloading in view (hit and run). */
function linxAttack(g: Game, e: Linx, close: boolean, c: Ctx): void {
  const turn = (g.level < 5 ? 3 : 4) * K;
  if (!close) moveBig(e, e.angle, 0x90, K);
  if (c.d <= 0x2d3f && linxBump(g, e)) return;
  if (!e.visible || e.timer <= 0) {
    const t = turnToward(e.angle, c.a - 0x80, turn);
    e.angle = t.angle;
    if (t.reached && e.timer <= 0) {
      e.timer = e.visible ? e.reload : e.reload * 2;
      g.fireShell(e.x, e.y, e.angle, 0x240, 5, 0xd, 2);
    }
  } else {
    e.angle = turnToward(e.angle, c.a, turn).angle;
  }
}

// ------------------------------------------------------------------ HQ

/** HQ alerted by its scout (original 3bcb). */
function alertHq(g: Game, index: number): void {
  const h = g.hqs[index];
  if (h && h.status !== 0 && h.status !== 1 && h.status !== 3) {
    h.status = 3;
    h.timer = TABLES.hq_spawn_interval[g.level];
  }
}

/** Send this HQ's LINXes to attack (original 2a8d). */
function linxToAttack(g: Game, index: number): void {
  for (const l of g.linx) {
    if (l.hqIndex === index && l.status !== 0 && l.status < 11) {
      l.status = 11;
      l.timer = 0;
    }
  }
}

/** Returns true when all HQs are destroyed. */
export function hqUpdate(g: Game): boolean {
  let best = Infinity;
  g.nearestHq = null;
  g.hqs.forEach((h, idx) => {
    if (h.status === 0) return;
    const c = ctxOf(g, h);
    if (h.status === 1) {
      hqDying(g, h);
    } else {
      if (c.d <= best) {
        best = c.d;
        g.nearestHq = h;
      }
      if (h.status === 2) {
        if (c.d < 0x2000) {
          h.status = 3;
          h.timer = TABLES.hq_spawn_interval[g.level];
        }
      } else if (h.status === 3) {
        if (c.d > 0x1fff) h.status = 2;
        if (h.timer > 0) {
          h.timer -= K;
          if (h.timer <= 0) {
            linxToAttack(g, idx);
            const a = c.d > 0x1fff ? c.a - 0x80 : c.a;
            const sx = h.x + cos256(a) * 0x200;
            const sy = h.y + sin256(a) * 0x200;
            // Port change: an HQ sends out at most HQ_TANK_LIMIT tanks per mission. The
            // original sent them without end, so waiting beside an HQ scored without limit.
            // The random draw stays, so that the rest of the game keeps its sequence.
            const pike = (g.rand() & 7) < g.level;
            if (h.tanksSent < HQ_TANK_LIMIT) {
              const sent = pike ? spawnPike(g, a, sx, sy) : spawnBlitz(g, a, sx, sy);
              if (sent) h.tanksSent++;
            }
            h.timer = TABLES.hq_spawn_interval[g.level];
            if (c.d > 0x1fff) h.status = 2;
          }
        }
      }
    }
    if (h.status !== 0) {
      // The original turns the antenna 8 units per frame in both states 2 and 3.
      // Port change: double it while alerted (state 3) so the alert is visible.
      if (h.status > 1) h.antenna = wrap256(h.antenna + (h.status === 3 ? 16 : 8) * K);
      plotIfNear(g, h, c.d);
    }
  });
  hqDirectionHud(g);
  return g.hqCount === 0;
}

/** Destruction sequence: chained explosions over 6 frames (original 3cd2). */
function hqDying(g: Game, h: Hq): void {
  const before = Math.floor(h.timer);
  h.timer -= K;
  const after = Math.floor(h.timer);
  // Fire the events for each integer step crossed (6 -> 0).
  for (let t = before - 1; t >= after; t--) {
    switch (t) {
      case 5: g.spawnExplosion(h.x + 0x140, h.y + 0x140, 0, 5 * 0x80); break;
      case 4: g.spawnExplosion(h.x - 0x140, h.y + 0x140, 0, 4 * 0x80); g.flash(); break;
      case 3: g.spawnExplosion(h.x - 0x140, h.y - 0x140, 0, 3 * 0x80); break;
      case 2: g.spawnExplosion(h.x + 0x140, h.y - 0x140, 0, 2 * 0x80); g.flash(); break;
      case 0:
        h.status = 0;
        g.hqCount--;
        g.addScore(2000);
        g.flash();
        g.spawnExplosion(h.x, h.y, 0xf, 0);
        return;
    }
  }
}

/** "ENEMY TO FRONT/LEFT/RIGHT/REAR" relative to the hull, or MISSION COMPLETED. */
function hqDirectionHud(g: Game): void {
  const h = g.nearestHq;
  if (!h) {
    g.text.put(9, 3, ' MISSION ');
    g.text.put(9, 4, 'COMPLETED');
    return;
  }
  const a = atan256(g.relY(h.y), g.relX(h.x));
  g.checkInSight(a);
  const d = wrap256(Math.round(a - g.player.hullAngle));
  g.text.put(9, 3, 'E N E M Y');
  const s = (d + 0x20) & 0xff;
  let label: string;
  if (s < 0x40) label = 'TO FRONT';
  else if (s < 0x80) label = 'TO LEFT ';
  else if (s < 0xc0) label = 'TO REAR ';
  else label = 'TO RIGHT';
  g.text.put(9, 4, label);
}
