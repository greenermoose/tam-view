# Dozzle

## What it is

- **Category / scope:** log-viewer / boundary (Tier 3 in this report series)
- **Languages:** Go backend + Vue/TypeScript frontend
- **Principal developer:** amir20
- **Licence:** MIT
- **Platform:** Docker/Podman host; browser client
- **Status:** Very active; v11.x in search results (2026-12)
- **Repo:** https://github.com/amir20/dozzle

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Realtime container log viewer (Docker/Swarm/K8s), no log storage, live only, fuzzy container search, regex/SQL filtering, split panes, CPU/memory readouts, ~7MB scratch container.

**For tam-view:** Boundary for tam-view: live-only/no-storage stance and split-pane compare are borrowable; Docker-socket web app is not a desktop viewer model and socket access is privileged

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/amir20/dozzle
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Dozzle`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/language; size claim project's, unbenchmarked
