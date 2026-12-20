# glow

## What it is

- **Category / scope:** markdown-viewer / main (Tier 1)
- **Languages:** Go
- **Principal developer:** Charmbracelet (survey: “Charm, Go”)
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows, BSD
- **Status:** active; installed here as `glow version 3.1.0`, verified locally 2026-12-20
- **Repo:** https://github.com/charmbracelet/glow

## Ideas worth taking

- adopt (mostly held) — Styled terminal Markdown as a pager-adjacent default: headings, lists, code, links rendered for the terminal width. `tam-view` already renders Markdown/HTML/Mermaid to terminal text with raw `R` toggle (P2), ANSI styling (P03), and link following (P04). Parity, not new work.
- consider — TUI discovery mode: `glow [DIR]` browses Markdown under a directory/repo, with line numbers in TUI mode (`-l`): a document-set browser over one directory, relevant to Fred’s home/business/Rotary sets and to frogmouth.md navigation.
- consider — Width control (`-w`, 0 disables), style by name/JSON path (`-s`, default `auto`), `--pager` delegation, and `--preserve-new-lines`: rendering knobs that are explicit and composable rather than hidden.
- consider — Image rendering when the terminal supports it (kitty/sixel, `--images`, `GLOW_IMAGE_PROTOCOL`, row cap) — only as a capability-gated extra with a text fallback (see mdfried.md, chafa.md).

## Things to avoid

- Reject remote/README fetching as a `tam-view` default: local-first, no cloud stash, no network on open. Fetching, if ever wanted, is an explicit user action.
- `tam-view` keeps a raw-source toggle as a first-class view (`R`, P2); do not lose it to a render-only surface.
- Graphics protocols tam-last may not speak must degrade to designed text, never broken escapes (P03 capability matrix lesson).

## Where to look

- Installed `glow --help` / `--version` (3.1.0) on this host: `-t/--tui`, `-p/--pager`, `-w/--width`, `-s/--style`, `-l/--line-numbers`, `--images`.
- Repo above; survey record: CSV row `glow`; companions frogmouth.md, mdcat.md, mdfried.md, lowdown.md, md4c.md.

## Verification

Local installation and help verified 2026-12-20; licence/features from survey primary pass. No performance claim made.
