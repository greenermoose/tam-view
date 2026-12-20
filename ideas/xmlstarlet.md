# XMLStarlet

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** C (libxml2, libxslt)
- **Principal developer:** XMLStarlet project (original authors not verified; new GitHub home 2025/26)
- **Licence:** MIT
- **Platform:** Linux, BSD, macOS, Windows, Solaris
- **Status:** Revived after long quiet period; 1.7.0 released from new GitHub home per SourceForge news (date relative in search results)
- **Repo:** https://github.com/xmlstarlet/xmlstarlet

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Unix-style XML toolkit: query (XPath), transform (XSLT), validate, edit, format/beautify as shell subcommands akin to grep/sed/awk for XML.

**For tam-view:** tam-view: XML viewing lesson is format/query/validate as separate verbs over libxml2; small C footprint suits old hardware; XPath is another non-Lua query dialect to avoid multiplying.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/xmlstarlet/xmlstarlet
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `XMLStarlet`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

PARTIAL: repo URL and revival from SourceForge project news, licence/language from SourceForge/Wikipedia; principal developer and exact 1.7.0 date not verified from primary repo.
