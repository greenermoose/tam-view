# bat

## What it is

- **Category / scope:** cat-pager-hybrid / main (Tier 1)
- **Languages:** Rust
- **Principal developer:** David Peter (sharkdp) and maintainers
- **Licence:** MIT OR Apache-2.0 (GitHub badge showing only Apache-2.0 is a trap; elect and record an arm before reuse)
- **Platform:** Linux, macOS, Windows, BSD
- **Status:** active (0.27.0); installed here as `bat 0.27.0`, verified locally 2026-12-20
- **Repo:** https://github.com/sharkdp/bat

## Ideas worth taking

- adopt (contract, evaluate for tam-view) — Page only if output exceeds the screen, and behave as plain `cat` when piped/not a TTY. Near-zero cost, prevents breaking scripts. `tam-view` redirected stdout already stays byte-for-byte (WHATNOW “WATCH OUT”); a quit-if-one-screen default for interactive use is the open Fred decision (see less.md).
- consider — Syntax highlighting with line numbers and a Git-change gutter as the default file view. `tam-view` has line-jump/search highlighting (P01/P03) but no source highlighting or git gutter; the gutter is a visible-state idea worth a mode, not a default.
- consider — Non-printable display (`--show-all`, tabs/newlines) as an explicit toggle. Useful for logs and hex-adjacent inspection without a hex mode; must never be the silent default on hostile files.
- consider — `--style=plain` twice (`-pp`) disabling paging as well as decoration: escape hatches should compound visibly, one key/flag per layer.

## Things to avoid

- Do not adopt syntect/oniguruma grammar-bundle footprint as the old-hardware default; highlighting needs size/line-length cutoffs and a visibly-plain fallback.
- Licence trap: dual MIT OR Apache-2.0 with single-licence badges in places. Verify at the pinned version.
- Name trap: Debian renames it `batcat` to avoid a clash; `tam-view` has no such clash, but do not import the alias.

## Where to look

- Installed `bat --help` on this host (0.27.0): `--show-all`, `--nonprintable-notation`, `--binary`, `-p/--plain`, `-l/--language`.
- Repo: https://github.com/sharkdp/bat
- Survey record: CSV row `bat`; companions prettybat.md, ccat.md, aha.md.

## Verification

Licence, features, and version verified in survey and locally 2026-12-20. Performance unbenchmarked.
