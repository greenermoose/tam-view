# man-db (man)

## What it is

- **Category / scope:** man-info-viewer / main (Tier 2 in this report series)
- **Languages:** C (C99)
- **Principal developer:** Colin Watson (maintainer); originally John W. Eaton and others
- **Licence:** GPL-2.0-or-later for own code, effectively GPL-3.0-or-later as a whole via Gnulib (Arch: GPL-2.0-or-later AND GPL-3.0-or-later)
- **Platform:** Linux and other Unix-like systems (Arch core package, provides man)
- **Status:** Active; 2.13.3 in Arch core Nov 2026
- **Repo:** https://gitlab.com/man-db/man-db

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — The standard Unix manual system: man/apropos/whatis/mandb with a Berkeley DB whatis index, section and locale selection, formatting via groff to the pager, hyperlinking of cross-references in supporting pagers, catman preformatted-page cache.

**For tam-view:** Tamlinux on Arch inherits this; tam-view should interoperate (open man pages, follow SEE ALSO references, search apropos) rather than replace it. Its pipeline (source roff -> formatter -> pager) is the raw-vs-rendered split tam-view needs, and its index/cache shows the cost of fast lookup on old disks. Depends on groff+less, so footprint is the whole chain.

tam-view must render man-page overstrike/ANSI correctly as $PAGER/$MANPAGER; replacing man-db/info themselves is not the idea.

## Things to avoid

- Licence: GPL-2.0-or-later for own code, effectively GPL-3.0-or-later as a whole via Gnulib (Arch: GPL-2.0-or-later AND GPL-3.0-or-later) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://gitlab.com/man-db/man-db
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `man-db (man)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo, C99, maintainer, Arch version/licences and Gnulib licensing note verified from project README and Arch packaging in search results.
