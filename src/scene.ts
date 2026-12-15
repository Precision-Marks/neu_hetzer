// Scene interface: a fixed-step update and a draw call per 60 Hz frame.

import type { VectorRenderer } from './render/vector';

export interface Scene {
  update(): void;
  draw(r: VectorRenderer): void;
  /** Click or tap at a logical screen point; true if the scene used it. */
  tap?(x: number, y: number): boolean;
}
