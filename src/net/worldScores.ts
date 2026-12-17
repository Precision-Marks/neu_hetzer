// Client of the WORLD HI-SCORE API (worker/scoresApi.ts). Every failure (offline, no
// server, timeout, bad data) comes back as null, and the game then goes on without it.

import { parseTable, type ScoreEntry } from '../game/hiscoreTable';

/** Relative to the page, so it follows the site's base path. */
const API_PATH = 'api/scores';
const TIMEOUT_MS = 5000;

export interface WorldBoard {
  /** Month of the table on the player's own calendar, YYYY-MM. */
  month: string;
  scores: ScoreEntry[];
}

function parseBoard(x: unknown): WorldBoard | null {
  if (typeof x !== 'object' || x === null) return null;
  const { month, scores } = x as { month?: unknown; scores?: unknown };
  if (typeof month !== 'string' || !/^\d{4}-\d{2}$/.test(month)) return null;
  return { month, scores: parseTable(scores) };
}

/**
 * The server picks the month's table by its own clock plus `tz`, this device's offset from
 * UTC in minutes (east positive), so the table changes at the player's local midnight.
 */
function apiUrl(): string {
  return `${API_PATH}?tz=${-new Date().getTimezoneOffset()}`;
}

async function call(init?: RequestInit): Promise<unknown> {
  const res = await fetch(apiUrl(), { ...init, cache: 'no-store', signal: AbortSignal.timeout(TIMEOUT_MS) });
  if (!res.ok) throw new Error(`HTTP ${res.status}`);
  return res.json();
}

/** This month's table, or null. */
export async function fetchWorld(): Promise<WorldBoard | null> {
  try {
    return parseBoard(await call());
  } catch {
    return null;
  }
}

/** Register an entry: the updated table and the entry's rank (null = not in it), or null. */
export async function postWorld(entry: ScoreEntry): Promise<{ board: WorldBoard; rank: number | null } | null> {
  try {
    const body = await call({
      method: 'POST',
      headers: { 'content-type': 'application/json' },
      body: JSON.stringify(entry),
    });
    const board = parseBoard(body);
    if (!board) return null;
    const rank = (body as { rank?: unknown }).rank;
    return { board, rank: Number.isInteger(rank) ? (rank as number) : null };
  } catch {
    return null;
  }
}
