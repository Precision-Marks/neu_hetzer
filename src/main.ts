// Entry point: fixed 60 Hz step loop driving the active scene.

import { VectorRenderer } from './render/vector';
import { Input } from './core/input';
import { STEP_SEC } from './core/timing';
import type { Scene } from './scene';
import { ModelViewer } from './debug/modelViewer';
import { GameScene } from './game/gameScene';

const canvas = document.getElementById('screen') as HTMLCanvasElement;
const renderer = new VectorRenderer(canvas);
const input = new Input(window);
const params = new URLSearchParams(location.search);

const scene: Scene = params.has('viewer') ? new ModelViewer(input) : new GameScene(input);

// Debug: run N steps synchronously before the first frame (?debug=1&pre=N),
// so headless screenshots can capture a deterministic later state.
if (params.get('debug') === '1') {
  const pre = Number(params.get('pre') ?? 0);
  for (let i = 0; i < pre; i++) scene.update();
}

const MAX_STEPS = 5;
let acc = 0;
let last = performance.now();

function frame(now: number): void {
  acc += Math.min(0.25, (now - last) / 1000);
  last = now;
  let steps = 0;
  while (acc >= STEP_SEC && steps < MAX_STEPS) {
    scene.update();
    acc -= STEP_SEC;
    steps++;
  }
  if (steps === MAX_STEPS) acc = 0;
  if (steps > 0) {
    scene.draw(renderer);
    renderer.flush();
  }
  requestAnimationFrame(frame);
}
requestAnimationFrame(frame);
