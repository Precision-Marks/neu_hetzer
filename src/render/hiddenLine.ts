// Hidden line removal for the 3D view (an option; the original draws see-through
// wireframes).
//
// Models are collected for one frame instead of drawn (view3d setModelSink). Their faces
// (modelFaces.ts) become opaque screen-space polygons, and every edge is cut analytically
// against the polygons in front of it, so the output stays line segments for the vector
// renderer. Along a projected segment both 1/z of the segment and 1/z of a face's plane
// are linear in the screen parameter, so "inside the polygon and behind the face" is a
// single interval per face. Faces are two-sided: for closed solids the back faces lie
// behind the front ones anyway, and it handles the open shells (helicopter, skids).

import { VectorRenderer, Color } from './vector';
import { VIEW, NEAR, PROJ, viewLine, type Model, type ModelSink } from './view3d';

/** Relative 1/z margin: a face must be this much nearer to hide a line (coplanar contact). */
const DEPTH_EPS = 1e-6;
/** Faces whose plane passes closer than this to the eye are seen edge-on and hide nothing. */
const MIN_PLANE_DIST = 1;
/** Projected faces smaller than this (logical px^2, doubled area) are ignored. */
const MIN_AREA2 = 1e-3;
/** Visible pieces shorter than this fraction of their segment are dropped. */
const MIN_PIECE = 1e-4;

interface Face {
  /** Object (drawModel call) the face belongs to. */
  obj: number;
  /** Model vertex indices of the face, to skip edges that lie on it. */
  verts: number[];
  /** Projected convex polygon as x, y pairs, with a positive signed area. */
  pts: number[];
  /** Plane as 1/z = a * sx + b * sy + c in screen coordinates. */
  a: number;
  b: number;
  c: number;
  minX: number;
  maxX: number;
  minY: number;
  maxY: number;
}

/** Faces of one object, with their common bounds for a quick rejection. */
interface Group {
  first: number;
  end: number;
  minX: number;
  maxX: number;
  minY: number;
  maxY: number;
  /** Largest 1/z (nearest point) of the group. */
  maxIz: number;
}

interface Edge {
  obj: number;
  /** Model vertex indices of the ends; -1 for lines that belong to no model. */
  va: number;
  vb: number;
  x1: number;
  y1: number;
  iz1: number;
  x2: number;
  y2: number;
  iz2: number;
  bright: number;
  color: Color;
  /** Clip to the 3D viewport when drawn (false for background lines). */
  clip: boolean;
}

export class HiddenLineRenderer implements ModelSink {
  private faces: Face[] = [];
  private groups: Group[] = [];
  private edges: Edge[] = [];
  private obj = 0;

  // Scratch for clipping a face against the near plane.
  private px: number[] = [];
  private py: number[] = [];
  private pz: number[] = [];
  private intervals: number[] = [];

  /** Start a new frame. */
  begin(): void {
    this.faces.length = 0;
    this.groups.length = 0;
    this.edges.length = 0;
    this.obj = 0;
  }

  addModel(model: Model, xs: Float64Array, ys: Float64Array, zs: Float64Array, bright: number, color: Color): void {
    const obj = ++this.obj;
    for (const [a, b] of model.edges) this.addEdge3(obj, a, b, xs, ys, zs, bright, color);
    if (!model.faces) return;
    const group: Group = {
      first: this.faces.length, end: 0,
      minX: Infinity, maxX: -Infinity, minY: Infinity, maxY: -Infinity, maxIz: 0,
    };
    for (const f of model.faces) {
      const face = this.projectFace(obj, f, xs, ys, zs);
      if (!face) continue;
      this.faces.push(face);
      group.minX = Math.min(group.minX, face.minX);
      group.maxX = Math.max(group.maxX, face.maxX);
      group.minY = Math.min(group.minY, face.minY);
      group.maxY = Math.max(group.maxY, face.maxY);
      for (let i = 0; i < face.pts.length; i += 2) {
        group.maxIz = Math.max(group.maxIz, face.a * face.pts[i] + face.b * face.pts[i + 1] + face.c);
      }
    }
    group.end = this.faces.length;
    if (group.end > group.first) this.groups.push(group);
  }

  /**
   * A line infinitely far away (the background mountains), in view coordinates. It is
   * hidden wherever a face covers it, and drawn without viewport clipping.
   */
  addFarLine(x1: number, y1: number, x2: number, y2: number, bright: number, color: Color = Color.Green): void {
    this.edges.push({ obj: 0, va: -1, vb: -1, x1, y1, iz1: 0, x2, y2, iz2: 0, bright, color, clip: false });
  }

  /** Draw the visible parts of all collected lines. */
  flush(r: VectorRenderer): void {
    for (const e of this.edges) this.drawVisible(r, e);
    this.begin();
  }

  private addEdge3(
    obj: number, va: number, vb: number,
    xs: Float64Array, ys: Float64Array, zs: Float64Array,
    bright: number, color: Color,
  ): void {
    let x1 = xs[va], y1 = ys[va], z1 = zs[va];
    let x2 = xs[vb], y2 = ys[vb], z2 = zs[vb];
    // Near plane clipping, as in drawEdge3.
    if (z1 < NEAR && z2 < NEAR) return;
    if (z1 < NEAR) {
      const t = (NEAR - z1) / (z2 - z1);
      x1 += (x2 - x1) * t; y1 += (y2 - y1) * t; z1 = NEAR;
    } else if (z2 < NEAR) {
      const t = (NEAR - z2) / (z1 - z2);
      x2 += (x1 - x2) * t; y2 += (y1 - y2) * t; z2 = NEAR;
    }
    this.edges.push({
      obj, va, vb,
      x1: VIEW.cx + (PROJ * x1) / z1, y1: VIEW.cy - (PROJ * y1) / z1, iz1: 1 / z1,
      x2: VIEW.cx + (PROJ * x2) / z2, y2: VIEW.cy - (PROJ * y2) / z2, iz2: 1 / z2,
      bright, color, clip: true,
    });
  }

  private projectFace(obj: number, f: number[], xs: Float64Array, ys: Float64Array, zs: Float64Array): Face | null {
    // Plane from the view-space vertices (Newell's method).
    let nx = 0, ny = 0, nz = 0;
    let cx = 0, cy = 0, cz = 0;
    const n = f.length;
    for (let i = 0; i < n; i++) {
      const p = f[i];
      const q = f[(i + 1) % n];
      nx += (ys[p] - ys[q]) * (zs[p] + zs[q]);
      ny += (zs[p] - zs[q]) * (xs[p] + xs[q]);
      nz += (xs[p] - xs[q]) * (ys[p] + ys[q]);
      cx += xs[p]; cy += ys[p]; cz += zs[p];
    }
    const len = Math.hypot(nx, ny, nz);
    if (len === 0) return null;
    nx /= len; ny /= len; nz /= len;
    const d = (nx * cx + ny * cy + nz * cz) / n;
    if (Math.abs(d) < MIN_PLANE_DIST) return null;

    // Clip the polygon to z >= NEAR (Sutherland-Hodgman, one plane).
    const { px, py, pz } = this;
    px.length = py.length = pz.length = 0;
    for (let i = 0; i < n; i++) {
      const p = f[i];
      const q = f[(i + 1) % n];
      const pIn = zs[p] >= NEAR;
      const qIn = zs[q] >= NEAR;
      if (pIn) { px.push(xs[p]); py.push(ys[p]); pz.push(zs[p]); }
      if (pIn !== qIn) {
        const t = (NEAR - zs[p]) / (zs[q] - zs[p]);
        px.push(xs[p] + (xs[q] - xs[p]) * t);
        py.push(ys[p] + (ys[q] - ys[p]) * t);
        pz.push(NEAR);
      }
    }
    const m = px.length;
    if (m < 3) return null;

    const pts: number[] = [];
    let minX = Infinity, maxX = -Infinity, minY = Infinity, maxY = -Infinity;
    for (let i = 0; i < m; i++) {
      const sx = VIEW.cx + (PROJ * px[i]) / pz[i];
      const sy = VIEW.cy - (PROJ * py[i]) / pz[i];
      pts.push(sx, sy);
      minX = Math.min(minX, sx); maxX = Math.max(maxX, sx);
      minY = Math.min(minY, sy); maxY = Math.max(maxY, sy);
    }
    let area2 = 0;
    for (let i = 0; i < m; i++) {
      const j = ((i + 1) % m) * 2;
      area2 += pts[i * 2] * pts[j + 1] - pts[j] * pts[i * 2 + 1];
    }
    if (Math.abs(area2) < MIN_AREA2) return null;
    if (area2 < 0) {
      // Reverse to one winding, so that the inside test has one sign.
      for (let i = 0, j = m - 1; i < j; i++, j--) {
        const tx = pts[i * 2], ty = pts[i * 2 + 1];
        pts[i * 2] = pts[j * 2]; pts[i * 2 + 1] = pts[j * 2 + 1];
        pts[j * 2] = tx; pts[j * 2 + 1] = ty;
      }
    }

    // On the plane n.P = d, with X = u Z and Y = v Z for u = (sx - cx) / PROJ and
    // v = -(sy - cy) / PROJ: 1/Z = (nx u + ny v + nz) / d.
    const a = nx / (PROJ * d);
    const b = -ny / (PROJ * d);
    const c = (nz - (nx * VIEW.cx) / PROJ + (ny * VIEW.cy) / PROJ) / d;
    return { obj, verts: f, pts, a, b, c, minX, maxX, minY, maxY };
  }

  private drawVisible(r: VectorRenderer, e: Edge): void {
    const iv = this.intervals;
    iv.length = 0;
    const exMin = Math.min(e.x1, e.x2), exMax = Math.max(e.x1, e.x2);
    const eyMin = Math.min(e.y1, e.y2), eyMax = Math.max(e.y1, e.y2);
    const izMin = Math.min(e.iz1, e.iz2);
    for (const g of this.groups) {
      if (g.maxIz <= izMin) continue; // the whole object is behind the line
      if (g.maxX < exMin || g.minX > exMax || g.maxY < eyMin || g.minY > eyMax) continue;
      for (let k = g.first; k < g.end; k++) {
        const f = this.faces[k];
        if (f.maxX < exMin || f.minX > exMax || f.maxY < eyMin || f.minY > eyMax) continue;
        // A line on the face itself (both ends are its vertices).
        if (f.obj === e.obj && f.verts.includes(e.va) && f.verts.includes(e.vb)) continue;
        this.hideBy(f, e);
      }
    }
    if (iv.length === 0) {
      this.emit(r, e, 0, 1);
      return;
    }
    // Merge the hidden intervals and draw the gaps between them.
    const order: number[] = [];
    for (let i = 0; i < iv.length; i += 2) order.push(i);
    order.sort((p, q) => iv[p] - iv[q]);
    let t = 0;
    for (const i of order) {
      if (iv[i] > t) this.emit(r, e, t, iv[i]);
      t = Math.max(t, iv[i + 1]);
      if (t >= 1) return;
    }
    this.emit(r, e, t, 1);
  }

  /** Add the part of e that f hides (inside its polygon and behind its plane), if any. */
  private hideBy(f: Face, e: Edge): void {
    let t0 = 0;
    let t1 = 1;
    const { x1, y1, x2, y2 } = e;
    // Behind the face: (face 1/z) - (line 1/z) * (1 + eps) > 0, linear in t.
    const k0 = f.a * x1 + f.b * y1 + f.c - e.iz1 * (1 + DEPTH_EPS);
    const k1 = f.a * x2 + f.b * y2 + f.c - e.iz2 * (1 + DEPTH_EPS);
    if (k0 <= 0 && k1 <= 0) return;
    if (k0 <= 0) t0 = k0 / (k0 - k1);
    else if (k1 <= 0) t1 = k0 / (k0 - k1);
    // Inside every side of the polygon.
    const p = f.pts;
    const m = p.length;
    for (let i = 0; i < m; i += 2) {
      const ax = p[i], ay = p[i + 1];
      const j = (i + 2) % m;
      const sx = p[j] - ax, sy = p[j + 1] - ay;
      const g0 = sx * (y1 - ay) - sy * (x1 - ax);
      const g1 = sx * (y2 - ay) - sy * (x2 - ax);
      if (g0 < 0 && g1 < 0) return;
      if (g0 < 0) t0 = Math.max(t0, g0 / (g0 - g1));
      else if (g1 < 0) t1 = Math.min(t1, g0 / (g0 - g1));
      if (t1 <= t0) return;
    }
    this.intervals.push(t0, t1);
  }

  private emit(r: VectorRenderer, e: Edge, t0: number, t1: number): void {
    if (t1 - t0 < MIN_PIECE) return;
    const dx = e.x2 - e.x1;
    const dy = e.y2 - e.y1;
    const ax = e.x1 + dx * t0, ay = e.y1 + dy * t0;
    const bx = e.x1 + dx * t1, by = e.y1 + dy * t1;
    if (e.clip) viewLine(r, ax, ay, bx, by, e.bright, e.color);
    else r.line(ax, ay, bx, by, e.bright, e.color);
  }
}
