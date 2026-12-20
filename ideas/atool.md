# atool (als / acat archive listing)

## What it is

- **Category / scope:** adjacent-preprocessor / adjacent (Tier 3 in this report series)
- **Languages:** Perl
- **Principal developer:** Oskar Liljeblad
- **Licence:** GPL-2.0-or-later per source headers; some packagers label GPL-3.0-or-later
- **Platform:** Terminal/pipe; Linux/Unix
- **Status:** Dormant upstream (0.39.0, still packaged)
- **Repo:** none public (Savannah project page only; no repo verified in this pass)

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Archive front-end dispatching to external tools by type: als lists archive contents, acat extracts a member to stdout, aunpack/apack extract/create. Used by ranger scope.sh for archive previews.

**For tam-view:** Archive-as-viewable-document idea for tam-view: list first, view member without unpacking, never extract blindly. LICENCE TRAP: source vs packager licence labels disagree. No public repo verified (Savannah project page only).

## Things to avoid

- Licence: GPL-2.0-or-later per source headers; some packagers label GPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Status is Dormant upstream (0.39.0, still packaged) — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: none public (Savannah project page only; no repo verified in this pass)
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `atool (als / acat archive listing)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial/no-repo: author/language/commands verified; repo and exact licence label unresolved.
