# hexdump (util-linux)

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** BSD Regents origin; util-linux contributors
- **Licence:** BSD-3-Clause (hexdump.c SPDX)
- **Platform:** Linux (util-linux); BSD variants differ
- **Status:** Active in util-linux
- **Repo:** https://github.com/util-linux/util-linux

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — User format strings (-e/-f) with iteration/precision, canonical -C hex+ASCII (hd), colour mode in util-linux, offset/length suffixes.

**For tam-view:** For tam-view: Format-string language is a small declarative viewer DSL — Lua 5.5/5.4-compatible script could subsume it, but a safe format subset is cheaper. Warn BSD vs util-linux flag divergence.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/util-linux/util-linux
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `hexdump (util-linux)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified hexdump.c SPDX/man via search; principal maintainer not singled out — partial.
