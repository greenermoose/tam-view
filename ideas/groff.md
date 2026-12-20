# groff (GNU roff)

## What it is

- **Category / scope:** document-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** C++ (with C and Perl components)
- **Principal developer:** GNU Project (originally James Clark)
- **Licence:** GPL-3.0-or-later
- **Platform:** Linux, BSD, other POSIX systems
- **Status:** Active; 1.25.0 (Nov 2026)
- **Repo:** https://git.savannah.gnu.org/cgit/groff.git

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Full troff typesetting system: man/ms/mdoc-adjacent macro packages, preprocessors tbl (tables), eqn (equations), pic (diagrams), refer, soelim.
- consider — output to terminal, PostScript, PDF, HTML, DVI.
- consider — the formatter man-db pipes man pages through.

**For tam-view:** Adjacent typesetter, present on Tamlinux mainly as man-db's backend; tam-view needs to know its terminal output conventions (overstrike/bold/underline, OSC 8 links in newer versions) when displaying formatted pages, and tbl/eqn explain why some man pages render badly elsewhere. Heavyweight for what tam-view needs — mandoc is the lean contrast.

## Things to avoid

- Licence: GPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://git.savannah.gnu.org/cgit/groff.git
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `groff (GNU roff)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial verification: version/licence/developer from official GNU page and secondary listings; repository URL from secondary listing, not opened directly.
