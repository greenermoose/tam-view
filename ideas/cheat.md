# cheat

## What it is

- **Category / scope:** man-info-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** Christopher Allen Lane
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows (terminal)
- **Status:** Active; 5.1.0, repo activity in 2026
- **Repo:** https://github.com/cheat/cheat

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Personal/community cheatsheets as plain-text files named by command, searched by phrase or regex, filtered by tag/path, syntax-highlighted via Chroma with YAML frontmatter (tags, syntax), edit-in-place, multiple cheatpaths including project-local .cheat directories.
- consider — ships no sheets itself.

**For tam-view:** Adjacent help viewer; its plain-text, user-owned, searchable sheet store is a model for Tamlinux's own help/notes inside tam-view, and project-local sheets mirror per-directory docs. Content is separate from the tool — Tamlinux would need its own sheets. Go footprint again counts.

tam-view must render man-page overstrike/ANSI correctly as $PAGER/$MANPAGER; replacing man-db/info themselves is not the idea.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/cheat/cheat
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `cheat`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial verification: repo/Go/MIT/features verified from README; principal developer name from secondary LinuxLinks listing.
