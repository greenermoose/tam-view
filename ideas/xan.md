# xan

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** Guillaume Plique; Sciences Po médialab
- **Licence:** MIT OR Unlicense (files UNLICENSE/LICENSE-MIT/COPYING; no plain LICENSE file)
- **Platform:** Linux, macOS, Windows; Cargo/Homebrew/Arch/pacman, NetBSD, Nix, Conda
- **Status:** Very active, pre-1.0; v0.61.0 (2026-09-11)
- **Repo:** https://github.com/medialab/xan

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — CSV magician: fork of BurntSushi xsv nearly entirely rewritten.
- consider — preview/describe/filter/slice/aggregate/sort/join/visualise, SIMD CSV parser and parallelism (project claims, unbenchmarked), uniform-row-length expectation.

**For tam-view:** tam-view: preview/describe/visualise verbs show tabular summarisation beyond raw grid; pre-1.0 CLI churn caution; licence-file placement breaks naive automated checkers — packaging lesson.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/medialab/xan
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `xan`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/Homebrew/Debian ITP; performance claims project's, unbenchmarked.
