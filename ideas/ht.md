# ht (HTE)

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C, C++
- **Principal developer:** Sebastian Biallas and Stefan Weyergraf
- **Licence:** GPL-2.0-only
- **Platform:** Linux/BSD/Windows terminal
- **Status:** Dormant/old; 2.1.1 snapshot 2016 in packaging
- **Repo:** https://github.com/sebastianbiallas/ht

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — File editor/viewer/analyzer for executables: hex editing plus structured header/image views and disassembly, debugger-meets-IDE aim.

**For tam-view:** Structured executable view layered on hex anticipates ImHex patterns in terminal; scope creep warning for tam-view.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: GPL-2.0-only — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Status is Dormant/old; 2.1.1 snapshot 2016 in packaging — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/sebastianbiallas/ht
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `ht (HTE)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: repo inferred from FreeBSD codeload URL; current activity unverified.
