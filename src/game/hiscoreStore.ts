// YOUR HI-SCORE table and the last initials, kept in localStorage (docs/hiscore.md).

import { INITIALS_RE, parseTable, type ScoreEntry } from './hiscoreTable';

const SCORES_KEY = 'neu_hetzer_scores';
/** Earlier versions kept a single high score here; it moves into the table once. */
const LEGACY_HISCORE_KEY = 'neu_hetzer_hiscore';
const INITIALS_KEY = 'neu_hetzer_initials';
/** Initials of the migrated legacy high score. */
const LEGACY_INITIALS = '...';
const DEFAULT_INITIALS = 'AAA';

export function loadLocalScores(): ScoreEntry[] {
  const raw = localStorage.getItem(SCORES_KEY);
  if (raw === null) {
    const legacy = Math.floor(Number(localStorage.getItem(LEGACY_HISCORE_KEY) ?? 0));
    return parseTable([{ n: LEGACY_INITIALS, s: legacy }]);
  }
  try {
    return parseTable(JSON.parse(raw));
  } catch {
    return [];
  }
}

export function saveLocalScores(list: readonly ScoreEntry[]): void {
  localStorage.setItem(SCORES_KEY, JSON.stringify(list));
}

/** Initials entered last time (the default of the next entry). */
export function loadInitials(): string {
  const s = localStorage.getItem(INITIALS_KEY);
  return s !== null && INITIALS_RE.test(s) ? s : DEFAULT_INITIALS;
}

export function saveInitials(initials: string): void {
  localStorage.setItem(INITIALS_KEY, initials);
}
