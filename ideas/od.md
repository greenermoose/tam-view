# od

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** Jim Meyering; GNU coreutils contributors
- **Licence:** GPL-3.0-or-later
- **Platform:** POSIX/Linux (GNU coreutils)
- **Status:** Active; coreutils 9.12 Sep 2026 in search results
- **Repo:** https://cgit.git.savannah.gnu.org/cgit/coreutils.git

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Octal-first dump with many typed formats (char, decimal, float, hex), address radix, skip/read-bytes, duplicate-line folding.

**For tam-view:** For tam-view: Typed interpretation (ints/floats of widths/endian) beyond raw hex; already on Arch base. Folding repeated lines helps huge sparse files.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: GPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://cgit.git.savannah.gnu.org/cgit/coreutils.git
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `od`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: repo/licence/author from search snippets/man, not opened primary cgit.
