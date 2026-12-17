// Banner ad (Ninja AdMax) to the right of the game screen, for desktops only (also in full
// screen). It is always shown: when the spare width beside the game screen is too narrow
// for it, the game screen shrinks to make room.
//
// The AdMax SDK (asynchronous tag) reads the slots once, when it loads: it fills the
// elements of class "admax-ads" listed in window.admaxads and ignores slots added later.
// So the slot is made at start-up.

import { SCREEN_H, SCREEN_W, type Rect } from '../render/vector';
import { AD_H, AD_MIN_GAP as MIN_GAP, AD_W, ADMAX_ID, ADMAX_SDK_URL, ADS_ENABLED } from './adConfig';

/** The banner's place: top-left corner and scale (below 1 only in windows lower than AD_H). */
export interface AdPlace {
  x: number;
  y: number;
  scale: number;
}

export interface AdLayout {
  /** Area for the game screen (the renderer fits the screen into it, centered). */
  screen: Rect;
  ad: AdPlace;
}

/** Where the game screen and the banner go in a w × h window (CSS pixels). */
export function computeAdLayout(w: number, h: number): AdLayout {
  // A window lower than the banner shrinks the banner to fit.
  const scale = Math.min(1, h / AD_H);
  const y = Math.floor((h - AD_H * scale) / 2);
  const adW = Math.ceil(AD_W * scale);
  // Game screen scale without ads, and the screen width for a scale.
  const natural = Math.min(w / SCREEN_W, h / SCREEN_H);
  const width = (s: number) => Math.max(1, Math.floor(SCREEN_W * s));

  // Three even gaps: edge, game screen, banner, edge.
  const gameW = width(Math.min(natural, (w - adW - 3 * MIN_GAP) / SCREEN_W));
  const gap = Math.max(0, Math.floor((w - gameW - adW) / 3));
  return {
    screen: { x: gap, y: 0, w: gameW, h },
    ad: { x: gap + gameW + gap, y, scale },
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
  /** Called when the keyboard focus goes into the banner (a click on the ad). */
  onAdFocus: (() => void) | null = null;

  private readonly slot: HTMLElement;

  /**
   * The banner for this page, or null when ads are off or there is no ad ID.
   * `placeholder` draws an empty
   * frame instead of loading the ad (development; see main.ts).
   */
  static create(placeholder: boolean): SideAds | null {
    if (!placeholder && (!ADS_ENABLED || ADMAX_ID === '')) return null;
    return new SideAds(placeholder);
  }

  private constructor(placeholder: boolean) {
    this.slot = placeholder ? makePlaceholder() : makeSlot(ADMAX_ID);
    if (!placeholder) loadSdk();
    window.addEventListener('resize', () => this.place());
    document.addEventListener('fullscreenchange', () => this.place());
    // A click into an ad moves the focus into its iframe: the game no longer gets the keys.
    window.addEventListener('blur', () => {
      const el = document.activeElement;
      if (el && this.slot.contains(el)) this.onAdFocus?.();
    });
    this.place();
  }

  private layout(): AdLayout {
    return computeAdLayout(window.innerWidth, window.innerHeight);
  }

  /** Area for the game screen (VectorRenderer.fitArea). */
  screenArea(): Rect {
    return this.layout().screen;
  }

  private place(): void {
    const p = this.layout().ad;
    this.slot.style.transform = `translate(${p.x}px, ${p.y}px)` + (p.scale < 1 ? ` scale(${p.scale})` : '');
    this.onResize?.();
  }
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

/** Load the SDK after the slot is in the page, as the asynchronous tag does. */
function loadSdk(): void {
  const s = document.createElement('script');
  s.src = ADMAX_SDK_URL;
  s.async = true;
  document.body.appendChild(s);
}
