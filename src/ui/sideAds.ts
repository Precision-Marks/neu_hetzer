// Banner ads (Ninja AdMax) beside the game screen, for desktops only (also in full screen).
//
// The right banner is always shown: when the spare width beside the game screen is too
// narrow for it, the game screen shrinks to make room. The left banner is added only
// when both fit without shrinking the game screen (on wide monitors, where the screen
// is limited by the window height).
//
// The AdMax SDK (asynchronous tag) reads the slots once, when it loads: it fills the
// elements of class "admax-ads" listed in window.admaxads and ignores slots added later.
// So the slots are made at start-up: the right one always, the left one only when two
// fit the window then. If the window later gets too narrow for two, the left banner is
// hidden and the game screen takes its room back.

import { SCREEN_H, SCREEN_W, type Rect } from '../render/vector';
import {
  AD_H,
  AD_MIN_GAP as MIN_GAP,
  AD_W,
  ADMAX_ID_LEFT,
  ADMAX_ID_RIGHT,
  ADMAX_SDK_URL,
} from './adConfig';

interface Want {
  left: boolean;
  right: boolean;
}

/** A banner's place: top-left corner and scale (below 1 only in windows lower than AD_H). */
export interface AdPlace {
  x: number;
  y: number;
  scale: number;
}

export interface AdLayout {
  /** Area for the game screen (the renderer fits the screen into it, centered). */
  screen: Rect;
  left: AdPlace | null;
  right: AdPlace | null;
}

/** Where the game screen and the banners go in a w × h window (CSS pixels). */
export function computeAdLayout(w: number, h: number, want: Want): AdLayout {
  const full: Rect = { x: 0, y: 0, w, h };
  if (!want.right) return { screen: full, left: null, right: null };

  // A window lower than a banner shrinks the banners to fit, gaps and all.
  const scale = Math.min(1, h / AD_H);
  const y = Math.floor((h - AD_H * scale) / 2);
  const adW = Math.ceil(AD_W * scale);
  // Game screen scale without ads, and the screen width for a scale.
  const natural = Math.min(w / SCREEN_W, h / SCREEN_H);
  const width = (s: number) => Math.max(1, Math.floor(SCREEN_W * s));

  // Two banners, if they fit beside the unshrunk game screen: the game screen centered,
  // each banner centered in its side.
  if (want.left && (w - 2 * (adW + 2 * MIN_GAP)) / SCREEN_W >= natural) {
    const gameW = width(natural);
    const gameX = Math.floor((w - gameW) / 2);
    const rightX = gameX + gameW;
    return {
      screen: { x: gameX, y: 0, w: gameW, h },
      left: { x: Math.floor((gameX - adW) / 2), y, scale },
      right: { x: rightX + Math.floor((w - rightX - adW) / 2), y, scale },
    };
  }
  // One banner on the right: three even gaps (edge, game screen, banner, edge).
  const gameW = width(Math.min(natural, (w - adW - 3 * MIN_GAP) / SCREEN_W));
  const gap = Math.max(0, Math.floor((w - gameW - adW) / 3));
  return {
    screen: { x: gap, y: 0, w: gameW, h },
    left: null,
    right: { x: gap + gameW + gap, y, scale },
  };
}

declare global {
  interface Window {
    admaxads?: { admax_id: string; type: string }[];
  }
}

export class SideAds {
  /** Called when the layout may have changed (window size, full screen). */
  onResize: (() => void) | null = null;
  /** Called when the keyboard focus goes into a banner (a click on an ad). */
  onAdFocus: (() => void) | null = null;

  private readonly slots: { left: HTMLElement | null; right: HTMLElement | null };

  /**
   * The banners for this page, or null without a RIGHT ad ID. `placeholder` draws empty
   * frames instead of loading ads (development; see main.ts).
   */
  static create(placeholder: boolean): SideAds | null {
    if (!placeholder && ADMAX_ID_RIGHT === '') return null;
    const both = computeAdLayout(window.innerWidth, window.innerHeight, { left: true, right: true });
    const left = (placeholder || ADMAX_ID_LEFT !== '') && both.left !== null;
    return new SideAds({ left, right: true }, placeholder);
  }

  private constructor(
    private readonly want: Want,
    placeholder: boolean,
  ) {
    const make = (id: string) => (placeholder ? makePlaceholder() : makeSlot(id));
    this.slots = {
      right: make(ADMAX_ID_RIGHT),
      left: want.left ? make(ADMAX_ID_LEFT) : null,
    };
    if (!placeholder) loadSdk();
    window.addEventListener('resize', () => this.place());
    document.addEventListener('fullscreenchange', () => this.place());
    // A click into an ad moves the focus into its iframe: the game no longer gets the keys.
    window.addEventListener('blur', () => {
      const el = document.activeElement;
      if (el && (this.slots.left?.contains(el) || this.slots.right?.contains(el))) this.onAdFocus?.();
    });
    this.place();
  }

  private layout(): AdLayout {
    return computeAdLayout(window.innerWidth, window.innerHeight, this.want);
  }

  /** Area for the game screen (VectorRenderer.fitArea). */
  screenArea(): Rect {
    return this.layout().screen;
  }

  private place(): void {
    const l = this.layout();
    setPlace(this.slots.left, l.left);
    setPlace(this.slots.right, l.right);
    this.onResize?.();
  }
}

function setPlace(el: HTMLElement | null, p: AdPlace | null): void {
  if (!el) return;
  el.style.visibility = p ? 'visible' : 'hidden';
  if (p) el.style.transform = `translate(${p.x}px, ${p.y}px)` + (p.scale < 1 ? ` scale(${p.scale})` : '');
}

function makeFrame(): HTMLDivElement {
  const el = document.createElement('div');
  Object.assign(el.style, {
    position: 'fixed',
    left: '0',
    top: '0',
    width: `${AD_W}px`,
    height: `${AD_H}px`,
    overflow: 'hidden',
    transformOrigin: '0 0',
  } satisfies Partial<CSSStyleDeclaration>);
  document.body.appendChild(el);
  return el;
}

/** A slot in the format of the AdMax asynchronous tag. */
function makeSlot(id: string): HTMLElement {
  const frame = makeFrame();
  const ad = document.createElement('div');
  ad.className = 'admax-ads';
  ad.dataset.admaxId = id;
  ad.style.cssText = `display:inline-block;width:${AD_W}px;height:${AD_H}px`;
  frame.appendChild(ad);
  (window.admaxads ??= []).push({ admax_id: id, type: 'banner' });
  return frame;
}

function makePlaceholder(): HTMLElement {
  const frame = makeFrame();
  Object.assign(frame.style, {
    boxSizing: 'border-box',
    border: '1px dashed #3f3',
    color: '#3f3',
    font: `13px/${AD_H - 2}px sans-serif`,
    textAlign: 'center',
    opacity: '0.5',
  } satisfies Partial<CSSStyleDeclaration>);
  frame.textContent = `AD ${AD_W}×${AD_H}`;
  return frame;
}

/** Load the SDK after the slots are in the page, as the asynchronous tag does. */
function loadSdk(): void {
  const s = document.createElement('script');
  s.src = ADMAX_SDK_URL;
  s.async = true;
  document.body.appendChild(s);
}
