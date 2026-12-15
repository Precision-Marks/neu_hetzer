// Drawing of the cosmetic impact effects (src/game/effects.ts) as 3D vector lines.

import type { Game } from '../game/world';
import type { Effect } from '../game/effects';
import { VectorRenderer, Color } from './vector';
import { depthBrightness, drawEdge3 } from './view3d';

interface ViewPt {
  x: number;
  y: number;
  z: number;
}

/** World point (absolute x, y; height u) to view space (X right, Y up, Z forward). */
function toView(g: Game, x: number, y: number, u: number): ViewPt {
  const rx = g.relX(x);
  const ry = g.relY(y);
  return { x: g.cam.lateral(rx, ry), y: u + g.cam.heightOffset, z: g.cam.depth(rx, ry) };
}

function seg(r: VectorRenderer, a: ViewPt, b: ViewPt, bright: number, color: Color): void {
  drawEdge3(r, a.x, a.y, a.z, b.x, b.y, b.z, bright, color);
}

export function drawEffects(r: VectorRenderer, g: Game): void {
  for (const e of g.effects) drawEffect(r, g, e);
}

function drawEffect(r: VectorRenderer, g: Game, e: Effect): void {
  const p = e.t / e.life; // 0 -> 1 over the lifetime
  const c = toView(g, e.x, e.y, e.u);
  if (c.z <= 0) return;
  const depthB = depthBrightness(c.z);

  switch (e.kind) {
    case 'streak': {
      // A fixed-length segment moving straight out at constant speed, at full brightness
      // (only the usual depth dimming) until it is switched off.
      const inner = e.speed * e.t;
      const outer = inner + e.segLen;
      const a = toView(g, e.x + e.dx * inner, e.y + e.dy * inner, e.u + e.du * inner);
      const b = toView(g, e.x + e.dx * outer, e.y + e.dy * outer, e.u + e.du * outer);
      seg(r, a, b, depthB, Color.White);
      return;
    }
    case 'debris': {
      // A small triangle spinning in a vertical plane; fades out over the last 40%.
      const fade = p < 0.6 ? 1 : 1 - (p - 0.6) / 0.4;
      const hx = Math.cos(e.heading);
      const hy = Math.sin(e.heading);
      const pts: ViewPt[] = [];
      for (let k = 0; k < 3; k++) {
        const a = e.spinAngle + (k * Math.PI * 2) / 3;
        const along = Math.cos(a) * e.size;
        const up = Math.sin(a) * e.size;
        pts.push(toView(g, e.x + hx * along, e.y + hy * along, e.u + up));
      }
      const b = fade * depthB;
      seg(r, pts[0], pts[1], b, Color.Green);
      seg(r, pts[1], pts[2], b, Color.Green);
      seg(r, pts[2], pts[0], b, Color.Green);
      return;
    }
  }
}
