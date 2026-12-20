# csview

## What it is

- **Category / scope:** tabular-viewer / main (Tier 2 in this report series)
- **Languages:** Rust
- **Principal developer:** Wenxuan Zhang (wfxr)
- **Licence:** MIT OR Apache-2.0
- **Platform:** Linux, macOS, Windows, NetBSD; AUR/Homebrew/Scoop/Cargo
- **Status:** Active; v1.3.4 current in Homebrew Dec 2026
- **Repo:** https://github.com/wfxr/csview

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Fast (project claim, unbenchmarked) CSV/TSV/custom-delimiter table printer with correct CJK/emoji display-width alignment, multiple styles incl. Markdown tables, musl static binary option.

**For tam-view:** tam-view: display-width correctness (CJK/emoji) is the unglamorous must-have for tabular rendering in tam-last; style options incl. Markdown export; small Rust binary for old hardware.

tam-view has horizontal chop/scroll and table layout for rendered markup (P2), but no frozen rows/columns, column selection, or sort/filter over tabular data.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/wfxr/csview
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `csview`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/Homebrew; some package metadata lists only one of the dual licences.
