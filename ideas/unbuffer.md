# unbuffer (Expect)

## What it is

- **Category / scope:** general-pager / adjacent (Tier 3 in this report series)
- **Languages:** Tcl (Expect script)
- **Principal developer:** Don Libes (NIST)
- **Licence:** Public domain (US government work; Expect package mixed)
- **Platform:** Unix, Linux
- **Status:** legacy, shipped with Expect
- **Repo:** none public (part of Expect; core.tcl-lang.org docs)

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — PTY wrapper making programs think stdout is a terminal, defeating block buffering and preserving colour when piping to pager.
- consider — -p pipeline mode.

**For tam-view:** PTY/colour-preservation trick tam-view richer viewer/tam-last may need when capturing command output; security/echo implications.

tam-view already pages files/pipes on the primary screen, with line/half-page/page motion, POSIX regex search, marks, horizontal chop/scroll, follow/watch (P1/P5), and leaves the last page visible. Ideas above that duplicate that are parity, not new work.

## Things to avoid

- Status is legacy, shipped with Expect — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: none public (part of Expect; core.tcl-lang.org docs)
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `unbuffer (Expect)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: author/public-domain verified via packaging/FAQ; canonical repo not verified.
