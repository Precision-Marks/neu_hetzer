// Vite plugin: answers /api/scores on the dev server with the Worker's own handler
// (worker/scoresApi.ts) and an in-memory store, so the WORLD HI-SCORE works under
// `npm run dev`. The store is lost when the dev server restarts.

import type { Plugin } from 'vite';
import { handleScores, type KvLike } from '../worker/scoresApi.ts';

export function devScoresApi(): Plugin {
  const store = new Map<string, string>();
  const kv: KvLike = {
    get: async (key) => store.get(key) ?? null,
    put: async (key, value) => {
      store.set(key, value);
    },
  };
  return {
    name: 'dev-scores-api',
    apply: 'serve',
    configureServer(server) {
      server.middlewares.use(async (req, res, next) => {
        const url = new URL(req.url ?? '/', 'http://localhost');
        if (url.pathname !== '/api/scores') return next();
        const chunks: Buffer[] = [];
        for await (const chunk of req) chunks.push(chunk as Buffer);
        const hasBody = req.method !== 'GET' && req.method !== 'HEAD';
        const request = new Request(url, {
          method: req.method,
          headers: { 'content-type': req.headers['content-type'] ?? 'application/json' },
          body: hasBody ? Buffer.concat(chunks) : undefined,
        });
        const response = await handleScores(request, kv, new Date());
        res.statusCode = response.status;
        response.headers.forEach((value, name) => res.setHeader(name, value));
        res.end(await response.text());
      });
    },
  };
}
