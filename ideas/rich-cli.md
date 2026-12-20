# rich-cli (rich)

## What it is

- **Category / scope:** cat-pager-hybrid / main (Tier 2 in this report series)
- **Languages:** Python
- **Principal developer:** Will McGugan / Textualize
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows (Python >=3.9)
- **Status:** active (1.8.1)
- **Repo:** https://github.com/Textualize/rich-cli

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — One command renders syntax, Markdown, JSON, CSV tables, notebooks, rules/panels, URL input, HTML/SVG export, plus built-in --pager with scrollbar and vi keys.

**For tam-view:** Format-aware rendering breadth is the richer-viewer ambition for tam-view, but Python/Textual startup/RAM likely too heavy as default on old machines; optional backend.

tam-view is a pager first (P1); redirected stdout stays byte-for-byte unless -R/--render is passed. The pipe/TTY contract of the hybrids is the interesting part, not their highlighting alone.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/Textualize/rich-cli
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `rich-cli (rich)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/pyproject/Homebrew MIT, author.
