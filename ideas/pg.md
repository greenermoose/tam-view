# pg

## What it is

- **Category / scope:** historical-pager / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** AT&T System V authors (unknown); util-linux maintainers for Linux port
- **Licence:** util-linux mixed (check file header)
- **Platform:** System V Unix, Linux (legacy util-linux)
- **Status:** historical/deprecated, source retained
- **Repo:** https://github.com/util-linux/util-linux

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — System V pager with vi-like but distinct commands and backward traversal addressing more's forward-only limit. Removed from POSIX in 2018 and not built by default in util-linux since 2.29.

**For tam-view:** tam-view richer viewer need not clone pg keys, but should note deprecation path: keep compatibility shim only if scripts demand it.

## Things to avoid

- Status is historical/deprecated, source retained — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/util-linux/util-linux
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `pg`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: history/deprecation verified; original author and exact licence unverified.
