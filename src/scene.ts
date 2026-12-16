// Scene interface: a fixed-step update and a draw call per 60 Hz frame.

import type { VectorRenderer } from './render/vector';

export interface Scene {
  update(): void;
  draw(r: VectorRenderer): void;
  /** Click or tap at a logical screen point; true if the scene used it. */
  tap?(x: number, y: number): boolean;
  /** Release of a click or tap (with user activation, so it may open a window). */
  release?(x: number, y: number): void;
  /** What is under the mouse at a logical screen point: tooltip ('' for none) and clickability. */
  hover?(x: number, y: number): { hint: string; clickable: boolean };
}
