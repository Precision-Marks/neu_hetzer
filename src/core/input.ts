// Keyboard state (plus keys held by the on-screen touch controls), mapped to the
// original input bits.

export const IN_FORWARD = 0x01;
export const IN_BACK = 0x02;
export const IN_LEFT = 0x04;
export const IN_RIGHT = 0x08;
export const IN_FIRE = 0x10;

const GAME_KEYS = new Set([
  'ArrowUp', 'ArrowDown', 'ArrowLeft', 'ArrowRight', 'KeyZ', 'KeyX',
  'Space', 'Escape',
]);

export class Input {
  private down = new Set<string>();
  /** Keys held by the on-screen touch controls (src/ui/touchControls.ts). */
  private virtualDown = new Set<string>();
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

  /** Called on any keydown or touch gesture (used to unlock audio). */
  onAnyKey(fn: () => void): void {
    this.listeners.push(fn);
  }

  /** Run the onAnyKey listeners from a touch gesture handler (pointerup / touchend). */
  notifyGesture(): void {
    for (const l of this.listeners) l();
  }

  /**
   * Replace the set of keys held by the touch controls. Keys that were not held before
   * are queued as presses, like a keydown.
   */
  setVirtual(codes: Iterable<string>): void {
    const next = new Set(codes);
    for (const c of next) if (!this.virtualDown.has(c)) this.pressedQueue.push(c);
    this.virtualDown = next;
  }

  /** Queue a press without holding the key (touch buttons that act on the press only). */
  tap(code: string): void {
    this.pressedQueue.push(code);
  }

  isDown(code: string): boolean {
    return this.down.has(code) || this.virtualDown.has(code);
  }

  /** Keys pressed since the last call (edge-triggered), in order. */
  takePressed(): string[] {
    const q = this.pressedQueue;
    this.pressedQueue = [];
    return q;
  }

  /** Original-style input bits for movement and fire. */
  bits(): number {
    let b = 0;
    if (this.isDown('ArrowUp')) b |= IN_FORWARD;
    if (this.isDown('ArrowDown')) b |= IN_BACK;
    if (this.isDown('ArrowLeft')) b |= IN_LEFT;
    if (this.isDown('ArrowRight')) b |= IN_RIGHT;
    if (this.isDown('Space')) b |= IN_FIRE;
    return b;
  }

  turretLeft(): boolean {
    return this.isDown('KeyZ');
  }

  turretRight(): boolean {
    return this.isDown('KeyX');
  }
}
