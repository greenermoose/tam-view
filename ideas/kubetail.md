# kubetail

## What it is

- **Category / scope:** log-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Go (current dashboard; older kubetail was Bash — see verification)
- **Principal developer:** kubetail-org
- **Licence:** Apache-2.0
- **Platform:** Linux/macOS/Windows
- **Status:** Active; cli/v0.18.0 in search results (2026-06), pushed recently
- **Repo:** https://github.com/kubetail-org/kubetail

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Real-time Kubernetes logging dashboard: merge all containers in a workload into one chronological timeline, terminal or browser, desktop/cluster/Docker run modes.

**For tam-view:** Adjacent for tam-view: merged chronological timeline across sources (vs pane-per-source) at workload scale; browser/cluster scope out of Tamlinux scope

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/kubetail-org/kubetail
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `kubetail`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: name reused — older Bash kubetail vs current Go dashboard; verify which project any older advice refers to
