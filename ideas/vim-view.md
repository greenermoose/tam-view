# view / vim -R (Vim read-only mode)

## What it is

- **Category / scope:** editor-viewer / main (Tier 2 in this report series)
- **Languages:** C; Vimscript
- **Principal developer:** Bram Moolenaar (Vim originator); Vim project
- **Licence:** Vim licence (GPL-compatible charityware; modified copies may go under GPL-2.0-or-later)
- **Platform:** Terminal (also GUI gvim); Linux/Unix, Windows, macOS
- **Status:** Active
- **Repo:** https://github.com/vim/vim

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Read-only is a buffer flag, not a separate viewer: full search, folds, syntax, marks and windows remain, writing is blocked until deliberately overridden (:w! / :set noro). The classic proof users will accept an editor as viewer if accidental overwrite is impossible by default.

**For tam-view:** Baseline expectation for tam-view: richer-than-less navigation is normal, but tam-view must make read-only state visible and escape-to-edit explicit, unlike Vim's easily reset flag. Heavy full editor is not the model, only the mode.

tam-view is a viewer, not an editor engine. The wrapper layer (strip chrome, no swap, q to quit, return-to-position) is the lesson, not the editor.

## Things to avoid

- Licence: Vim licence (GPL-compatible charityware; modified copies may go under GPL-2.0-or-later) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/vim/vim
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `view / vim -R (Vim read-only mode)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified view/vim -R equivalence and licence from Vim docs/search; current maintainer detail partial.
