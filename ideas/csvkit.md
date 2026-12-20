# csvkit (csvlook)

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Python (agate library)
- **Principal developer:** Christopher Groskopf and James McKinney (wireservice)
- **Licence:** MIT
- **Platform:** Any Python 3.10+ platform; pip/distro packages
- **Status:** Stable, no new tools by policy; v2.2.0 current Dec 2026
- **Repo:** https://github.com/wireservice/csvkit

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Unix-philosophy CSV suite.
- consider — csvlook renders Markdown-compatible fixed-width table, csvstat type inference/statistics, csvsql SQL over CSV, buffering vs streaming tools documented explicitly.

**For tam-view:** tam-view: csvlook is the baseline pretty-table rung and csvstat shows type-inference summary; explicit buffer-vs-stream documentation is a design honesty lesson; Python+agate/SQLAlchemy deps heavy for old hardware.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/wireservice/csvkit
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `csvkit (csvlook)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via pyproject.toml (authors, MIT, repo) and distro packaging.
