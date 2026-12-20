# gron

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Go (original PHP preserved in repo)
- **Principal developer:** Tom Hudson (tomnomnom)
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows, FreeBSD; no runtime dependencies
- **Status:** Stable/finished feel; v0.7.1 (2022-04-13), last code May 2025 per secondary check
- **Repo:** https://github.com/tomnomnom/gron

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Flattens JSON into discrete path=value assignments (valid JS) so grep/sed/diff work and absolute path is always visible.
- consider — --ungron rebuilds JSON from filtered lines.
- consider — --json stream mode.

**For tam-view:** tam-view: flattened path view is a cheap, powerful alternate rendering and search model, and ungron shows round-trip discipline; trivial footprint for old hardware.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/tomnomnom/gron
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `gron`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/Homebrew; last-commit date from secondary Repo Radar check.
