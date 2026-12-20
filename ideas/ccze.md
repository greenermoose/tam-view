# ccze

## What it is

- **Category / scope:** log-viewer / adjacent (Tier 3 in this report series)
- **Languages:** C
- **Principal developer:** Unknown (madhouse-project archive)
- **Licence:** GPL-2.0-or-later (some packages GPL-2.0-only)
- **Platform:** Linux/BSD
- **Status:** Unmaintained since ~2003 per search results; still packaged
- **Repo:** https://git.madhouse-project.org/archive/ccze

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Modular plugin log colouriser (syslog/httpd/postfix/exim/squid/vsftpd etc.), ANSI or HTML output, classic tail -f | ccze | less -R idiom.

**For tam-view:** Adjacent/historical for tam-view: per-format plugin colourising predates zero-config matchers; GPL and dead upstream = reference only

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Licence: GPL-2.0-or-later (some packages GPL-2.0-only) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Status is Unmaintained since ~2003 per search results; still packaged — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://git.madhouse-project.org/archive/ccze
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `ccze`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: principal developer not verified; repo is archive mirror, GitHub mirrors exist but canonical status unclear
