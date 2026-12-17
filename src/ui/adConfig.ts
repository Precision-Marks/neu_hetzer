// Ninja AdMax settings shared by the game page (src/ui/sideAds.ts) and the About pages
// (tools/aboutPages.ts). Both show the same slot to the right of their content on desktops.

/**
 * Whether the built site loads the ads. False: no ads and no ad code runs; the dev
 * server's ?ads=1 still draws empty frames where they go.
 */
export const ADS_ENABLED: boolean = false;

/**
 * Ad slot ID from the AdMax dashboard (PC banner, AD_W × AD_H, asynchronous tag: the
 * value of data-admax-id). Empty: no ads.
 */
export const ADMAX_ID: string = '5ff44027bb4d17b89b5529b7e0b74b7c';

/** The AdMax SDK of the asynchronous tag. */
export const ADMAX_SDK_URL = 'https://adm.shinobi.jp/st/t.js';

/** Banner size in CSS pixels (wide skyscraper). */
export const AD_W = 160;
export const AD_H = 600;

/**
 * Smallest gap between the banner and the content or the window edge: controls and links
 * must not sit right next to the banner (AdMax terms 10.15).
 */
export const AD_MIN_GAP = 16;
