// Top-level flow: demo (attract mode), play, pause (original main / demo_loop).

import type { Scene } from '../scene';
import type { VectorRenderer } from '../render/vector';
import { Input, IN_FIRE, IN_SHIFT } from '../core/input';
import { STEP_SEC } from '../core/timing';
import { Game } from './world';
import { initRound, gameStep, StepResult } from './round';
import { playerTurretInput } from './player';
import { drawGame } from '../render/gameRender';
import { Beep } from '../audio/beep';

const PAUSE_MSG = 'PAUSED. HIT ESC TO QUIT';
/** Centered on the 80-column text screen, on the original STOPPED row. */
const PAUSE_COL = 40 - Math.floor(PAUSE_MSG.length / 2);
const PAUSE_ROW = 0x10;

export class GameScene implements Scene {
  private beep = new Beep();
  private g = new Game(this.beep);
  private paused = false;
  private debug: boolean;
  /** Debug: input bits forced on every step (?hold=N). */
  private hold = 0;

  constructor(private input: Input) {
    const q = new URLSearchParams(location.search);
    this.debug = q.get('debug') === '1';
    input.onAnyKey(() => this.beep.unlock());
    this.startDemo();
    if (this.debug) {
      this.hold = Number(q.get('hold') ?? 0);
      if (q.get('start') === '1') this.startGame();
    }
  }

  private resetScore(): void {
    this.g.score = 0;
    this.g.nextExtra = 10000;
  }

  private startDemo(): void {
    const g = this.g;
    g.demo = true;
    initRound(g, true);
    this.resetScore();
    g.level = 0;
    g.invincible = false;
    g.lives = 3;
    g.text.put(0x21, 9, 'HOVER TANK HETZER');
    g.text.put(0x23, 10, 'BY KEN INOUE');
    g.text.put(0x1f, 12, 'PUSH TRIGGER TO START');
  }

  private startGame(): void {
    const g = this.g;
    g.demo = false;
    g.level = 0;
    g.mission = 0;
    g.invincible = false;
    g.lives = 3;
    this.resetScore();
    initRound(g, true);
  }

  update(): void {
    const g = this.g;
    const pressed = this.input.takePressed();
    this.beep.step(STEP_SEC);

    if (this.paused) {
      if (pressed.length > 0) {
        this.paused = false;
        g.text.put(PAUSE_COL, PAUSE_ROW, ' '.repeat(PAUSE_MSG.length));
        // Esc while paused quits to the demo; any other key resumes.
        if (pressed.includes('Escape')) {
          this.startDemo();
          return;
        }
        if (this.debug && pressed.includes('KeyC')) this.finishRound(StepResult.RoundClear);
        if (this.debug && pressed.includes('KeyU')) g.invincible = !g.invincible;
      }
      return;
    }

    const bits = this.input.bits() | this.hold;
    if (g.demo) {
      if (bits & (IN_FIRE | IN_SHIFT)) {
        this.startGame();
        return;
      }
    } else if (pressed.includes('Escape')) {
      this.paused = true;
      g.text.put(PAUSE_COL, PAUSE_ROW, PAUSE_MSG);
      return;
    }

    playerTurretInput(g.player, {
      left: this.input.turretLeft(),
      right: this.input.turretRight(),
      shift: (bits & IN_SHIFT) !== 0,
    });
    const res = gameStep(g, bits);
    if (res !== StepResult.Continue) this.finishRound(res);
  }

  private finishRound(res: StepResult): void {
    const g = this.g;
    if (g.demo) {
      this.startDemo();
      return;
    }
    if (res === StepResult.RoundClear) {
      g.mission++;
      initRound(g, true);
    } else if (g.lives === 0) {
      this.startDemo();
    } else {
      initRound(g, false);
    }
  }

  draw(r: VectorRenderer): void {
    drawGame(r, this.g);
    if (this.debug) {
      const g = this.g;
      const p = g.player;
      document.title = JSON.stringify({
        f: Math.round(g.frames), st: p.status, heli: g.heli.state, cam: Math.round(g.camHeight),
        pos: [Math.round(p.x), Math.round(p.y)], v: [Math.round(p.vx), Math.round(p.vy)],
        view: Math.round(p.viewAngle), hq: g.hqs.map((h) => h.status), linx: g.linx.length,
        blitz: g.blitz.length, pike: g.pike.length, shells: g.shells.length, lives: g.lives, score: g.score,
      });
    }
  }
}
