# yq (mikefarah)

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** Mike Farah
- **Licence:** MIT (bundled dependencies add Apache-2.0/BSD/MPL-2.0/Unicode notices per package metadata)
- **Platform:** Linux, macOS, Windows; package managers and container
- **Status:** Very active; v4.55.1 in Homebrew Dec 2026
- **Repo:** https://github.com/mikefarah/yq

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — jq-like syntax across YAML/JSON/XML/CSV/TSV/TOML/HCL/properties, in-place edit preserving YAML comments, merge/convert.
- consider — dependency-free binary.

**For tam-view:** tam-view: comment-preserving YAML handling is the hard lesson for config viewing/editing; name collision with kislyuk/yq (Python jq wrapper) is a documentation trap; Go binary fine on old hardware.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/mikefarah/yq
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `yq (mikefarah)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/Homebrew; dependency licence bundle from pkg.so metadata, not audited.
