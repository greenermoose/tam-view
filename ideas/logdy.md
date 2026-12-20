# Logdy

## What it is

- **Category / scope:** log-viewer / boundary (Tier 3 in this report series)
- **Languages:** Go (+ TypeScript UI)
- **Principal developer:** Logdy (logdyhq)
- **Licence:** Apache-2.0
- **Platform:** Linux/macOS/Windows, ARM/Raspberry Pi
- **Status:** Active; 0.20.2 (2026-12-11) in search results
- **Repo:** https://github.com/logdyhq/logdy-core

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Single binary, tail -f in browser: streams file/stdin/socket/REST into localhost web UI, JSON facets/columns, boolean query language (Breser), embeddable as Go library.

**For tam-view:** Boundary for tam-view: browser UI contradicts terminal-first/old-hardware budget (~45MB binary with embedded UI in one report) but facet/query UX and library-embed idea are borrowable

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/logdyhq/logdy-core
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Logdy`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/language; binary size from project blog, partial
