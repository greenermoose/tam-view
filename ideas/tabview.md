# tabview

## What it is

- **Category / scope:** tabular-viewer / main (Tier 2 in this report series)
- **Languages:** Python (curses)
- **Principal developer:** Scott Hansen (firecat53); original code A.M. Kuchling
- **Licence:** MIT per Debian/Bioconda packaging; GitHub licence detection NOASSERTION (LICENSE.txt)
- **Platform:** Linux, macOS; Python 3.11+, pipx/AUR
- **Status:** Sporadic/limited development by project's own older statement; Python 3.11+ refresh seen, exact latest release unverified
- **Repo:** https://github.com/TabViewer/tabview

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Minimal spreadsheet-like CSV/tabular viewer, also importable Python module to view list-of-lists in-process.
- consider — yank to clipboard via wl-copy (Wayland)/xclip/pbcopy.

**For tam-view:** tam-view: minimal-viewer floor and Wayland wl-copy precedent; shows how little code a tabular mode needs; Python startup cost vs C/Rust on old hardware.

tam-view has horizontal chop/scroll and table layout for rendered markup (P2), but no frozen rows/columns, column selection, or sort/filter over tabular data.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/TabViewer/tabview
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `tabview`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

PARTIAL: repo from GitHub search result, licence from secondary packaging (Debian ITP, Bioconda), status/release date not verified from primary repo.
