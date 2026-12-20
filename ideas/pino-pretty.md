# pino-pretty

## What it is

- **Category / scope:** log-viewer / adjacent (Tier 3 in this report series)
- **Languages:** JavaScript (Node.js)
- **Principal developer:** Pino team (pinojs)
- **Licence:** MIT
- **Platform:** Any Node.js platform
- **Status:** Active; 13.x in search results
- **Repo:** https://github.com/pinojs/pino-pretty

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — ndjson/Pino formatter: level/timestamp-aware pretty lines as CLI, transport or stream.
- consider — explicitly development-only, not production.

**For tam-view:** Adjacent for tam-view: ecosystem-specific pretty-printer shows structured rendering is format-family-specific; Node dependency and dev-only warning argue reimplementing the rendering, not embedding

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/pinojs/pino-pretty
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `pino-pretty`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/language; principal developer is team/org
