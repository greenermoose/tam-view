# Gonzo

## What it is

- **Category / scope:** log-viewer / main (Tier 2 in this report series)
- **Languages:** Go (Bubble Tea/Lipgloss); embedded React dashboard
- **Principal developer:** ControlTheory (control-theory)
- **Licence:** MIT
- **Platform:** Linux/macOS/Windows
- **Status:** New/active; repo created 2025-08, v0.5.1 in search results (2026-12)
- **Repo:** https://github.com/control-theory/gonzo

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — 2025 k9s-inspired TUI: 2x2 dashboard (live stream, severity chart, word-frequency heatmap, timeline), auto-detect JSON/logfmt/plain, custom YAML formats, stdin/file/k8s/Docker/syslog/OTLP inputs, fullscreen viewer, optional AI insights, embedded browser dashboard (Dstl8.Lite).

**For tam-view:** Modern tam-view comparator: dashboard-plus-viewer and severity/timeline at a glance; AI/OTLP/web-dashboard scope is likely excess weight for old hardware — take the glanceable panels, not the stack

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/control-theory/gonzo
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Gonzo`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/language/licence via project site/pkg.go.dev search results; AI claims unbenchmarked
