# hexyl

## What it is

- **Category / scope:** hex-viewer / main (Tier 1)
- **Languages:** Rust
- **Principal developer:** David Peter (sharkdp)
- **Licence:** MIT OR Apache-2.0 (crates.io badge shows MIT; verify/elect at pinned version)
- **Platform:** Linux, macOS, Windows, BSD (Arch Extra)
- **Status:** active per survey (0.15–0.16 era per README install notes)
- **Repo:** https://github.com/sharkdp/hexyl

## Ideas worth taking

- adopt (model for a hex mode) — Colour by byte category: NULL, printable ASCII, ASCII whitespace, other ASCII, non-ASCII. One glanceable legend beats per-byte highlighting cost; categories are computable per viewport row cheaply. Configurable via `HEXYL_COLOR_*` env vars in the README.
- consider — Plain, scriptable dump output as the non-interactive form (a pager-less hexdump analogue): hex mode and pipe mode must both exist, with the pipe form byte-honest (bat.md contract).

## Things to avoid

- `tam-view` hex, if built, is read-only by default: hexyl is a viewer, heh.md/GHex-style editing is a separate explicit mode. Editing-by-default is the anti-pattern.
- Env-var colour config is discoverable only by reading docs; `tam-view` config belongs in one visible place (guide `g` pattern, P04).
- Licence dual-arm must be elected before any reuse.

## Where to look

- Repo README (inspected 2026-12-20): https://raw.githubusercontent.com/sharkdp/hexyl/master/README.md — category list verbatim (“NULL bytes, printable ASCII characters, ASCII whitespace characters, other ASCII characters and non-ASCII”) and `HEXYL_COLOR_*` variables.
- Survey record: CSV row `hexyl`; companions heh.md, hx.md, hexedit.md, xxd.md, od.md, hexdump.md, imhex.md.

## Verification

README inspected 2026-12-20. Not installed here; unbenchmarked.
