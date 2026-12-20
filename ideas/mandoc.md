# mandoc

## What it is

- **Category / scope:** man-info-viewer / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** Kristaps Dzonsons (founder); Ingo Schwarze (principal developer)
- **Licence:** ISC (some bundled files BSD-2-Clause/BSD-3-Clause)
- **Platform:** OpenBSD base; portable to Linux, NetBSD, FreeBSD, macOS, illumos
- **Status:** Mature; portable release 1.14.6 (2021) with continuing OpenBSD development
- **Repo:** http://mandoc.bsd.lv/

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Semantic man-page compiler: parses mdoc/man macros into a document tree and renders terminal, HTML5, PDF/PostScript and Markdown from one parse.
- consider — includes man/apropos/whatis viewer tools, strict linting/validation of manuals, man.cgi for web display.
- consider — small, fast, no groff dependency.

**For tam-view:** The old-hardware-friendly alternative to man-db+groff and a model for tam-view: parse once into a semantic tree, render many ways, validate input, stay small in C. ISC licence permits close study/reuse. Switching Tamlinux's man system is a distribution decision, not tam-view's, but tam-view rendering man pages should learn from its tree/TOC/link handling.

tam-view must render man-page overstrike/ANSI correctly as $PAGER/$MANPAGER; replacing man-db/info themselves is not the idea.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: http://mandoc.bsd.lv/
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `mandoc`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial verification: developer/licence/version from project INSTALL page and distro packaging; repo_url is the official project site — direct CVS repository URL (cvsweb.bsd.lv/mandoc) seen only in secondary sources, not verified as a clone URL.
