# hexer

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** Sascha Demetrio (original); Peter Pentchev (maintainer)
- **Licence:** BSD-2-Clause AND BSD-3-Clause (custom Demetrio terms in some packaging)
- **Platform:** Unix-like terminal
- **Status:** Maintained 1.0.x series; 1.0.6 in Guix
- **Repo:** https://gitlab.com/hexer/hexer

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Multi-buffer vi/ex-like binary editor, buffers shown as hex dump, builtin calculator (myc).

**For tam-view:** For tam-view: Multi-buffer viewing of several binaries at once fits three-monitor/window-set use; ex-style commands scriptable.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://gitlab.com/hexer/hexer
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `hexer`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: licence classification differs across packagers (custom vs BSD); flagged.
