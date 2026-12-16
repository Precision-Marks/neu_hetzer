// Cloudflare Worker entry. Static assets (dist/) are served by the platform; only /api/*
// reaches this script (wrangler.jsonc: assets.run_worker_first).

import { handleScores, type KvLike, type RateLimiterLike } from './scoresApi';

interface Env {
  /** KV namespace of the WORLD HI-SCORE tables (wrangler.jsonc: kv_namespaces). */
  SCORES?: KvLike;
  /** Rate limiter of score POSTs per client IP (wrangler.jsonc: ratelimits). */
  SCORE_POST_LIMITER?: RateLimiterLike;
}

export default {
  async fetch(request: Request, env: Env): Promise<Response> {
    const url = new URL(request.url);
    if (url.pathname === '/api/scores') {
      if (!env.SCORES) return new Response('KV binding SCORES is missing', { status: 503 });
      return handleScores(request, env.SCORES, new Date(), env.SCORE_POST_LIMITER);
    }
    return new Response('Not found', { status: 404 });
  },
};
