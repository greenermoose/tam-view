# chafa

## What it is

- **Category / scope:** document-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** C
- **Principal developer:** Hans Petter Jansson
- **Licence:** LGPL-3.0-or-later
- **Platform:** Linux, macOS, Windows (terminal)
- **Status:** Active; commits in Nov 2026
- **Repo:** https://github.com/hpjansson/chafa

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Terminal graphics converter/library: images and animated GIFs to sixel/kitty/iTerm2 graphics or ANSI/Unicode character art, capability detection across terminals from teleprinters to modern emulators, stable public C API (libchafa), used as the fallback renderer by mdless and mdfried.

**For tam-view:** Adjacent image layer for tam-view: the designed-degradation path when tam-last lacks a graphics protocol, so Markdown/man images become character art instead of vanishing. Budget CPU on old machines (dithering/resizing) and make images opt-in/lazy. LGPL C library is linkable with care; subprocess use avoids most obligations.

## Things to avoid

- Licence: LGPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/hpjansson/chafa
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `chafa`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo, C, LGPLv3+, developer and library/API design verified from README and official site in search results.
