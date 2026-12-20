# jc

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Python
- **Principal developer:** Kelly Brazil
- **Licence:** MIT (vendored files carry Python-2.0 and BSD-3-Clause notices per Debian copyright)
- **Platform:** Linux, macOS, Windows; pip/Homebrew/distro packages, precompiled binaries
- **Status:** Very active; v1.26.3 (2026-11-29)
- **Repo:** https://github.com/kellyjonbrazil/jc

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Converts output of many CLI tools, file types and strings to JSON/YAML/dicts with strict schemas (typed numbers/booleans/nulls) or raw mode.
- consider — magic syntax runs command directly.
- consider — streaming parsers as library.

**For tam-view:** tam-view: feeder pattern — unstructured command output becomes structured data tam-view can render; schema/typing discipline worth copying; Python runtime cost on old hardware if bundled.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/kellyjonbrazil/jc
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `jc`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/Homebrew; vendored licence detail from Ubuntu copyright file.
