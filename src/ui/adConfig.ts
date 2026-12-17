// Ninja AdMax settings shared by the game page (src/ui/sideAds.ts) and the About pages
// (tools/aboutPages.ts). Both show the same two slots beside their content on desktops.

/**
 * Ad slot IDs from the AdMax dashboard (PC banner, AD_W × AD_H, asynchronous tag:
 * the value of data-admax-id). Without RIGHT there are no ads; LEFT is optional.
 */
export const ADMAX_ID_RIGHT: string = '5ff44027bb4d17b89b5529b7e0b74b7c';
export const ADMAX_ID_LEFT: string = '3ede8503ded6142a40e1445fa6b2e81c';

/** The AdMax SDK of the asynchronous tag. */
export const ADMAX_SDK_URL = 'https://adm.shinobi.jp/st/t.js';

/** Banner size in CSS pixels (wide skyscraper). */
export const AD_W = 160;
export const AD_H = 600;

/**
 * Smallest gap between a banner and the content or the window edge: controls and links
 * must not sit right next to a banner (AdMax terms 10.15).
 */
export const AD_MIN_GAP = 16;
