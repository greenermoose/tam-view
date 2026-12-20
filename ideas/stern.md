# stern

## What it is

- **Category / scope:** log-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** stern org (fork of wercker/stern)
- **Licence:** Apache-2.0
- **Platform:** Linux/macOS/Windows (needs kubeconfig/RBAC)
- **Status:** Active; v1.34.0 in search results (2026-05)
- **Repo:** https://github.com/stern/stern

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Tail many Kubernetes pods/containers at once, regex pod/container query, colour-coded multiplexed output with pod/container prefix, templates, since/tail/timestamps.

**For tam-view:** Adjacent for tam-view: colour+prefix multiplexing of many sources and regex source selection; k8s API dependency itself out of scope for Tamlinux desktop

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/stern/stern
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `stern`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/language; original wercker repo discontinued, stern/stern is fork
