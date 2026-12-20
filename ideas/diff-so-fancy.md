# diff-so-fancy

## What it is

- **Category / scope:** diff-viewer / main (Tier 2 in this report series)
- **Languages:** Perl
- **Principal developer:** Paul Irish / so-fancy contributors (Scott Baker named by LinuxLinks)
- **Licence:** MIT
- **Platform:** Any Perl platform, terminal pager
- **Status:** Active-ish; 1.4.14, Nov 2026 update
- **Repo:** https://github.com/so-fancy/diff-so-fancy

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Reformats unified diff for humans: cleaner headers, intra-line highlighting via diff-highlight, git-config-driven options.

**For tam-view:** Small filter-over-diff model; git-config as config store is a caution (tam-view should own its config, Lua-readable).

tam-view has no diff mode. Diff rendering and file navigation over many files are the gap; producing patches is out of scope.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/so-fancy/diff-so-fancy
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `diff-so-fancy`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: principal developer attribution differs by source; flagged.
