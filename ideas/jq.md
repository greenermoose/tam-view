# jq

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** C (portable, zero runtime dependencies; oniguruma regex)
- **Principal developer:** Stephen Dolan; jqlang organisation maintainers since 2023
- **Licence:** MIT (code); CC BY 3.0 (docs); bundled decNumber ICU-1.8.1 and dtoa notices in COPYING
- **Platform:** Nearly any platform; Linux/macOS/Windows binaries
- **Status:** Active after revival; 1.8.2 (2026-06-20) per project news
- **Repo:** https://github.com/jqlang/jq

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Canonical JSON filter language: slice/filter/map/transform, pretty-printing and colour as viewing side-effect, libjq C API for embedding.

**For tam-view:** tam-view: query-language baseline users will expect, and libjq shows embeddable-engine shape; but adopting jq syntax competes with Lua 5.5/5.4 seam — decide explicitly. Tiny C footprint ideal for old hardware.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/jqlang/jq
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `jq`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo README/COPYING summaries and jqlang.org; GitHub licence detection shows NOASSERTION due to composite COPYING — licence trap if automated.
