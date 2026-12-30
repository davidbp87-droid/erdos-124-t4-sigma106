# Novelty search record — Erdős #124, T₄ for σ ≥ 1.06 minimal four-base sets

Searches run 2026-12-30 (before computing, and refreshed before publishing).
A negative search is not proof of priority; gaps are listed at the end.

## What was checked

- **Own prior work:** `gh repo list davidbp87-droid` (551 repos): no
  Erdős #124 repository of David Balsa's exists (the only name containing
  "124" is `erdos-32-m16-1243`, problem #32).
- **EPAD (Erdős Problem a Day), December 2026 submissions on #124:**
  pfzbym (backlands420, VERIFIED 2026-12-24, three bases k ≤ 4);
  va8fx0 (Iban Ameztoy, VERIFIED 2026-12-26, four bases k = 1, all 91);
  nhjea6 (Juan Beltran, PARTIAL 2026-12-27, four bases k = 2, 3 all 91,
  five bases k = 1, 2). No later EPAD submission on #124 was found in web
  search on 2026-12-30 (latest crawl showed the 2026-12-27 review).
- **GitHub:** `gh search repos "erdos 124"` returned cameronfreer/erdos124
  (Lean formalisation), Ghuffy1/erdos-124 (positive-cutoff proof claim),
  MyOrgIA/erdos-124-replay (Lean replay, 2026-12-29),
  mnn31/erdos-124-palomar (Lean power-block), backlands420/
  erdos-124-small-cases (three bases), rolottr/erdos-124-4base-thresholds
  (Martini, 19 sets avoiding base 4, k = 1..4), and a fixed-case replay
  for {3,4,7}, k = 1. The full `data/thresholds.json` and README of
  rolottr/erdos-124-4base-thresholds were read: its 19 sets include
  {3,5,6,7}, {3,5,6,8}, {3,5,6,10} with the T₄ values credited in the
  README, and none of the six sets claimed here. The tree of
  Mandrilsquad1441/erdos-resultados/erdos124 (Beltran) contains k = 1, 2, 3
  tables for four bases and k = 1, 2 for five bases; no k = 4 four-base
  table.
- **GitHub code search for the new values** (2026-12-30, before
  publishing): 1159522641, 1187389234, 831744614, 183800401, 145817563 —
  only unrelated hits (coordinates, IDs, OEIS b-file fragments of other
  sequences). 10058142 (the known Martini value) likewise only unrelated
  hits in code search, so this check is weak evidence, recorded as such.
- **Zenodo/DataCite:** web searches for Erdős #124 thresholds / four bases
  / exponent 4 (2026-12-30) returned the EPAD pages above and a Zenodo
  record 24752937 (2026-12-02, uniform threshold for large comparable
  bases, no finite table). No Zenodo/DataCite record with T₄ values for
  the six sets was found. No direct DataCite/Zenodo API query was made.
- **OEIS:** the teorth catalogue lists no OEIS entry for #124, so there is
  no b-file or Links section to check; recorded as a gap rather than a
  completed check.
- **teorth / erdosproblems.com:** #124 has no prize; the general conjecture
  is claimed proved in Lean (Elias, conjectures.io certified 2026-12-16;
  also Howe–Huffman–Kohlmeyer–Kruer manuscript 2026-12-12), with no
  explicit thresholds. erdosproblems.com itself was not read (the site
  excludes AI agents since 2026-11-19, per EPAD).

## Gaps

- No direct DataCite or Zenodo API query; web search only.
- erdosproblems.com thread not read (AI-agent exclusion).
- GitHub code search does not index all repositories and matched only
  unrelated content even for a known value.
- Private or unindexed work (e.g. other December 2026 batches not yet
  submitted) cannot be excluded.

Conclusion recorded honestly: no prior public T₄ value for the six sets
was found in the places searched; that is not a proof of priority.
