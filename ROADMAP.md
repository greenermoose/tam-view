# tam-view roadmap

`tam-view` is Tamlinux's text, Markdown, HTML, and Mermaid viewer, for a
terminal or in a window. It is written in C17 on top of `libtam` and
`tam-atom`.

- **Current version:** `0.5.2` (branch `dev`)
- **Progress:** PH01 to PH06 done, PH07 waits for Fred's trial
- **Versioning:** Semantic versioning; during 0.x, minor marks a phase and
  patch marks milestones or fixes within it.

## Phase summary

| Phase | Versions | Goal | Plan | Status |
| --- | --- | --- | --- | --- |
| **PH01** | 0.0.1–0.1.0 | Reliable terminal text viewer with regex search, marks, horizontal scroll, and follow mode | [P01-text-viewer.md](plans/P01-text-viewer.md) | Done |
| **PH02** | 0.2.0 | Render Markdown, HTML, and Mermaid diagrams as readable terminal text | [P02-rendering.md](plans/P02-rendering.md) | Done |
| **PH03** | 0.3.0–0.3.1 | ANSI SGR styling, live regex search highlighting, and EOF wait default | [P03-styling-and-highlighting.md](plans/P03-styling-and-highlighting.md) | Done (2026-11-22) |
| **PH04** | 0.4.0–0.4.6 | Link navigation, page overlap, `libtam-render` extraction, and `libtam` TTY/pause integration | [P04-link-navigation.md](plans/P04-link-navigation.md) | Done (2026-11-26) |
| **PH05** | 0.4.2+ | Watch active named files by default as data is appended | [P05-watch-mode.md](plans/P05-watch-mode.md) | Done (2026-11-25) |
| **PH06** | 0.4.14–0.4.21 | A test for every key and option before the 0.9 port | [P06-tests-before-the-port.md](plans/P06-tests-before-the-port.md) | Done (2026-12-27) |
| **PH07** | 0.4.26–0.5.0 | One command, as text or in a window | [P07-text-and-window.md](plans/P07-text-and-window.md) | In progress |

## Phases and milestones

### Phase PH01: Reliable text viewer (0.0.1–0.1.0) — [P01-text-viewer.md](plans/P01-text-viewer.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.0.1** | First text viewer: page files or piped input, jump to line, literal search, leave last view on exit | Done |
| **0.1.0** | POSIX regex search, marks, horizontal scrolling, file list, and follow mode | Done |

### Phase PH02: Render markup and diagrams (0.2.0) — [P02-rendering.md](plans/P02-rendering.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.2.0** | Render mode for Markdown, HTML, and Mermaid flowcharts (including Linux console ASCII layout) in the same pager | Done |

### Phase PH03: Styling and search highlighting (0.3.0–0.3.1) — [P03-styling-and-highlighting.md](plans/P03-styling-and-highlighting.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.3.0** | Optional ANSI SGR styling and live regex search highlighting via sidecar spans (`--color`/`--no-color`, `NO_COLOR`, `C` toggle) | Done (2026-11-22) |
| **0.3.1** | Wait for `q` at EOF by default; add `-E`/`--quit-at-eof` option | Done (2026-11-22) |

### Phase PH04: Link navigation and libtam integration (0.4.0–0.4.6) — [P04-link-navigation.md](plans/P04-link-navigation.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.4.0** | Hyperlink focus/following (local docs/anchors with back-history, external `xdg-open`, OSC 8), attention line, footer, `g` guide | Done (2026-11-22) |
| **0.4.1** | Review R1 fixes for piped rendering, cache invalidation, HTML entities, list wrapping, and Mermaid state diagrams | Done (2026-11-25) |
| **0.4.2** | Configurable page overlap (`--overlap`, default 2 rows) and full-window top-aligned layout | Done (2026-11-25) |
| **0.4.3** | Move renderer into `libtam-render.a` (`libtam` 0.13.0) so `tam-view` and `tam-knox` share one copy | Done (2026-11-26) |
| **0.4.4** | Suspend/resume, crash restore, clock, output loop, and locale setup through `libtam` | Done (2026-11-26) |
| **0.4.5** | `Ctrl+P` pauses viewer per keybinding standard; `Ctrl+Z` (Undo) does nothing in viewer | Done (2026-11-26) |
| **0.4.6** | `Ctrl+P` pauses through `tam_tty_job_stop` (`libtam` 0.14.1), including session leaders | Done (2026-11-26) |

### Phase PH05: Watch mode (0.4.2+) — [P05-watch-mode.md](plans/P05-watch-mode.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.4.2** | Watch named files by default in the interactive pager, keeping the tail visible when already at EOF | Done (2026-11-25) |

### Phase PH06: Test every key before the port (0.4.14–0.4.21) — [P06-tests-before-the-port.md](plans/P06-tests-before-the-port.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.4.14** | Setup: list of keys and options, shared test helpers, `make prove`, `make check-slice` | Done (2026-12-26) |
| **0.4.15** | VT01: links | Done (2026-12-26) |
| **0.4.16** | VT02: the help guide | Done (2026-12-26) |
| **0.4.17** | VT03: searching and marks | Done (2026-12-26) |
| **0.4.18** | VT04: several files | Done (2026-12-26) |
| **0.4.19** | VT05: moving and stopping | Done (2026-12-26) |
| **0.4.20** | VT06: options | Done (2026-12-26) |
| **0.4.21** | VT07: [independent test review](reviews/R2-key-and-option-tests.md) | Done (2026-12-27) |

### Phase PH07: Text and a window (0.4.26–0.5.0) — [P07-text-and-window.md](plans/P07-text-and-window.md)

| Version | Milestone | Status |
| --- | --- | --- |
| **0.4.26** | A core without a screen, and the text front end | Done (2026-12-30) |
| **0.5.0** | The window, `--gui`, `--tui` and the setting | Done in source (2026-12-30), waits for Fred's trial |
| **0.5.1** | Started from a menu it asks for a file, and it has a `.desktop` file | Done in source (2026-12-30), accepted by Fred |
| **0.5.2** | The standard window header, with a close X | Done (2026-12-30) |

## Shared terminal interface

0.4.22 uses the shared status line, help, commands, prompts, and mouse
controls from libtam 0.47.1. Open File returns to the same page after
`tam-open` exits. The [key migration](keys/keybindings.md) records the
changed shortcuts. 0.4.23 adopts the unified footer layout and passed the
terminal trial.

0.4.25 adds live reload of shared key files from Commands or
`tam-keys reload tam-view` while keeping the current page.

## PDF and Word text on the console

0.4.24 detects PDF and Word (`.docx`) files (named or piped), extracts
text as Markdown via `tam-glot`, and renders it through `libtam-render`
with ASCII console fallback. Image-only, empty, damaged, legacy `.doc`,
and missing-`tam-glot` cases report clear notices instead of raw binary
bytes. Automated CLI, PTY (`TERM=linux`), and sanitizer checks passed.

## How a milestone is done

A milestone is done when its acceptance checks in the phase plan pass and
Fred has tried the build. When a milestone lands, bump `VERSION`, update
the phase plan's status, and update this roadmap in the same change.
