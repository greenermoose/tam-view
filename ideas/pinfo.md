# pinfo

## What it is

- **Category / scope:** man-info-viewer / main (Tier 2 in this report series)
- **Languages:** C (ncurses)
- **Principal developer:** Przemek Borys (original); Bas Zoetekouw (maintainer)
- **Licence:** GPL-2.0-only
- **Platform:** Linux, BSD, macOS (ncurses terminal)
- **Status:** Dormant but packaged; 0.6.13 is current release
- **Repo:** https://github.com/baszoetekouw/pinfo

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Lynx-style hypertext viewer unifying Info nodes and man pages in one interface: link selection/following, colourised and hypertextualised man pages, regex search, configurable keys and colours via pinforc.

**For tam-view:** Proof that one viewer can span man+info with browser-like link navigation — exactly tam-view's richer brief across formats. Small C/ncurses footprint suits old hardware; dormant upstream and GPL-2.0-only argue for reimplementing the idea in tam-view (with Lua 5.5/5.4-compatible config instead of pinforc) rather than adopting the code.

tam-view must render man-page overstrike/ANSI correctly as $PAGER/$MANPAGER; replacing man-db/info themselves is not the idea.

## Things to avoid

- Licence: GPL-2.0-only — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Status is Dormant but packaged; 0.6.13 is current release — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/baszoetekouw/pinfo
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `pinfo`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo, maintainers, GPL-2.0-only and features verified from distro packaging and Debian copyright file in search results; C inferred from configure script (AC_PROG_CC/C99) in search results.
