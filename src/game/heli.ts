// Friendly jet helicopter: drop at round start, pickup after the mission (original 1000:33ba).
// Heli coordinates are relative to the player: the original never subtracted the player's
// motion from them.

import { K } from '../core/timing';
import { atan256, turnToward } from '../core/angle';
import { Game, cheb, moveBig } from './world';
import { playerStartDock } from './player';
import { Color } from '../render/vector';

export function heliInit(g: Game, showReady: boolean): void {
  if (showReady && !g.demo && !g.firstInit) {
    g.text.put(0x20, 10, 'READY FOR MISSION', Color.White);
    g.text.put(0x24, 12, 'GOOD LUCK !', Color.White);
  }
  g.camHeight = 0x1400;
  g.heli = { state: 1, angle: 0x40, x: 0, y: 0, timer: 0x14, alt: 0x14 };
}

/** White message centered on the screen. */
function putCentered(g: Game, row: number, text: string): void {
  g.text.putCentered(row, text, Color.White);
}

function clearRow(g: Game, row: number): void {
  g.text.put(1, row, ' '.repeat(80));
}

/**
 * Returns true when docking has finished (round clear).
 * `enemiesAlive`: any LINX/BLITZ/PIKE left (decides the bonus).
 */
export function heliUpdate(g: Game, enemiesAlive: boolean, missionDone: boolean): boolean {
  const h = g.heli;
  switch (h.state) {
    case 0:
      if (!missionDone) return false;
      g.heli = { state: 3, angle: 0x60, x: 0x1fff, y: 0x1fff, timer: 0, alt: 0x14 };
      g.text.put(0x20, 10, 'MISSION COMPLETED', Color.White);
      putCentered(g, 12, 'PREPARE FOR SKYHOOK');
      return false;

    case 1: // dropping the player: lower the camera
      if (missionDone) return true;
      h.timer -= K;
      if (h.timer > 0) {
        h.alt = Math.max(0, h.alt - K);
        g.camHeight = -Math.max(0, h.alt - 1) * 0x80;
        return false;
      }
      g.camHeight = 0;
      h.alt = 0;
      h.state = 2;
      if (!g.demo) {
        g.text.put(0x20, 10, '                 ');
        g.text.put(0x24, 12, '           ');
      }
      return false;

    case 2: // leaving
      if (h.x < -0x1fff || h.x > 0x1ffe || h.y < -0x1fff || h.y > 0x1ffe) {
        h.state = 0;
        return false;
      }
      if (h.y > 0x1df && h.alt < 255) h.alt = Math.min(255, h.alt + K);
      h.angle = turnToward(h.angle, atan256(h.y, h.x), K).angle;
      moveBig(h, h.angle, 0xc0, K);
      break;

    case 3: { // approaching for pickup
      const d = cheb(h.x, h.y);
      if (d < 0xc81) {
        if (h.alt >= 7) h.alt -= 2 * K;
        else if (h.alt > 0) h.alt = Math.max(0, h.alt - K);
      } else if (h.alt < 0x14) {
        h.alt += 2 * K;
      }
      h.angle = turnToward(h.angle, atan256(h.y, h.x) - 0x80, K).angle;
      moveBig(h, h.angle, 0x80, K);
      if (g.hitsPlayer(h.x, h.y, 0x80)) {
        playerStartDock(g, h.angle);
        h.state = 4;
        h.timer = 100;
        h.alt = 0;
        clearRow(g, 10);
        clearRow(g, 12);
        // Base bonus 500 x (mission + 1), doubled when no LINX/BLITZ/PIKE is left.
        // The doubling is shown as "X 2" so the reward for a clean sweep is visible.
        const base = 500 * (g.mission + 1);
        g.addScore(enemiesAlive ? base : base * 2);
        putCentered(g, 10, `GOOD WORK! BONUS ${base}${enemiesAlive ? '' : ' X 2'}`);
        putCentered(g, 12, 'PROCEED TO NEXT MISSION');
      }
      break;
    }

    case 4: // docking: lift the camera
      h.timer -= K;
      if (h.timer <= 0) return true;
      h.alt += K;
      g.camHeight = -(h.alt + 1) * 0x40;
      return false;
  }
  return false;
}

/**
 * Heli altitude as a world-space height offset (original yoff alt<<8, /4).
 * The original stepped one unit per 11.3 fps frame; the fractional altitude is kept
 * here so the climb and descent are smooth at 60 Hz.
 */
export function heliHeight(g: Game): number {
  return (g.heli.alt * 0x100) / 4;
}
