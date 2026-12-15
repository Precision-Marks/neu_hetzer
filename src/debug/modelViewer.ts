// Debug scene: shows every extracted model rotating in the 3D view.
// Keys: Left/Right = previous/next model, Up/Down = distance. ?hlr=1: hidden line removal.

import type { Scene } from '../scene';
import { VectorRenderer, Color } from '../render/vector';
import { Camera, VIEW, beginView, endView, drawViewFrame, drawModel, setModelSink, type Model } from '../render/view3d';
import { HiddenLineRenderer } from '../render/hiddenLine';
import { drawText, drawTextAt } from '../render/font';
import { MODELS } from '../data/data';
import type { Input } from '../core/input';
import { K } from '../core/timing';

const ENTRIES: Array<[string, Model]> = [
  ['OBSTACLE', MODELS.obstacle],
  ['LINX', MODELS.linx],
  ['BLITZ', MODELS.blitz],
  ['PIKE HULL', MODELS.pikeHull],
  ['PIKE TURRET', MODELS.pikeTurret],
  ['HQ BASE', MODELS.hqBase],
  ['HQ ANTENNA', MODELS.hqAntenna],
  ['HELI', MODELS.heli],
  ...MODELS.shellFrames.map((m, i): [string, Model] => [`SHELL ${i}`, m]),
  ...MODELS.debrisFrames.map((m, i): [string, Model] => [`DEBRIS ${i}`, m]),
];

export class ModelViewer implements Scene {
  private index = 0;
  private heading = 0;
  private dist = 1600;
  private cam = new Camera();
  private hl: HiddenLineRenderer | null = null;

  constructor(private input: Input) {
    const q = new URLSearchParams(location.search);
    this.index = Math.min(ENTRIES.length - 1, Math.max(0, Number(q.get('m') ?? 0)));
    this.heading = Number(q.get('h') ?? 0);
    if (q.get('hlr') === '1') this.hl = new HiddenLineRenderer();
  }

  update(): void {
    for (const key of this.input.takePressed()) {
      if (key === 'ArrowRight') this.index = (this.index + 1) % ENTRIES.length;
      if (key === 'ArrowLeft') this.index = (this.index + ENTRIES.length - 1) % ENTRIES.length;
    }
    if (this.input.isDown('ArrowUp')) this.dist = Math.max(300, this.dist - 40);
    if (this.input.isDown('ArrowDown')) this.dist = Math.min(9000, this.dist + 40);
    this.heading += 2 * K;
  }

  draw(r: VectorRenderer): void {
    const [name, model] = ENTRIES[this.index];
    this.cam.update();
    drawViewFrame(r, 1);
    // Ground reference: a few posts and the horizon.
    beginView(r);
    r.line(VIEW.left, VIEW.cy, VIEW.right, VIEW.cy, 0.3);
    if (this.hl) {
      this.hl.begin();
      setModelSink(this.hl);
    }
    drawModel(r, this.cam, MODELS.obstacle, -1400, this.dist + 1200, 0);
    drawModel(r, this.cam, model, 0, this.dist, this.heading);
    if (this.hl) {
      setModelSink(null);
      this.hl.flush(r);
    }
    endView(r);
    drawTextAt(r, 1, 1, 'NEU HETZER MODEL VIEWER');
    drawTextAt(r, 1, 3, `${this.index + 1}/${ENTRIES.length} ${name}`, 1, Color.White);
    drawTextAt(r, 1, 4, `DIST ${Math.round(this.dist)}  VERTS ${model.verts.length}  EDGES ${model.edges.length}`, 0.7);
    drawTextAt(r, 1, 6, '< > MODEL   UP/DOWN DISTANCE', 0.6);
    drawText(r, 400, 20, 'ABCDEFGHIJKLM', 0.9);
    drawText(r, 400, 40, 'NOPQRSTUVWXYZ', 0.9);
    drawText(r, 400, 60, '0123456789 !*.:-%?', 0.9);
  }
}
