# colordiff

## What it is

- **Category / scope:** diff-viewer / main (Tier 2 in this report series)
- **Languages:** Perl
- **Principal developer:** Dave Ewart
- **Licence:** GPL-2.0-or-later
- **Platform:** Any Perl platform
- **Status:** Active; 1.0.22 Jan 2026
- **Repo:** https://github.com/daveewart/colordiff

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Wrapper colourising diff output, light/dark background configs, pass-through diff options.

**For tam-view:** For tam-view: Baseline: colour alone, no structure — shows minimum viable diff view and its limits; config files per background.

tam-view has no diff mode. Diff rendering and file navigation over many files are the gap; producing patches is out of scope.

## Things to avoid

- Licence: GPL-2.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/daveewart/colordiff
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `colordiff`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified author/licence/site; repo via LinuxLinks/site statement.
