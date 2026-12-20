# GoAccess

## What it is

- **Category / scope:** log-viewer / adjacent (Tier 3 in this report series)
- **Languages:** C (ncurses; own WebSocket server gwsocket)
- **Principal developer:** allinurl
- **Licence:** MIT (COPYING; some listings say GPL-2.0)
- **Platform:** Linux/BSD/macOS (*nix terminal or browser)
- **Status:** Active; v1.13.1/v1.11 in conflicting search results (2026)
- **Repo:** https://github.com/allinurl/goaccess

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Real-time terminal dashboard for web access logs (Apache/Nginx/Caddy/CloudFront/S3/ELB/IIS/custom formats), HTML/JSON/CSV reports, only ncurses dependency.

**For tam-view:** Adjacent for tam-view: C+ncurses dashboard with tiny dependency footprint is an old-hardware exemplar; domain is web-traffic stats, not general log reading

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Licence: MIT (COPYING; some listings say GPL-2.0) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/allinurl/goaccess
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `GoAccess`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: version conflict in search results; licence MIT per COPYING reports vs GPL-2.0 in awesome-selfhosted listing — verify before reuse
