import { defineConfig, type Plugin } from 'vite';

// Cloudflare Web Analytics site token (Dashboard → Web Analytics → the site → Manage site).
// It is public by design: it only identifies the site the beacon reports to.
const CF_BEACON_TOKEN = '62857474b18149fe9d15d3c26d73c8ac';

// Adds the Cloudflare Web Analytics beacon to the built page only, so the dev server,
// headless screenshots and local previews of `npm run dev` are not counted.
function cloudflareAnalytics(token: string): Plugin {
  return {
    name: 'cloudflare-web-analytics',
    apply: 'build',
    transformIndexHtml() {
      if (!token) return [];
      return [
        {
          tag: 'script',
          attrs: {
            defer: true,
            src: 'https://static.cloudflareinsights.com/beacon.min.js',
            'data-cf-beacon': JSON.stringify({ token }),
          },
          injectTo: 'body',
        },
      ];
    },
  };
}

export default defineConfig({
  base: './',
  plugins: [cloudflareAnalytics(CF_BEACON_TOKEN)],
});
