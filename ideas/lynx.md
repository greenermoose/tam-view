# Lynx

## What it is

- **Category / scope:** boundary-text-browser / boundary (Tier 3 in this report series)
- **Languages:** C (partial)
- **Principal developer:** Thomas E. Dickey (maintainer); Lou Montulli, Michael Grobe, Charles Rezac (original authors)
- **Licence:** GPL-2.0 (with COPYHEADER terms and library-linking permissions)
- **Platform:** Terminal; Linux/Unix, Windows
- **Status:** Active (2.9.x line 2026)
- **Repo:** https://github.com/ThomasDickey/lynx-snapshots

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Oldest maintained web browser (1992): character-cell rendering, numbered links, forms, dump mode for HTML-to-text conversion in pipelines and preview scripts.

**For tam-view:** Dump-mode HTML rendering is the classic preprocessor tam-view could call; numbered-link navigation is an accessibility idea. Browser scope itself is boundary.

## Things to avoid

- Licence: GPL-2.0 (with COPYHEADER terms and library-linking permissions) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/ThomasDickey/lynx-snapshots
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Lynx`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Licence/maintainer verified; language and snapshot-repo status partial.
