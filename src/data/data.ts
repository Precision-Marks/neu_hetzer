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

function m(name: string): Model {
  return { ...(data.models[name] as Model), faces: MODEL_FACES[name] };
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
