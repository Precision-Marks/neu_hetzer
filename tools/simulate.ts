// Headless simulation of the game logic for debugging (no rendering).
// Usage: npx tsx tools/simulate.ts [steps] [inputBits] [demo(0/1)]

(globalThis as unknown as { localStorage: unknown }).localStorage = {
  getItem: () => null,
  setItem: () => undefined,
};

const { Game } = await import('../src/game/world');
const { initRound, gameStep } = await import('../src/game/round');

const steps = Number(process.argv[2] ?? 600);
const input = Number(process.argv[3] ?? 0);
const demo = (process.argv[4] ?? '1') === '1';

const g = new Game({ trigger: () => undefined });
g.demo = demo;
initRound(g, true);
for (let i = 0; i <= steps; i++) {
  const res = gameStep(g, input);
  if (i % 60 === 0 || res !== 0) {
    const p = g.player;
    console.log(JSON.stringify({
      t: (i / 60).toFixed(1), res, f: Math.round(g.frames), st: p.status, heli: g.heli.state,
      cam: Math.round(g.camHeight), pos: [Math.round(p.x), Math.round(p.y)], v: [Math.round(p.vx), Math.round(p.vy)],
      view: Math.round(p.viewAngle), hull: Math.round(p.hullAngle), hq: g.hqs.map((h) => [h.status, Math.round(g.relX(h.x)), Math.round(g.relY(h.y))]),
      linx: g.linx.map((l) => [l.status, Math.round(g.relX(l.x)), Math.round(g.relY(l.y))]),
      blitz: g.blitz.length, pike: g.pike.length, shells: g.shells.length, armor: p.armor, lives: g.lives, score: g.score,
    }));
  }
  if (res !== 0) break;
}
