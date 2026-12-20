# info (GNU Texinfo)

## What it is

- **Category / scope:** man-info-viewer / main (Tier 2 in this report series)
- **Languages:** C (info reader; Texinfo suite also Perl)
- **Principal developer:** GNU Project / Free Software Foundation
- **Licence:** GPL-3.0-or-later
- **Platform:** Linux, BSD, other Unix-like systems
- **Status:** Active; Texinfo 7.3 (Mar 2026)
- **Repo:** https://git.savannah.gnu.org/cgit/texinfo.git

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Hypertext manual reader predating the web: node tree with menus, cross-references, indices, next/prev/up navigation, incremental search, index lookup (i), dir file as top-level catalogue, whole-file dump (g *) for linear reading.
- consider — same source also typesets to print/PDF/HTML via texi2any.

**For tam-view:** Info's node/menu/index model is the richest navigation scheme in this cluster and directly informs tam-view TOC, index search and cross-reference following for long documents. Its keybindings are famously alien, so borrow the model, not the keys. Arch ships texinfo; tam-view should open .info files rather than ignore a whole manual corpus.

tam-view must render man-page overstrike/ANSI correctly as $PAGER/$MANPAGER; replacing man-db/info themselves is not the idea.

## Things to avoid

- Licence: GPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://git.savannah.gnu.org/cgit/texinfo.git
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `info (GNU Texinfo)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial verification: version/licence/C from GNU manual and Arch man page in search results; repository URL and principal developer from secondary (Wikipedia) listing, not the Savannah page itself.
