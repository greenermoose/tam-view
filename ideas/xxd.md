# xxd

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** Juergen Weigert; Vim contributors
- **Licence:** X11-MIT OR GPL-2.0
- **Platform:** Unix/Linux/Windows; shipped with Vim
- **Status:** Active as part of Vim; standalone xxd dated 2024 in source
- **Repo:** https://github.com/vim/vim

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Canonical hex+ASCII, -r reverse to binary, -i C include array, -ps plain hex, grouping/columns, seek/length.

**For tam-view:** Round-trip hex<->binary and C-array export are must-consider tam-view features; tiny C, old-hardware friendly.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: X11-MIT OR GPL-2.0 — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/vim/vim
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `xxd`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified xxd.c header/licence; repo is Vim tree src/xxd.
