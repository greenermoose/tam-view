# riff

## What it is

- **Category / scope:** diff-viewer / main (Tier 2 in this report series)
- **Languages:** Rust
- **Principal developer:** Johan Walles
- **Licence:** MIT
- **Platform:** Linux/macOS terminal; AUR riffdiff-bin
- **Status:** Active; 3.6.2 crate
- **Repo:** https://github.com/walles/riff

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Refining diff: highlights changed parts of lines, unchanged parts in yellow, hyperlinked file/hunk headers, conflict highlighting, word refinement.

**For tam-view:** For tam-view: Word-level refinement + OSC8 hyperlinks to source lines fits tam-pane/tam-last; crate name riffdiff vs binary riff naming trap.

tam-view has no diff mode. Diff rendering and file navigation over many files are the gap; producing patches is out of scope.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/walles/riff
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `riff`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/author/language.
