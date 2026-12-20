# pdftotext (Poppler)

## What it is

- **Category / scope:** document-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** C++
- **Principal developer:** freedesktop.org Poppler project (Albert Astals Cid and contributors; fork of Xpdf by Derek Noonburg)
- **Licence:** GPL-2.0 or GPL-3.0 (GPL, not LGPL — linking makes the result GPL)
- **Platform:** Linux, BSD, macOS, Windows
- **Status:** Very active; 26.12.0 (Dec 2026)
- **Repo:** https://gitlab.freedesktop.org/poppler/poppler

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Extracts PDF text for terminal reading/search (pdftotext file.pdf - | grep), layout-preserving and raw modes, bounding-box output for positional search.
- consider — sibling utilities pdfinfo/pdffonts/pdfimages/pdftoppm cover metadata and page rendering.

**For tam-view:** Adjacent extractor giving tam-view a credible PDF story: pipe extracted text into the pager with search, keep layout mode for tables, and treat PDFs as untrusted input (Poppler is security-sensitive; run extraction as a separate process, never link it into tam-view, which also keeps GPL linking obligations out). Reading order/columns will sometimes be wrong — show that honestly with a raw/layout toggle.

## Things to avoid

- Licence: GPL-2.0 or GPL-3.0 (GPL, not LGPL — linking makes the result GPL) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://gitlab.freedesktop.org/poppler/poppler
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `pdftotext (Poppler)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial verification: C++, version and GPL-not-LGPL warning verified from project README text in search results; exact GPL variant choice and repository URL from secondary listings.
