# VisiData

## What it is

- **Category / scope:** tabular-viewer / main (Tier 2 in this report series)
- **Languages:** Python (curses)
- **Principal developer:** Saul Pwanson
- **Licence:** GPL-3.0 (stable branch incl. vd, loaders, plugins; innermost vdtui.py historically MIT per older docs)
- **Platform:** Linux, macOS, Windows via WSL; Python 3.8+, extra modules per format
- **Status:** Very active; v3.5.1 (2026-12-14)
- **Repo:** https://github.com/saulpw/visidata

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Terminal spreadsheet for exploring/arranging tabular data: many loaders (CSV/TSV/JSON/SQLite/XLSX/HDF5...), sort/filter/aggregate/pivot, Python expressions for derived columns, replayable command log, plugin system.

**For tam-view:** tam-view: richest tabular reference — visible columns, aggregation, command-log-as-script; GPL-3.0 is the big licence trap for embedding/copying into Tamlinux; Python expressions conflict with Lua 5.5/5.4 rule; Python+deps heavier on old hardware.

tam-view has horizontal chop/scroll and table layout for rendered markup (P2), but no frozen rows/columns, column selection, or sort/filter over tabular data.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Licence: GPL-3.0 (stable branch incl. vd, loaders, plugins; innermost vdtui.py historically MIT per older docs) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Status is Very active; v3.5.1 (2026-12-14) — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/saulpw/visidata
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `VisiData`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo README (GPLv3 statement, credits); vdtui MIT carve-out from older PyPI docs — check current tree before relying.
