# tealdeer (tldr)

## What it is

- **Category / scope:** man-info-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** tealdeer-rs team (originally dbrgn)
- **Licence:** MIT OR Apache-2.0
- **Platform:** Linux, macOS, Windows (terminal; Arch extra, provides tldr)
- **Status:** Active; 1.9.1 in Arch extra Oct 2026
- **Repo:** https://github.com/tealdeer-rs/tealdeer

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Client for tldr pages: simplified, example-first, community-maintained man-page summaries in Markdown, cached locally for offline use, custom/local pages, platform/language selection, very fast startup as a design goal.

**For tam-view:** Adjacent, honestly not a man viewer: it views a different, example-driven corpus. Lesson for tam-view/Tamlinux help is layered documentation — tldr summary first, full man/info page one key away — with an offline cache, which suits old laptops. Do not confuse the client with the tldr-pages content licence/governance.

tam-view must render man-page overstrike/ANSI correctly as $PAGER/$MANPAGER; replacing man-db/info themselves is not the idea.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/tealdeer-rs/tealdeer
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `tealdeer (tldr)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial verification: repo/Rust/dual licence/Arch version verified from README and Arch; principal developer named only as the tealdeer-rs org/original dbrgn account, individual maintainers not verified.
