# newsboat

## What it is

- **Category / scope:** document-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** C++ and Rust
- **Principal developer:** Newsboat project (actively maintained fork of Newsbeuter)
- **Licence:** MIT (logo CC BY 4.0)
- **Platform:** Linux, macOS (text terminal)
- **Status:** Active; 2.45.1 (Nov 2026)
- **Repo:** https://github.com/newsboat/newsboat

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — RSS/Atom reader for text terminals: feed/article list views, filter language and meta-feeds (query feeds), macros, bookmarking via external scripts, HTML-to-text article rendering with link list, SQLite cache, podboat podcast companion.

**For tam-view:** Adjacent feed viewer; lessons for tam-view are list/detail navigation, saved searches as virtual collections, and rendering HTML articles to text with numbered links. C++/Rust plus STFL/SQLite/curl stack is too much to adopt; a tam-view feed mode, if any, should be a small reader over cached files, offline-first like offpunk.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/newsboat/newsboat
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `newsboat`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial verification: repo/C++/Rust/MIT/version verified from README and secondary listings; individual principal developer not verified, project named instead.
