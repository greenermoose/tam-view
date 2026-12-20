# cr3

## What it is

- **Category / scope:** historical-pager / boundary (Tier 3 in this report series)
- **Languages:** unknown
- **Principal developer:** unknown (Berkeley Unix predecessor)
- **Licence:** unknown
- **Platform:** PDP-11/VAX Unix at Berkeley
- **Status:** historical predecessor
- **Repo:** none public (described in Halbert history)

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Page-at-a-time pipe output signalling with terminal bell after 24 lines, waiting for carriage return. Its failure when bells were disconnected motivated more.

**For tam-view:** Cautionary boundary for tam-view richer viewer: never signal state only by bell/invisible means; show position and waiting state visibly.

## Things to avoid

- Status is historical predecessor — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: none public (described in Halbert history)
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `cr3`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: only Halbert account found; author/language/licence unverified.
