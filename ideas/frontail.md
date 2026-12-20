# frontail

## What it is

- **Category / scope:** log-viewer / boundary (Tier 3 in this report series)
- **Languages:** JavaScript (Node.js)
- **Principal developer:** Maciej Winnicki (mthenw)
- **Licence:** MIT
- **Platform:** Any Node.js platform; browser client
- **Status:** Stale-ish; no major npm release since 2022 per Logdy comparison, forks exist
- **Repo:** https://github.com/mthenw/frontail

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — tail -F with web UI: stream files/stdin to browser, highlight presets, HTTPS/Basic Auth flags, daemon mode.

**For tam-view:** Boundary for tam-view: simplest follow-to-browser model; Node dependency and flat-text-only view argue against, auth/HTTPS flags show remote-view risks

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/mthenw/frontail
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `frontail`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/developer/licence/language; status from secondary comparison, partial
