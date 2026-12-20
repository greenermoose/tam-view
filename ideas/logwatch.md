# Logwatch

## What it is

- **Category / scope:** log-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Perl
- **Principal developer:** Kirk Bauer
- **Licence:** MIT/X-Consortium
- **Platform:** Linux/Unix
- **Status:** Active on SourceForge git; 7.10 tagged, master commits in search results
- **Repo:** https://sourceforge.net/p/logwatch/git/ci/master/tree/

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Pluggable per-service scripts summarise a period's logs into a report (detail levels, HTML/text), cron-driven rather than interactive.

**For tam-view:** Adjacent for tam-view: per-service summariser plugins and detail-level idea for a 'what happened since boot/yesterday' view; batch report is not a viewer

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://sourceforge.net/p/logwatch/git/ci/master/tree/
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Logwatch`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified SourceForge git/developer/licence/language; repo_url is SourceForge tree URL, clone URL not verified — partial
