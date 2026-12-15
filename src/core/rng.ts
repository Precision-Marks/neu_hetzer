// Turbo C compatible rand()/srand() (LCG, 15-bit output).

export class Rng {
  private seed = 1;

  srand(seed: number): void {
    this.seed = seed >>> 0;
  }

  /** Returns 0..0x7fff like Turbo C rand(). */
  rand(): number {
    this.seed = (Math.imul(this.seed, 0x015a4e35) + 1) >>> 0;
    return (this.seed >>> 16) & 0x7fff;
  }
}
