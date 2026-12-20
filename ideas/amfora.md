# amfora

## What it is

- **Category / scope:** document-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** makew0rld
- **Licence:** GPL-3.0
- **Platform:** Linux, macOS, Windows (terminal)
- **Status:** Maintenance mode (bug fixes, slow feature merges); 1.11.0 packaged
- **Repo:** https://github.com/makew0rld/amfora

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Fancy Gemini-protocol terminal browser: styled gemtext rendering, link navigation, tabs/bookmarks/history-style browsing, client certificates, feed support, cross-platform including Windows.
- consider — deliberately Gemini-only (no Gopher).

**For tam-view:** Adjacent small-web viewer; gemtext (line-oriented, link-per-line, no inline markup) is a useful minimal document model for tam-view's own help format and shows link navigation without HTML weight. Maintenance mode and Go footprint argue ideas-only; Gemini support itself is a Tamlinux scope question, not a tam-view requirement.

## Things to avoid

- Licence: GPL-3.0 — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/makew0rld/amfora
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `amfora`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo (renamed from makeworld-the-better-one), Go, GPL-3.0 and maintenance mode verified from README in search results; developer's real name not verified, handle used.
