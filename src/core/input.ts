// Keyboard state, mapped to the original input bits.

export const IN_FORWARD = 0x01;
export const IN_BACK = 0x02;
export const IN_LEFT = 0x04;
export const IN_RIGHT = 0x08;
export const IN_FIRE = 0x10;
export const IN_SHIFT = 0x20;

const GAME_KEYS = new Set([
  'KeyW', 'KeyA', 'KeyS', 'KeyD', 'ArrowLeft', 'ArrowRight', 'ArrowUp', 'ArrowDown',
  'Space', 'ShiftLeft', 'ShiftRight', 'Escape',
]);

export class Input {
  private down = new Set<string>();
  private pressedQueue: string[] = [];
  private listeners: Array<() => void> = [];

  constructor(target: Window) {
    target.addEventListener('keydown', (e) => {
      if (GAME_KEYS.has(e.code)) e.preventDefault();
      if (!e.repeat) this.pressedQueue.push(e.code);
      this.down.add(e.code);
      for (const l of this.listeners) l();
    });
    target.addEventListener('keyup', (e) => {
      if (GAME_KEYS.has(e.code)) e.preventDefault();
      this.down.delete(e.code);
    });
    target.addEventListener('blur', () => this.down.clear());
  }

  /** Called on any keydown (used to unlock audio). */
  onAnyKey(fn: () => void): void {
    this.listeners.push(fn);
  }

  isDown(code: string): boolean {
    return this.down.has(code);
  }

  /** Keys pressed since the last call (edge-triggered), in order. */
  takePressed(): string[] {
    const q = this.pressedQueue;
    this.pressedQueue = [];
    return q;
  }

  /** Original-style input bits for movement, fire and turret toggle. */
  bits(): number {
    let b = 0;
    if (this.isDown('KeyW')) b |= IN_FORWARD;
    if (this.isDown('KeyS')) b |= IN_BACK;
    if (this.isDown('KeyA')) b |= IN_LEFT;
    if (this.isDown('KeyD')) b |= IN_RIGHT;
    if (this.isDown('Space')) b |= IN_FIRE;
    if (this.isDown('ShiftLeft') || this.isDown('ShiftRight')) b |= IN_SHIFT;
    return b;
  }

  turretLeft(): boolean {
    return this.isDown('ArrowLeft');
  }

  turretRight(): boolean {
    return this.isDown('ArrowRight');
  }
}
