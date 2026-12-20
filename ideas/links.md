# Links

## What it is

- **Category / scope:** boundary-text-browser / boundary (Tier 3 in this report series)
- **Languages:** C
- **Principal developer:** Mikuláš Patočka; Karel Kulhavý, Petr Kulhavý, Martin Pergel (Twibright Labs)
- **Licence:** GPL-2.0-or-later (with OpenSSL linking exception in some copies)
- **Platform:** Terminal and graphical (framebuffer/X11); Linux/Unix
- **Status:** Slow-moving (2.30, Jul 2024)
- **Repo:** none public (tarballs only from links.twibright.com)

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Text and graphical web browser with pull-down menus, tables/frames, horizontal scrolling, partial HTML 4.0.
- consider — hand-written C HTTP/HTML parser. Renders complex pages in a terminal better than Lynx-era tools.

**For tam-view:** For tam-view: Layout-quality reference for terminal document rendering; no public source repository found in this pass (tarballs from links.twibright.com), so it is not a dependable Tamlinux dependency.

## Things to avoid

- Licence: GPL-2.0-or-later (with OpenSSL linking exception in some copies) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: none public (tarballs only from links.twibright.com)
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Links`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial/no-repo: authors/licence verified from project site; no public repo located, language from project docs.
