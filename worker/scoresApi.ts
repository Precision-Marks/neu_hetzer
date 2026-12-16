// WORLD HI-SCORE API (docs/hiscore.md), used by the Worker (worker/index.ts) and by the
// dev server (tools/devScoresApi.ts, with an in-memory store).
//
//   GET  /api/scores  -> {"month":"2026-12","scores":[{"n":"ABC","s":12345}, ...]}
//   POST /api/scores  {"n":"ABC","s":12345} -> {"month", "scores", "rank"}
//
// One KV key per UTC month (scores:2026-12), so the table starts empty every month by
// itself. Read-modify-write is not atomic: two posts at the same moment may lose one.
// Security is out of scope on purpose (no anti-cheat, no rate limit).

import { insertEntry, isValidEntry, parseTable, type ScoreEntry } from '../src/game/hiscoreTable';

/** The part of a Workers KV namespace this API uses. */
export interface KvLike {
  get(key: string): Promise<string | null>;
  put(key: string, value: string): Promise<void>;
}

/** Month of `now` in UTC, as YYYY-MM. */
export function monthOf(now: Date): string {
  return `${now.getUTCFullYear()}-${String(now.getUTCMonth() + 1).padStart(2, '0')}`;
}

function json(body: unknown, status = 200): Response {
  return new Response(JSON.stringify(body), {
    status,
    headers: { 'content-type': 'application/json', 'cache-control': 'no-store' },
  });
}

async function load(kv: KvLike, key: string): Promise<ScoreEntry[]> {
  const raw = await kv.get(key);
  if (raw === null) return [];
  try {
    return parseTable(JSON.parse(raw));
  } catch {
    return [];
  }
}

export async function handleScores(request: Request, kv: KvLike, now: Date): Promise<Response> {
  const month = monthOf(now);
  const key = `scores:${month}`;
  if (request.method === 'GET') {
    return json({ month, scores: await load(kv, key) });
  }
  if (request.method === 'POST') {
    let body: unknown;
    try {
      body = await request.json();
    } catch {
      return json({ error: 'bad json' }, 400);
    }
    if (!isValidEntry(body)) return json({ error: 'bad entry' }, 400);
    const { list, rank } = insertEntry(await load(kv, key), { n: body.n, s: body.s });
    if (rank !== null) await kv.put(key, JSON.stringify(list));
    return json({ month, scores: list, rank });
  }
  return json({ error: 'method not allowed' }, 405);
}
