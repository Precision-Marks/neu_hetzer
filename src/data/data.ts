// Typed access to data extracted from the original EXE (analysis/extract_data.py).

import raw from './hetzer_data.json';
import type { Model } from '../render/view3d';
import { MODEL_FACES } from '../render/modelFaces';

interface RawModel {
  verts: number[][];
  edges: number[][];
}

interface RawData {
  models: Record<string, RawModel | RawModel[]>;
  tables: {
    obstacles_xy: number[][];
    missions: { hq: number[][] }[];
    blitz_reload: number[];
    linx_reload: number[];
    pike_reload: number[];
    hq_spawn_interval: number[];
    level_score: number[];
    hitbox: Record<'obstacle' | 'blitz' | 'linx' | 'pike' | 'hq' | 'player', number[]>;
    crack_lines: number[][];
    mountain_steps: number[];
    impact_particles: number[][][];
    edge_offset: number[];
  };
}

const data = raw as unknown as RawData;

/**
 * Fixes of errors in the original model data, as [model, edge index, original edge, fixed edge].
 * LINX: the right rear lower edge is 5-4 in every one of the 16 pre-rotated sets, which
 * crosses the bottom diagonally; its mirror on the left side is 5-3, so 6-4 was meant.
 */
const EDGE_FIXES: Array<[string, number, [number, number], [number, number]]> = [
  ['linx', 9, [5, 4], [6, 4]],
];

function m(name: string): Model {
  const raw = data.models[name] as Model;
  const edges = raw.edges.map((e) => [...e]);
  for (const [model, i, [a0, b0], fixed] of EDGE_FIXES) {
    if (model !== name) continue;
    if (edges[i][0] !== a0 || edges[i][1] !== b0) throw new Error(`unexpected ${name} edge ${i}`);
    edges[i] = [...fixed];
  }
  return { ...raw, edges, faces: MODEL_FACES[name] };
}

export const MODELS = {
  obstacle: m('obstacle'),
  blitz: m('blitz'),
  linx: m('linx'),
  heli: m('heli'),
  pikeHull: m('pike_hull'),
  pikeTurret: m('pike_turret'),
  hqBase: m('hq_base'),
  hqAntenna: m('hq_antenna'),
  shellFrames: data.models['shell_frames'] as Model[],
  debrisFrames: data.models['debris_frames'] as Model[],
};

export const TABLES = data.tables;
