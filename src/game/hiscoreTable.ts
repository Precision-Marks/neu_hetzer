// High score tables (an addition to the original, which kept one high score in memory).
// Pure logic shared by the game and the Cloudflare Worker (worker/scoresApi.ts): no DOM,
// no storage. See docs/hiscore.md.

/** Entries per table (YOUR and WORLD). */
export const TABLE_SIZE = 30;
/** Highest score kept, the six digits the HUD shows. */
export const MAX_SCORE = 999999;
/** Initials: three of A-Z and the period. */
export const INITIALS_RE = /^[A-Z.]{3}$/;

export interface ScoreEntry {
  /** Initials. */
  n: string;
  /** Score, 1..MAX_SCORE. */
  s: number;
}

export function isValidEntry(x: unknown): x is ScoreEntry {
  if (typeof x !== 'object' || x === null) return false;
  const { n, s } = x as { n?: unknown; s?: unknown };
  return typeof n === 'string' && INITIALS_RE.test(n) && Number.isInteger(s) && (s as number) >= 1 && (s as number) <= MAX_SCORE;
}

/** A table from untrusted data: valid entries only, best first, at most TABLE_SIZE. */
export function parseTable(x: unknown): ScoreEntry[] {
  if (!Array.isArray(x)) return [];
  return x
    .filter(isValidEntry)
    .map(({ n, s }) => ({ n, s }))
    .sort((a, b) => b.s - a.s) // stable: equal scores keep their order
    .slice(0, TABLE_SIZE);
}

/**
 * Index (0-based) a new score would take, or null when it does not make the table. Equal
 * scores rank below the older ones, so a score must beat the last entry of a full table.
 */
export function rankFor(list: readonly ScoreEntry[], score: number): number | null {
  if (score < 1) return null;
  let i = list.findIndex((e) => e.s < score);
  if (i < 0) i = list.length;
  return i < TABLE_SIZE ? i : null;
}

/** Insert an entry; returns the new table and its rank (null: it did not make it). */
export function insertEntry(list: readonly ScoreEntry[], entry: ScoreEntry): { list: ScoreEntry[]; rank: number | null } {
  const rank = rankFor(list, entry.s);
  if (rank === null) return { list: [...list], rank };
  const next = [...list.slice(0, rank), entry, ...list.slice(rank)].slice(0, TABLE_SIZE);
  return { list: next, rank };
}
