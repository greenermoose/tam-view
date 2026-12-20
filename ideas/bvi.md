# bvi

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** Gerhard Buergmann
- **Licence:** GPL-3.0-or-later per current packaging (older GPL-2 statements)
- **Platform:** Linux/BSD terminal (ncurses)
- **Status:** Active-ish; 1.5.0 in 2025 packaging
- **Repo:** https://github.com/buergmann/bvi

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — vi-command binary editor, bmore companion pager, large-file support in later releases.

**For tam-view:** vi muscle memory + companion pager split (view vs edit) mirrors tam-view/tam-last separation. Lua fork bvim archived — Lua version unverified, do not assume 5.5/5.4.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: GPL-3.0-or-later per current packaging (older GPL-2 statements) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/buergmann/bvi
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `bvi`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: licence version varies by source (GPL-2 vs GPL-3.0-or-later); flagged.
