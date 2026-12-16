import { defineConfig, type Plugin } from 'vite';

// Cloudflare Web Analytics site token (Dashboard → Web Analytics → the site → Manage site).
// It is public by design: it only identifies the site the beacon reports to.
const CF_BEACON_TOKEN = '0cba77985a6843d9bebcb4101895431d';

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
