// Angles use the original unit: 256 per full turn, 0 = +X, 64 = +Y (counter-clockwise).
// They are kept as floating point numbers so that rotation can be smooth.

const RAD_PER_UNIT = (Math.PI * 2) / 256;

export function sin256(a: number): number {
  return Math.sin(a * RAD_PER_UNIT);
}

export function cos256(a: number): number {
  return Math.cos(a * RAD_PER_UNIT);
}

/** atan2 in 256 units, result in [0, 256). */
export function atan256(y: number, x: number): number {
  return wrap256(Math.atan2(y, x) / RAD_PER_UNIT);
}

/** Normalize to [0, 256). */
export function wrap256(a: number): number {
  const r = a % 256;
  return r < 0 ? r + 256 : r;
}

/** Signed difference a - b normalized to [-128, 128). */
export function diff256(a: number, b: number): number {
  return wrap256(a - b + 128) - 128;
}

/**
 * Rotate `cur` toward `target` by at most `step`.
 * Returns the new angle and whether the target was reached (mirrors cur_turn_toward).
 */
export function turnToward(cur: number, target: number, step: number): { angle: number; reached: boolean } {
  const d = diff256(target, cur);
  if (Math.abs(d) <= step) return { angle: wrap256(target), reached: true };
  return { angle: wrap256(cur + Math.sign(d) * step), reached: false };
}
