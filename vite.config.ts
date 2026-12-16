import { defineConfig } from 'vite';

// Cloudflare Web Analytics is injected by Cloudflare when the site is served,
// so the build adds no beacon of its own.
export default defineConfig({
  base: './',
});
