# P07: Text and a window

**Status:** Done in source (0.5.1). Waits for Fred's trial.

**Goal:** `tam-view` shows a file as text in a terminal or in a window of its
own, from one command and with the same keys (Tamlinux D368).

## How it is built

- `src/core.c` is the viewer without a screen: open files and watching, what is
  rendered, the place, links, marks, search, and what each key does.
- `src/pager.c` is the text front end, drawn with `libtam-tui`.
- `src/window.c` is the window, drawn with `tam-atom`. It lays rows out in its
  own fonts and gives them to the core through `struct view_layout`
  (`include/core.h`).
- `src/interface.c` has the one table of actions and keys, for both.
- `libtam`'s `tam_ui` chooses between them: `--tui` or `--gui`, then where the
  command runs, then `~/.config/tamlinux/interface.ini`.

## Versions

| Version | Work | Status |
| --- | --- | --- |
| **0.4.26** | Split the core from the text front end. Nothing changes for the reader. | Done (2026-12-30) |
| **0.5.0** | The window: rendered Markdown and HTML in proportional fonts, everything else in a fixed-width font, with search, links, marks, selection and watching. `--gui`, `--tui` and the setting. | Done in source (2026-12-30) |

## Acceptance

- The core links with neither `libtam-tui` nor `tam-atom`; `tests/test-core.c`
  is built that way.
- 0.4.26: the PTY, key and CLI tests pass unedited, and `make prove` still
  catches every break.
- 0.5.0: the same actions give the same place in both. A window opens only
  where the rules allow it, and text is used when it cannot open.
- Fred tries both.

## Dependencies

0.5.1 needs `libtam` 0.61.1 and `tam-atom` 0.6.33 for its document view. Neither adds a
runtime library.

## Limits

- PDF and Word files open as text in the window too. On the desktop, PDFs open
  in `tam-taos`.
- Tables and diagrams stay in a fixed-width font.
- The last page in a window is always full. In a terminal it can end short.
- Without a file, `--gui` and `--tui` ask for one, because menus start it that
  way. The file opens in that same window or terminal.
- Open File starts the other program and leaves the window as it is. A
  terminal waits for that program to end.
