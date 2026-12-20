# icdiff

## What it is

- **Category / scope:** diff-viewer / main (Tier 2 in this report series)
- **Languages:** Python
- **Principal developer:** Jeff Kaufman and contributors
- **Licence:** Python-2.0 (PSF)
- **Platform:** Any Python 3 platform
- **Status:** Stable; 2.0.10
- **Repo:** https://github.com/jeffkaufman/icdiff

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Side-by-side two-column coloured diff, derived from difflib HtmlDiff, whitespace visibility options, git difftool integration.

**For tam-view:** For tam-view: Two-column layout in plain terminal without TUI framework; Python startup/perf on huge diffs vs C/Rust.

tam-view has no diff mode. Diff rendering and file navigation over many files are the gap; producing patches is out of scope.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/jeffkaufman/icdiff
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `icdiff`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/author.
