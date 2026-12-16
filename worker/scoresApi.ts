// WORLD HI-SCORE API (docs/hiscore.md), used by the Worker (worker/index.ts) and by the
// dev server (tools/devScoresApi.ts, with an in-memory store).
//
//   GET  /api/scores  -> {"month":"2026-12","scores":[{"n":"ABC","s":12345}, ...]}
//   POST /api/scores  {"n":"ABC","s":12345} -> {"month", "scores", "rank"}
//
// One KV key per UTC month (scores:2026-12), so the table starts empty every month by
// itself. Read-modify-write is not atomic: two posts at the same moment may lose one.
//
// Per client IP (the cf-connecting-ip header; requests without it, as on the dev server,
// skip both):
// - POSTs are rate limited (Workers Rate Limiting binding, wrangler.jsonc). A post over
//   the limit gets the same reply as one that does not make the table.
// - One IP holds at most MAX_ENTRIES_PER_IP entries of the month's table. Each stored
//   entry carries a tag (a hash of the month and the IP); a new score from an IP that is
//   already at the cap replaces its own lowest entry. The tag is never sent to clients.

import { insertEntry, isValidEntry, MAX_SCORE, TABLE_SIZE, type ScoreEntry } from '../src/game/hiscoreTable';

/** Entries one client IP may hold in the month's table. */
export const MAX_ENTRIES_PER_IP = 3;
/** Every score in the game is a multiple of this (kills 500..2000, bonus 500 x n). */
const SCORE_UNIT = 500;

/** The part of a Workers KV namespace this API uses. */
export interface KvLike {
  get(key: string): Promise<string | null>;
  put(key: string, value: string): Promise<void>;
}

/** The part of a Workers Rate Limiting binding this API uses. */
export interface RateLimiterLike {
  limit(options: { key: string }): Promise<{ success: boolean }>;
}

/**
 * An entry as kept in KV. `h` is the tag of the IP that posted it (absent: no cap). `t` is
 * when it was posted, in seconds since the epoch (absent in entries older than this
 * field); nothing reads it yet, it is kept for later uses such as tables by other periods.
 * Neither is sent to clients.
 */
interface StoredEntry extends ScoreEntry {
  h?: string;
  t?: number;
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

/** Tag of a client IP within a month: 16 hex digits of SHA-256, so KV holds no raw IP. */
async function ipTag(ip: string, month: string): Promise<string> {
  const digest = await crypto.subtle.digest('SHA-256', new TextEncoder().encode(`${month}|${ip}`));
  return [...new Uint8Array(digest).slice(0, 8)].map((b) => b.toString(16).padStart(2, '0')).join('');
}

async function load(kv: KvLike, key: string): Promise<StoredEntry[]> {
  const raw = await kv.get(key);
  if (raw === null) return [];
  let x: unknown;
  try {
    x = JSON.parse(raw);
  } catch {
    return [];
  }
  if (!Array.isArray(x)) return [];
  return x
    .filter(isValidEntry)
    .map((e): StoredEntry => {
      const { h, t } = e as { h?: unknown; t?: unknown };
      const entry: StoredEntry = { n: e.n, s: e.s };
      if (typeof h === 'string') entry.h = h;
      if (typeof t === 'number' && Number.isInteger(t)) entry.t = t;
      return entry;
    })
    .sort((a, b) => b.s - a.s) // stable: equal scores keep their order
    .slice(0, TABLE_SIZE);
}

/** The table as clients see it: initials and scores only. */
function publicTable(list: readonly StoredEntry[]): ScoreEntry[] {
  return list.map(({ n, s }) => ({ n, s }));
}

/** Whether the game can produce score `s` (MAX_SCORE is where a higher score is clamped). */
function isPossibleScore(s: number): boolean {
  return s % SCORE_UNIT === 0 || s === MAX_SCORE;
}

/** Whether a POST may come from this site: no Origin (non-browser clients) or our own. */
function isSameOrigin(request: Request): boolean {
  const origin = request.headers.get('origin');
  return origin === null || origin === new URL(request.url).origin;
}

/**
 * Insert an entry, keeping at most MAX_ENTRIES_PER_IP entries per tag: at the cap, the
 * new score must beat the tag's lowest entry, which it then replaces.
 */
function insertCapped(list: StoredEntry[], entry: StoredEntry): { list: StoredEntry[]; rank: number | null } {
  if (entry.h === undefined) return insertEntry(list, entry);
  const own = list.filter((e) => e.h === entry.h);
  if (own.length >= MAX_ENTRIES_PER_IP) {
    const lowest = own[own.length - 1]; // the list is best first
    if (entry.s <= lowest.s) return { list, rank: null };
    list = list.filter((e) => e !== lowest);
  }
  return insertEntry(list, entry);
}

/**
 * `limiter`: the rate limiter for POSTs, or undefined to skip it. The client IP comes from
 * the cf-connecting-ip header, which Cloudflare sets on every request.
 */
export async function handleScores(request: Request, kv: KvLike, now: Date, limiter?: RateLimiterLike): Promise<Response> {
  const month = monthOf(now);
  const key = `scores:${month}`;
  if (request.method === 'GET') {
    return json({ month, scores: publicTable(await load(kv, key)) });
  }
  if (request.method === 'POST') {
    // A JSON body forces a CORS preflight, which other sites fail: their pages cannot post
    // through their visitors' browsers.
    const type = (request.headers.get('content-type') ?? '').split(';')[0].trim().toLowerCase();
    if (type !== 'application/json') return json({ error: 'content-type must be application/json' }, 415);
    if (!isSameOrigin(request)) return json({ error: 'forbidden' }, 403);
    const ip = request.headers.get('cf-connecting-ip');
    if (ip !== null && limiter && !(await limiter.limit({ key: ip })).success) {
      return json({ month, scores: publicTable(await load(kv, key)), rank: null });
    }
    let body: unknown;
    try {
      body = await request.json();
    } catch {
      return json({ error: 'bad json' }, 400);
    }
    if (!isValidEntry(body)) return json({ error: 'bad entry' }, 400);
    if (!isPossibleScore(body.s)) return json({ month, scores: publicTable(await load(kv, key)), rank: null });
    const entry: StoredEntry = { n: body.n, s: body.s, t: Math.floor(now.getTime() / 1000) };
    if (ip !== null) entry.h = await ipTag(ip, month);
    const { list, rank } = insertCapped(await load(kv, key), entry);
    if (rank !== null) await kv.put(key, JSON.stringify(list));
    return json({ month, scores: publicTable(list), rank });
  }
  return json({ error: 'method not allowed' }, 405);
}
