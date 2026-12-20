# w3m

## What it is

- **Category / scope:** boundary-text-browser / boundary (Tier 3 in this report series)
- **Languages:** C (partial)
- **Principal developer:** Akinori Ito (original); Tatsuya Kinoshita, Rene Kita and others (forks)
- **Licence:** MIT
- **Platform:** Terminal; Linux/Unix
- **Status:** Maintained via forks (0.5.6 reported Jan 2026); upstream identity fragmented
- **Repo:** https://github.com/tats/w3m

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Text web browser that is also a pager: renders tables/frames, inline images in terminal, can dump HTML to text.
- consider — used as preview renderer by ranger scope.sh and inside Emacs. Fork lineage is messy: original inactive, Kinoshita fork to early 2024, newer rkta fork on SourceHut reported 2026.

**For tam-view:** HTML-to-text rendering and pager duality are relevant to tam-view document handling; fork fragmentation is a caution against depending on it as a Tamlinux renderer without pinning a fork.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/tats/w3m
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `w3m`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: repo given is the long-packaged tats fork; current canonical fork/language not fully verified.
