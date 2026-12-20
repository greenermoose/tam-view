# diffoscope

## What it is

- **Category / scope:** diff-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Python
- **Principal developer:** Jérémy Bobbio (Lunar), Chris Lamb; Reproducible Builds contributors
- **Licence:** GPL-3.0-or-later
- **Platform:** Linux/POSIX; many external tools
- **Status:** Active; 342 Dec 2026 on PyPI
- **Repo:** https://salsa.debian.org/reproducible-builds/diffoscope

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — In-depth recursive comparison of files/archives/directories, unpacks containers and diffs contents with format-aware comparators, HTML/text reports.

**For tam-view:** Adjacent: comparator-plugin architecture for binary/container diff viewing; heavy external-tool dependency tree wrong as tam-view core, right as optional backend.

tam-view has no diff mode. Diff rendering and file navigation over many files are the gap; producing patches is out of scope.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Licence: GPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://salsa.debian.org/reproducible-builds/diffoscope
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `diffoscope`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/language via Salsa/PyPI.
