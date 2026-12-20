# log.io

## What it is

- **Category / scope:** log-viewer / boundary (Tier 3 in this report series)
- **Languages:** JavaScript (Node.js + socket.io)
- **Principal developer:** Narrative Science (Mike Smathers)
- **Licence:** Apache-2.0 (LICENSE file; GitHub shows NOASSERTION)
- **Platform:** Linux server; browser client
- **Status:** Legacy/archived org (NarrativeScience-old); historical
- **Repo:** https://github.com/NarrativeScience-old/log.io

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Harvester/file-input watches files (inotify), sends via TCP to server, broadcasts to browsers.
- consider — stream+source screens, activate pairs to watch/search, no persistence.

**For tam-view:** Historical boundary for tam-view: stream/source tagging model is useful vocabulary; multi-process Node/socket.io architecture is anti-pattern for single-machine old hardware

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Status is Legacy/archived org (NarrativeScience-old); historical — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/NarrativeScience-old/log.io
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `log.io`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: licence from README/LICENSE text, GitHub metadata NOASSERTION; current maintained fork unverified
