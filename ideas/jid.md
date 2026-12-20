# jid

## What it is

- **Category / scope:** structured-viewer / main (Tier 2 in this report series)
- **Languages:** Go
- **Principal developer:** simeji (handle only verified)
- **Licence:** MIT
- **Platform:** Linux, macOS, FreeBSD, Windows; Homebrew/pkg/go install
- **Status:** Active again; v1.1.3 in Homebrew Dec 2026
- **Repo:** https://github.com/simeji/jid

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Json Incremental Digger: drill down by typing dot-path queries with suggestion/autocomplete and JMESPath support, highlighted match in view, -q outputs query for jq.
- consider — discovery-first, not transformation.

**For tam-view:** tam-view: incremental path-typing with completion is a low-learning-curve navigation model for non-jq users; small Go binary suits old hardware.

tam-view renders Markdown/HTML/Mermaid (P2) but has no structured-data tree mode. Folding, path context, and query-with-preview are the gap.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/simeji/jid
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `jid`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo and Homebrew/MacPorts metadata; developer real name not verified.
