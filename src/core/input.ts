// Keyboard state (plus keys held by the on-screen touch controls and gamepads), mapped
// to the original input bits.

export const IN_FORWARD = 0x01;
export const IN_BACK = 0x02;
export const IN_LEFT = 0x04;
export const IN_RIGHT = 0x08;
export const IN_FIRE = 0x10;

/** Stick deflection that counts as a pressed direction. */
const AXIS_THRESHOLD = 0.5;

/**
 * Gamepad buttons in the standard mapping (https://w3c.github.io/gamepad/#remapping),
 * as the keys they stand for.
 */
const PAD_BUTTONS: Array<[number, string]> = [
  [12, 'ArrowUp'], [13, 'ArrowDown'], [14, 'ArrowLeft'], [15, 'ArrowRight'], // D-pad
  [4, 'KeyZ'], [5, 'KeyX'], // LB / RB: turret
  [0, 'Space'], [7, 'Space'], // A / RT: fire
  [9, 'KeyP'], // START: pause
  [1, 'Pad'], [2, 'Pad'], [3, 'Pad'], [6, 'Pad'], [8, 'Pad'], // others: no key (resume from pause)
];

const GAME_KEYS = new Set([
  'ArrowUp', 'ArrowDown', 'ArrowLeft', 'ArrowRight', 'KeyZ', 'KeyX',
  'Space', 'KeyP', 'Pause',
]);

/**
 * Keys that pause the game. The original used ESC, but in full screen the browser takes
 * Esc to leave full screen and the page never sees it (docs/changes.md).
 */
export const PAUSE_KEYS: readonly string[] = ['KeyP', 'Pause'];

export class Input {
  private down = new Set<string>();
  /** Keys held by the on-screen touch controls (src/ui/touchControls.ts). */
  private virtualDown = new Set<string>();
  /** Keys held on gamepads (pollGamepads). */
  private padDown = new Set<string>();
  private pressedQueue: string[] = [];
  /** Characters typed on a physical keyboard (event.key), plus Backspace and Enter. */
  private typedQueue: string[] = [];
  private listeners: Array<() => void> = [];

  constructor(target: Window) {
    target.addEventListener('keydown', (e) => {
      if (GAME_KEYS.has(e.code)) e.preventDefault();
      if (!e.repeat) this.pressedQueue.push(e.code);
      const typed = e.key.length === 1 || e.key === 'Backspace' || e.key === 'Enter';
      if (!e.repeat && typed && !e.ctrlKey && !e.metaKey && !e.altKey) this.typedQueue.push(e.key);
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

  /**
   * Read the gamepads; call once per step. Buttons and sticks become keys, and newly
   * held keys are queued as presses.
   */
  pollGamepads(): void {
    const next = new Set<string>();
    for (const pad of navigator.getGamepads?.() ?? []) {
      if (!pad || !pad.connected) continue;
      for (const [i, code] of PAD_BUTTONS) if (pad.buttons[i]?.pressed) next.add(code);
      const [lx = 0, ly = 0, rx = 0] = pad.axes;
      if (ly < -AXIS_THRESHOLD) next.add('ArrowUp');
      if (ly > AXIS_THRESHOLD) next.add('ArrowDown');
      if (lx < -AXIS_THRESHOLD) next.add('ArrowLeft');
      if (lx > AXIS_THRESHOLD) next.add('ArrowRight');
      if (rx < -AXIS_THRESHOLD) next.add('KeyZ');
      if (rx > AXIS_THRESHOLD) next.add('KeyX');
    }
    for (const c of next) if (!this.padDown.has(c)) this.pressedQueue.push(c);
    this.padDown = next;
  }

  /** Queue a press without holding the key (touch buttons that act on the press only). */
  tap(code: string): void {
    this.pressedQueue.push(code);
  }

  isDown(code: string): boolean {
    return this.down.has(code) || this.virtualDown.has(code) || this.padDown.has(code);
  }

  /** Keys pressed since the last call (edge-triggered), in order. */
  takePressed(): string[] {
    const q = this.pressedQueue;
    this.pressedQueue = [];
    return q;
  }

  /**
   * Keys typed since the last call (event.key: characters, 'Backspace', 'Enter'). Only a
   * physical keyboard types: the touch controls and gamepads never send keydown events,
   * so a gamepad's LB (held as 'KeyZ') does not type a Z.
   */
  takeTyped(): string[] {
    const q = this.typedQueue;
    this.typedQueue = [];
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
