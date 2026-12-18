// Vite plugin that turns README.md (Japanese) and README.en.md (English) into the site's
// About pages, so the two READMEs stay the only source of that text.
//
//   /about/     English, from README.en.md
//   /ja/about/  Japanese, from README.md
//
// It also writes sitemap.xml and robots.txt. The build emits the files into dist/; the dev
// server answers the same paths from memory. Every link inside a page is relative, so the
// build still works under a repository subpath (vite.config.ts keeps `base: './'`).
// The game's WEB link (src/game/gameScene.ts) opens these paths.
//
// On desktops the pages show the AdMax banner of the game page (src/ui/adConfig.ts) to
// the right of the text: see adsHtml.

import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { Marked, type Token } from 'marked';
import type { Plugin } from 'vite';
import { AD_H, AD_MIN_GAP, AD_W, ADMAX_ID, ADMAX_SDK_URL, ADS_ENABLED } from '../src/ui/adConfig.ts';

/** Canonical origin of the site, with the trailing slash. */
const SITE = 'https://hetzer.precision-marks.com/';
/** Repository web URL, for links to files that are not part of the site (docs/, LICENSE). */
const REPO = 'https://github.com/Precision-Marks/neu_hetzer';
/** README images are copied to this folder of the site. */
const IMAGE_DIR = 'docs/images/';
const SITE_IMAGE_DIR = 'images/';

type Lang = 'en' | 'ja';

interface Page {
  lang: Lang;
  /** Path of the page under the site root, with the trailing slash. */
  path: string;
  readme: string;
  title: string;
  description: string;
  ogLocale: string;
  footer: { privacy: string; privacyUrl: string; source: string; home: string; homeUrl: string };
}

const PAGES: Page[] = [
  {
    lang: 'en',
    path: 'about/',
    readme: 'README.en.md',
    title: 'NEU HETZER - About the game and how to play',
    description:
      'A browser revival of HETZER, a 3D wireframe hover-tank game for the NEC PC-9801 (1989): ' +
      'the mission, the enemies, scoring, controls and what changed from the original.',
    ogLocale: 'en_US',
    footer: {
      privacy: 'Privacy Policy',
      privacyUrl: 'https://precision-marks.com/privacy-policy/',
      source: 'Source code (GitHub)',
      home: 'Precision Marks',
      homeUrl: 'https://precision-marks.com/',
    },
  },
  {
    lang: 'ja',
    path: 'ja/about/',
    readme: 'README.md',
    title: 'NEU HETZER (ノイ ヘッツァー) - ゲームの紹介と遊び方',
    description:
      '1989 年に PC-9801 向けに作られた 3D ワイヤフレームの戦車ゲーム「HETZER」のブラウザ版復刻。' +
      'ミッション、敵、スコア、操作方法、原作からの変更点を紹介します。',
    ogLocale: 'ja_JP',
    footer: {
      privacy: 'プライバシーポリシー',
      privacyUrl: 'https://precision-marks.com/ja/privacy-policy/',
      source: 'ソースコード (GitHub)',
      home: 'Precision Marks',
      homeUrl: 'https://precision-marks.com/ja/',
    },
  },
];

/** Image files the READMEs show, copied from docs/images/. */
const IMAGES = ['title.png', 'gameplay.png'];

/** Width of main and footer, padding included (46rem + 2 × 1.25rem). */
const CONTENT_W = '48.5rem';
/** Window width from which the banner fits to the right of the centered text. */
const WIDE_MIN_W = 776 + 2 * (AD_W + 2 * AD_MIN_GAP);

// Banner (see adsHtml). Below WIDE_MIN_W it sits at the right edge, with the page narrowed
// to keep it clear of the text; from there in the middle of the right side.
const AD_STYLE = `
.ad {
  position: fixed; top: max(${AD_MIN_GAP}px, calc(50vh - ${AD_H / 2}px)); right: ${AD_MIN_GAP}px;
  width: ${AD_W}px; height: ${AD_H}px; overflow: hidden;
}
.ad-placeholder {
  box-sizing: border-box; border: 1px dashed var(--fg); opacity: 0.5;
  text-align: center; line-height: ${AD_H - 2}px; font-size: 13px;
}
html.ads body { padding-right: ${AD_W + 2 * AD_MIN_GAP}px; }
@media (min-width: ${WIDE_MIN_W}px) {
  html.ads body { padding-right: 0; }
  .ad { right: calc((100vw - ${CONTENT_W}) / 4 - ${AD_W / 2}px); }
}
`;

const STYLE = `
:root { color-scheme: dark; --fg: #46ff78; --bright: #b4ffc8; --dim: #2aa04c; --line: #1d5c31; --link: #e6ffee; }
html { background: #000; -webkit-text-size-adjust: 100%; }
body {
  margin: 0; color: var(--fg); background: #000;
  font: 16px/1.85 system-ui, -apple-system, "Hiragino Sans", "Noto Sans JP", "Yu Gothic UI", sans-serif;
  text-shadow: 0 0 6px rgba(70, 255, 120, 0.25);
}
main, footer { max-width: 46rem; margin: 0 auto; padding: 0 1.25rem; }
main { padding-top: 1.5rem; padding-bottom: 2.5rem; }
h1, h2, h3 {
  color: var(--bright); line-height: 1.4; letter-spacing: 0.04em;
  font-family: ui-monospace, "SF Mono", Menlo, Consolas, monospace;
  text-shadow: 0 0 8px rgba(70, 255, 120, 0.6);
}
h1 { font-size: 1.6rem; margin: 0.5em 0; }
h2 { font-size: 1.25rem; margin-top: 2.5em; padding-bottom: 0.3em; border-bottom: 1px solid var(--line); }
h3 { font-size: 1.15rem; }
h3 > a {
  display: inline-block; padding: 0.35em 1.2em; border: 1px solid var(--fg);
  color: var(--bright); text-decoration: none; box-shadow: 0 0 10px rgba(70, 255, 120, 0.35);
}
h3 > a:hover { background: rgba(70, 255, 120, 0.12); }
a { color: var(--link); text-underline-offset: 0.2em; }
a:hover { color: #fff; }
strong { color: var(--bright); }
ul { padding-left: 1.4em; }
table { border-collapse: collapse; margin: 1em 0; }
th, td { border: 1px solid var(--line); padding: 0.35em 0.9em; text-align: left; vertical-align: top; }
th { color: var(--bright); }
p[align="center"] { text-align: center; }
img { max-width: 100%; height: auto; border: 1px solid var(--line); vertical-align: top; }
::selection { background: var(--fg); color: #000; text-shadow: none; }
footer { padding-top: 1rem; padding-bottom: 2rem; border-top: 1px solid var(--line); font-size: 0.9rem; color: var(--dim); }
footer a { color: var(--fg); margin-right: 1.5em; }
${AD_STYLE}`;

/**
 * Script that adds the banner on desktops (not on touch screens), in the format of the
 * AdMax asynchronous tag, and then loads the SDK (nothing with ADS_ENABLED false). With
 * `real` false (dev server), ?ads=1 draws an empty frame in its place instead.
 */
function adsHtml(real: boolean): string {
  if (real && (!ADS_ENABLED || !ADMAX_ID)) return '';
  return `<script>
(() => {
  if (matchMedia('(pointer: coarse)').matches) return;
  const real = ${real};
  if (!real && !/[?&]ads=1(&|$)/.test(location.search)) return;
  const id = ${JSON.stringify(ADMAX_ID)};
  document.documentElement.classList.add('ads');
  const frame = document.createElement('div');
  frame.className = 'ad';
  if (real) {
    const ad = document.createElement('div');
    ad.className = 'admax-ads';
    ad.dataset.admaxId = id;
    ad.style.cssText = 'display:inline-block;width:${AD_W}px;height:${AD_H}px';
    frame.appendChild(ad);
    (window.admaxads = window.admaxads || []).push({ admax_id: id, type: 'banner' });
  } else {
    frame.classList.add('ad-placeholder');
    frame.textContent = 'AD ${AD_W}\u00d7${AD_H}';
  }
  document.body.appendChild(frame);
  if (real) {
    const s = document.createElement('script');
    s.src = '${ADMAX_SDK_URL}';
    s.async = true;
    document.body.appendChild(s);
  }
})();
</script>`;
}

function esc(s: string): string {
  return s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;');
}

/** Relative path from a page back to the site root ('about/' → '../'). */
function toRoot(page: Page): string {
  return '../'.repeat(page.path.split('/').filter(Boolean).length);
}

/** Rewrites a link of a README for the page made from it. */
function mapHref(href: string, page: Page): string {
  const root = toRoot(page);
  if (href === SITE) return root;
  if (/^[a-z]+:|^#/i.test(href)) return href;
  const other = PAGES.find((p) => p.readme === href);
  if (other) return root + other.path;
  if (href.startsWith(IMAGE_DIR)) return root + SITE_IMAGE_DIR + href.slice(IMAGE_DIR.length);
  return `${REPO}/blob/main/${href}`;
}

/** Heading id the way GitHub makes it, so that the READMEs' #links work on both. */
function headingSlug(text: string): string {
  return text
    .trim()
    .toLowerCase()
    .replace(/[^\p{L}\p{M}\p{N}\p{Pc} -]/gu, '')
    .replace(/ /g, '-');
}

function renderPage(rootDir: string, page: Page, beacon: string, real: boolean): string {
  const md = readFileSync(resolve(rootDir, page.readme), 'utf8');
  const marked = new Marked({
    gfm: true,
    renderer: {
      heading({ tokens, depth }) {
        const id = headingSlug(this.parser.parseInline(tokens, this.parser.textRenderer));
        return `<h${depth} id="${esc(id)}">${this.parser.parseInline(tokens)}</h${depth}>\n`;
      },
    },
    walkTokens(token: Token) {
      if (token.type === 'link' || token.type === 'image') {
        token.href = mapHref(token.href, page);
      } else if (token.type === 'html') {
        // Raw HTML in the README (the screenshots): rewrite src attributes.
        const fix = (s: string) => s.replace(/\bsrc="([^"]+)"/g, (_, src: string) => `src="${mapHref(src, page)}"`);
        token.raw = fix(token.raw);
        token.text = fix(token.text);
      }
    },
  });
  const body = marked.parse(md, { async: false });
  const root = toRoot(page);
  const alternates = PAGES.map(
    (p) => `<link rel="alternate" hreflang="${p.lang}" href="${SITE}${p.path}">`,
  ).join('\n  ');
  const f = page.footer;
  return `<!DOCTYPE html>
<html lang="${page.lang}">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>${esc(page.title)}</title>
  <meta name="description" content="${esc(page.description)}">
  <meta name="theme-color" content="#000000">
  <meta name="author" content="Takeshi Inoue">
  <link rel="canonical" href="${SITE}${page.path}">
  ${alternates}
  <link rel="alternate" hreflang="x-default" href="${SITE}${PAGES[0].path}">
  <link rel="icon" type="image/png" href="${root}icons/icon-192.png">
  <link rel="apple-touch-icon" href="${root}icons/apple-touch-icon.png">
  <meta property="og:type" content="website">
  <meta property="og:site_name" content="Precision Marks">
  <meta property="og:title" content="${esc(page.title)}">
  <meta property="og:description" content="${esc(page.description)}">
  <meta property="og:url" content="${SITE}${page.path}">
  <meta property="og:image" content="${SITE}og-image.png">
  <meta property="og:locale" content="${page.ogLocale}">
  <meta name="twitter:card" content="summary_large_image">
  <style>${STYLE}</style>
</head>
<body>
<main>
${body}
</main>
<footer>
  <a href="${f.privacyUrl}">${esc(f.privacy)}</a>
  <a href="${REPO}">${esc(f.source)}</a>
  <a href="${f.homeUrl}">${esc(f.home)}</a>
</footer>
${adsHtml(real)}
${beacon}
</body>
</html>
`;
}

function sitemap(): string {
  const alternates = PAGES.map(
    (p) => `    <xhtml:link rel="alternate" hreflang="${p.lang}" href="${SITE}${p.path}"/>`,
  ).join('\n');
  const urls = [
    `  <url>\n    <loc>${SITE}</loc>\n  </url>`,
    ...PAGES.map((p) => `  <url>\n    <loc>${SITE}${p.path}</loc>\n${alternates}\n  </url>`),
  ];
  return `<?xml version="1.0" encoding="UTF-8"?>
<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9" xmlns:xhtml="http://www.w3.org/1999/xhtml">
${urls.join('\n')}
</urlset>
`;
}

const ROBOTS = `User-agent: *\nAllow: /\n\nSitemap: ${SITE}sitemap.xml\n`;

/**
 * @param beacon HTML added at the end of each page in the build (the analytics beacon);
 *   the dev server leaves it out.
 */
export function aboutPages(beacon = ''): Plugin {
  let rootDir = process.cwd();
  return {
    name: 'neu-hetzer-about-pages',
    configResolved(config) {
      rootDir = config.root;
    },
    generateBundle() {
      for (const page of PAGES) {
        this.emitFile({ type: 'asset', fileName: `${page.path}index.html`, source: renderPage(rootDir, page, beacon, true) });
      }
      for (const name of IMAGES) {
        this.emitFile({
          type: 'asset',
          fileName: SITE_IMAGE_DIR + name,
          source: readFileSync(resolve(rootDir, IMAGE_DIR, name)),
        });
      }
      this.emitFile({ type: 'asset', fileName: 'sitemap.xml', source: sitemap() });
      this.emitFile({ type: 'asset', fileName: 'robots.txt', source: ROBOTS });
    },
    configureServer(server) {
      server.middlewares.use((req, res, next) => {
        const path = (req.url ?? '').split('?')[0].replace(/^\//, '').replace(/index\.html$/, '');
        const page = PAGES.find((p) => p.path === path || p.path === `${path}/`);
        if (page) {
          if (!path.endsWith('/')) {
            res.statusCode = 301;
            res.setHeader('Location', `/${page.path}`);
            res.end();
            return;
          }
          res.setHeader('Content-Type', 'text/html; charset=utf-8');
          res.end(renderPage(rootDir, page, '', false));
          return;
        }
        if (path.startsWith(SITE_IMAGE_DIR) && IMAGES.includes(path.slice(SITE_IMAGE_DIR.length))) {
          res.setHeader('Content-Type', 'image/png');
          res.end(readFileSync(resolve(rootDir, IMAGE_DIR, path.slice(SITE_IMAGE_DIR.length))));
          return;
        }
        if (path === 'sitemap.xml' || path === 'robots.txt') {
          res.setHeader('Content-Type', path.endsWith('.xml') ? 'application/xml' : 'text/plain');
          res.end(path === 'sitemap.xml' ? sitemap() : ROBOTS);
          return;
        }
        next();
      });
    },
  };
}
