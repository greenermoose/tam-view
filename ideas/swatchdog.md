# swatchdog (swatch)

## What it is

- **Category / scope:** log-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Perl
- **Principal developer:** Todd Atkins
- **Licence:** GPL-2.0 (GPLv2+ in some packages)
- **Platform:** Unix/Linux/BSD
- **Status:** Legacy/mature; 3.2.4 newest in ports results
- **Repo:** https://github.com/ToddAtkins/swatchdog

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Simple WATCHer: follow log, regex patterns trigger actions (echo, mail, exec script, throttle), examine mode for existing files.

**For tam-view:** Adjacent for tam-view: pattern->action alerting while following (e.g. bell/mark on ERROR) — keep actions explicit/safe, never silent exec from log content

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Licence: GPL-2.0 (GPLv2+ in some packages) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Status is Legacy/mature; 3.2.4 newest in ports results — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/ToddAtkins/swatchdog
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `swatchdog (swatch)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: repo from secondary article; licence exact variant varies by package
