# md4c

## What it is

- **Category / scope:** document-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** C
- **Principal developer:** mity
- **Licence:** MIT
- **Platform:** Windows and POSIX systems (library)
- **Status:** Maintained as independent open-source software; 0.5.2 packaged
- **Repo:** https://github.com/mity/md4c

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Fast, compact, dependency-free CommonMark parser as a single md4c.c/md4c.h pair with a SAX-like callback interface (no document tree built unless the caller builds one).
- consider — passes CommonMark 0.31.2 compliance tests.
- consider — used by Qt, LibreOffice, Blender, ONLYOFFICE.
- consider — md2html utility included.

**For tam-view:** Adjacent parser library and the other strong engine candidate beside lowdown: drop-in C, MIT, streaming callbacks suit a small tam-view that renders incrementally and builds its own TOC/link index, ideal for old hardware. Compare GFM extension coverage (tables/footnotes/task lists) and error behaviour on hostile Markdown against lowdown before choosing; neither embeds Lua, keeping tam-view's Lua 5.5/5.4 seam clean.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/mity/md4c
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `md4c`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo, C, MIT, single-file design and CommonMark compliance claim verified from README in search results; developer's full name not verified, handle used; compliance/performance claims are the project's own, not independently tested.
