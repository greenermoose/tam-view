# B4: Up and Down scroll the whole window a page per key press

- **Status:** Verified
- **Severity:** medium
- **Affected versions:** 0.4.0 to 0.4.8
- **Fixed in:** 0.4.9
- **Reported:** 2026-11-30, Fred
- **Found by:** Fred, scrolling a Markdown file in tam-last

## What happens

In Markdown or HTML view, each Up or Down press makes the window jump:
the terminal scrolls a whole page and the new page lands in the same
place. Holding the key shows constant jitter, and every press adds a
copy of the page to the terminal's scrollback. Tab, search, help
scrolling and link history do the same.

## What should happen

The page is repainted in place, and the terminal does not scroll.

## Steps to reproduce

Open a Markdown file longer than the window with tam-view and press
Down. Before the fix, the output of one press holds a full page of line
feeds and no cursor-up sequence.

## Cause

Moving the attention line set `current.valid = false` to force a full
repaint. `paint()` reads an invalid frame as "nothing of ours is on
screen", so it printed a new frame below the old one instead of moving
the cursor up first. The same pattern was used at 29 sites. Each frame
also went out in about three writes per row without synchronized
output, so tam-last could show half-painted frames.

## Fix and verification

Those sites set `redraw` instead, which repaints in place. Only a
resize still starts a fresh frame. `paint()` now collects the frame
and writes it at once inside DEC 2026 synchronized output
(`tam_tty_frame_begin/end`). The PTY test `test_attention_in_place`
counts screen scrolls and synchronized frames; it fails on 0.4.8 and
passes on 0.4.9. Fred checked 0.4.9 (commit 0975808), installed in
~/.local/bin, on 2026-11-30: scrolling with Up and Down no longer jitters.
