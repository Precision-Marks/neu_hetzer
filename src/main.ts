// Entry point: fixed 60 Hz step loop driving the active scene.

import { VectorRenderer } from './render/vector';
import { Input } from './core/input';
import { STEP_SEC } from './core/timing';
import type { Scene } from './scene';
import { ModelViewer } from './debug/modelViewer';
import { GameScene } from './game/gameScene';
import { TouchControls } from './ui/touchControls';
import { Tooltip } from './ui/tooltip';
import { SideAds } from './ui/sideAds';

const canvas = document.getElementById('screen') as HTMLCanvasElement;
const renderer = new VectorRenderer(canvas);
const input = new Input(window);
const params = new URLSearchParams(location.search);

// Touch screens (phones, tablets) get on-screen controls; ?touch=1 / ?touch=0 forces it.
const touchParam = params.get('touch');
const touch =
  !params.has('viewer') &&
  (touchParam === '1' || (touchParam !== '0' && matchMedia('(pointer: coarse)').matches));

const scene: Scene = params.has('viewer') ? new ModelViewer(input) : new GameScene(input, { touch });

if (touch) {
  document.documentElement.classList.add('touch');
  renderer.maxDpr = 2; // phones are often 3x; the glow pass costs too much there
  const controls = new TouchControls(input);
  controls.onScreenTap = (x, y) => tapScreen(x, y);
  renderer.fitArea = () => controls.screenArea();
  controls.onResize = () => renderer.resize();
  renderer.resize();
  // Pause when the page goes to the background (app switch, incoming call).
  document.addEventListener('visibilitychange', () => {
    if (document.hidden && scene instanceof GameScene) scene.pause();
  });
  enterFullscreenOnTouch();
} else {
  // Desktops: banner ads beside the game screen. The built site loads real ads; the dev
  // server has none, or empty frames in their place with ?ads=1.
  const ads =
    params.has('viewer') || (!import.meta.env.PROD && params.get('ads') !== '1')
      ? null
      : SideAds.create(!import.meta.env.PROD);
  if (ads) {
    renderer.fitArea = () => ads.screenArea();
    ads.onResize = () => renderer.resize();
    ads.onAdFocus = () => {
      if (scene instanceof GameScene) scene.pause();
    };
    renderer.resize();
  }
  // Esc in full screen only leaves full screen (the browser keeps the key from
  // the page), so pause the game whenever full screen ends.
  document.addEventListener('fullscreenchange', () => {
    if (!document.fullscreenElement && scene instanceof GameScene) scene.pause();
  });
}

// Clicks on the game screen (HUD controls). On touch screens the controls' overlay
// receives the fingers and passes them on (onScreenTap above).
function tapScreen(clientX: number, clientY: number): boolean {
  const p = renderer.toLogical(clientX, clientY);
  return scene.tap?.(p.x, p.y) ?? false;
}
canvas.addEventListener('pointerdown', (e) => {
  if (tapScreen(e.clientX, e.clientY)) e.preventDefault();
});
// Releases, for the WEB link. On touch screens only touchend carries user activation
// (see enterFullscreenOnTouch), so touches are taken from there, the rest from pointerup.
function releaseScreen(clientX: number, clientY: number): void {
  const p = renderer.toLogical(clientX, clientY);
  scene.release?.(p.x, p.y);
}
window.addEventListener('pointerup', (e) => {
  if (e.pointerType !== 'touch') releaseScreen(e.clientX, e.clientY);
});
window.addEventListener('touchend', (e) => {
  const t = e.changedTouches[0];
  if (t) releaseScreen(t.clientX, t.clientY);
});

// Tooltips and the hand cursor for the HUD items under the mouse. Checked every frame,
// since the items change without the mouse moving (WEB link hidden in play, full screen).
const tooltip = new Tooltip();
let mouse: { x: number; y: number } | null = null;
canvas.addEventListener('pointermove', (e) => {
  mouse = e.pointerType === 'mouse' ? { x: e.clientX, y: e.clientY } : null;
});
canvas.addEventListener('pointerleave', () => (mouse = null));
function updateHover(): void {
  let hint = '';
  let clickable = false;
  if (mouse && scene.hover) {
    const p = renderer.toLogical(mouse.x, mouse.y);
    ({ hint, clickable } = scene.hover(p.x, p.y));
  }
  tooltip.update(hint, mouse?.x ?? 0, mouse?.y ?? 0);
  const cursor = clickable ? 'pointer' : '';
  if (canvas.style.cursor !== cursor) canvas.style.cursor = cursor;
}

/**
 * In the browser (not the installed app, which is full screen already), go full screen
 * on a touch, and again on the next touch after leaving it (back gesture). It must run
 * with user activation, which a touch grants when the finger lifts (touchend).
 * iPhone Safari has no Fullscreen API for pages, so this does nothing there.
 */
function enterFullscreenOnTouch(): void {
  const installed = matchMedia('(display-mode: fullscreen), (display-mode: standalone)').matches;
  if (installed || !document.fullscreenEnabled) return;
  let pending = false;
  input.onAnyKey(() => {
    // Both pointerup and touchend call this; only touchend carries user activation.
    if (pending || document.fullscreenElement || navigator.userActivation?.isActive === false) return;
    pending = true;
    document.documentElement
      .requestFullscreen({ navigationUI: 'hide' })
      .catch(() => {})
      .finally(() => (pending = false));
  });
}

// Offline support for the installed app (PWA). Not in development, to keep Vite's reload.
if (import.meta.env.PROD && 'serviceWorker' in navigator) {
  navigator.serviceWorker.register('./sw.js').catch(() => {});
}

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
    input.pollGamepads();
    scene.update();
    acc -= STEP_SEC;
    steps++;
  }
  if (steps === MAX_STEPS) acc = 0;
  if (steps > 0) {
    scene.draw(renderer);
    renderer.flush();
    updateHover();
  }
  requestAnimationFrame(frame);
}
requestAnimationFrame(frame);
