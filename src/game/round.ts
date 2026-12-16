// Round (mission) setup and the per-frame game update (original init_round, game_loop).

import { TABLES } from '../data/data';
import { Game, Hq } from './world';
import { playerInit, playerUpdate } from './player';
import { heliInit, heliUpdate } from './heli';
import { blitzUpdate, hqUpdate, linxUpdate, pikeUpdate, spawnLinx } from './enemies';
import { explosionsUpdate, shellsUpdate } from './shells';
import { K, STEP_SEC } from '../core/timing';
import { effectsUpdate } from './effects';

/**
 * Set up a round. `full`: new mission (all HQs from the mission table); otherwise the
 * player respawns and surviving HQs keep their damage.
 */
export function initRound(g: Game, full: boolean): void {
  g.rng.srand(Date.now() & 0xffffffff);
  g.frames = 0;
  g.text.clear();
  g.livesShown = 0;
  g.effects = [];
  playerInit(g);
  heliInit(g, full);
  g.linx = [];
  g.blitz = [];
  g.pike = [];
  initHqs(g, full);
  g.obstacles = TABLES.obstacles_xy.map(([x, y]) => ({ x, y }));
  g.shells = [];
  g.explosions = [];
  g.flashTimer = 0;
  g.enemiesAlive = true;
  g.allHqDestroyed = false;
  g.firstInit = false;
}

function initHqs(g: Game, full: boolean): void {
  const layout = TABLES.missions[g.mission % 8].hq;
  const twoLinx = g.mission >= 8;
  if (full) {
    g.hqs = layout.map(([x, y]): Hq => ({ status: 2, x, y, timer: 0, hp: 0x78, antenna: 0 }));
    g.hqCount = g.hqs.length;
    g.scoredTanks = 0;
  } else {
    // Surviving HQs return to their table positions (relative to the respawned player).
    g.hqs.forEach((h, i) => {
      if (h.status !== 0) {
        h.status = 2;
        h.x = layout[i][0];
        h.y = layout[i][1];
        h.timer = 0;
      }
    });
  }
  g.hqs.forEach((h, i) => {
    if (h.status === 0) return;
    const dir = (g.rand() >> 1) & 3;
    spawnLinx(g, i, dir, h.x, h.y);
    if (twoLinx) spawnLinx(g, i, (dir + 2) & 3, h.x, h.y);
  });
}

/** Result of one game step. */
export const StepResult = {
  Continue: 0,
  RoundClear: 1,
  PlayerLost: 2,
} as const;
export type StepResult = (typeof StepResult)[keyof typeof StepResult];

/** One 60 Hz step of the game (original game_loop body). */
export function gameStep(g: Game, input: number): StepResult {
  g.radar = [];
  g.cam.viewAngle = g.player.viewAngle;
  g.cam.update();
  const alive = playerUpdate(g, input);
  const docked = heliUpdate(g, g.enemiesAlive, g.allHqDestroyed);
  g.cam.viewAngle = g.player.viewAngle;
  g.cam.heightOffset = g.camHeight / 4;
  g.cam.update();
  const b = blitzUpdate(g);
  const l = linxUpdate(g);
  const p = pikeUpdate(g);
  g.enemiesAlive = b || l || p;
  g.allHqDestroyed = hqUpdate(g);
  shellsUpdate(g);
  explosionsUpdate(g);
  effectsUpdate(g, STEP_SEC);
  g.frames += K;
  if (!alive) return StepResult.PlayerLost;
  if (docked) return StepResult.RoundClear;
  return StepResult.Continue;
}
