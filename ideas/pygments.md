# Pygments (pygmentize)

## What it is

- **Category / scope:** adjacent-preprocessor / adjacent (Tier 3 in this report series)
- **Languages:** Python
- **Principal developer:** Georg Brandl, Matthäus Chajdas and contributors
- **Licence:** BSD-2-Clause
- **Platform:** Terminal/pipe, library; cross-platform
- **Status:** Active (2.21, 2026)
- **Repo:** https://github.com/pygments/pygments

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Generic syntax highlighter library + pygmentize CLI: 500+ lexers, terminal/HTML formatters, style system.
- consider — the default colouriser in countless preview scripts (ranger scope.sh fallback).

**For tam-view:** Lexer corpus breadth is the reference; Python interpreter startup and memory on old hardware argue for tam-view having native/Lua highlighting with pygmentize only as optional external preprocessor.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/pygments/pygments
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Pygments (pygmentize)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/maintainers.
