# jqp

## What it is

- **Category / scope:** structured-viewer / main (Tier 2 in this report series)
- **Languages:** Go (gojq, Bubble Tea)
- **Principal developer:** Noah Gorstein
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows; Homebrew/MacPorts/AUR/release binaries
- **Status:** Active; v0.9.0 in Homebrew/AUR Dec 2026
- **Repo:** https://github.com/noahgorstein/jqp

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — TUI jq playground: query, input preview and output kept in view together for JSON/NDJSON, save result.
- consider — teaches jq by live experiment rather than shell-history iteration.

**For tam-view:** tam-view: three-pane query playground is a richer-viewer mode candidate; Go binary moderate size for old hardware; jq/gojq engine, not Lua.

tam-view renders Markdown/HTML/Mermaid (P2) but has no structured-data tree mode. Folding, path context, and query-with-preview are the gap.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/noahgorstein/jqp
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `jqp`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via Homebrew/AUR/MacPorts metadata pointing to repo; feature detail from README summaries, not run-tested.
