# page (I60R, Neovim pager)

## What it is

- **Category / scope:** general-pager / boundary (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** I60R
- **Licence:** MIT
- **Platform:** Linux, macOS (needs Neovim)
- **Status:** dormant-ish (4.6.3, 2022) but packaged
- **Repo:** https://github.com/I60R/page

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Redirects text into Neovim as $PAGER, can reuse existing Neovim process, streaming logs/diffs with editor navigation/search.

**For tam-view:** Boundary model for tam-view richer viewer: reuse-editor power vs standalone lightness; Neovim embeds LuaJIT/5.1 heritage conflicting with Tamlinux Lua 5.5/5.4 rule if adopted.

tam-view already pages files/pipes on the primary screen, with line/half-page/page motion, POSIX regex search, marks, horizontal chop/scroll, follow/watch (P1/P5), and leaves the last page visible. Ideas above that duplicate that are parity, not new work.

## Things to avoid

- Status is dormant-ish (4.6.3, 2022) but packaged — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Lua flavour conflict: this project's Lua is not PUC Lua 5.5/5.4-compatible. Borrow UX, not the binding.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/I60R/page
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `page (I60R, Neovim pager)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/Homebrew MIT/Rust; editor-pager cluster may also cover it.
