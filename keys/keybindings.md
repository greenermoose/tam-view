# tam-view keys

The [Tamlinux keybinding standard](https://github.com/greenermoose/tam-idol/blob/dev/keys/keybindings.md)
defines the shared keys. The action context is `tam-view.pager`.
Run `tam-view --binds` to print the effective bindings.

| Keys | Action |
| --- | --- |
| `g`, `Ctrl+G`, `h` | Help while reading |
| `Ctrl+G` | Help over a prompt or menu |
| `Ctrl+E` | Commands, with a filter |
| `Ctrl+O` | Open File through `tam-open` |
| `Ctrl+F`, `/`, `?` | Search forward or backward with a regular expression |
| `n`, `N` | Repeat or reverse the search |
| `Escape` | Cancel the overlay, search, or follow |
| `Ctrl+C` | Copy the current document line through the terminal, or copy within the prompt |
| `Ctrl+P` | Pause while reading |
| `q`, `Ctrl+Q` | Quit while reading, leaving the page visible |
| `Home`, `End` | First line or last page |
| Commands → Go to Line | Jump to a numbered line |
| `Tab`, `Shift+Tab`, `Enter` | Choose and follow a document link |
| `Left`, `Backspace` | Back in document link history |

In a window the same keys work, and these besides (context
`tam-view.window`):

| Keys | Action |
| --- | --- |
| `Ctrl+=`, `Ctrl++` | Larger text |
| `Ctrl+-` | Smaller text |
| `Ctrl+0` | Normal text size |
| `Ctrl+A` | Select everything |
| `Ctrl+C` | Copy the selection, or the current line when nothing is selected |
| `Escape` | Drop the selection |

There `g` and `Ctrl+E` open the same list, and `Ctrl+P` does nothing.

The other pager keys are listed in the [README](../README).

## Your own keys

Put bindings in `~/.config/tamlinux/keys/tam-view.keys`. For example:

```text
include standard
bind tam-view F6 reload-keys
```

The last definition of a key wins. Use **Reload keys** in `Ctrl+E` or
run `tam-keys reload tam-view` to apply changes while reading. The viewer
keeps your place. A key file error leaves the previous keys in effect.

## Migration in 0.4.22

| Old key | Use |
| --- | --- |
| `Ng` | Choose **Go to Line** in Commands and enter the number. `g` opens the guide even after a count. |
| `1g`, `G` | `Home`, `End` |
| `Ctrl+C` to cancel a search, follow, mark, file shortcut, or prompt | `Escape` |
| `Ctrl+C` or `h` to close help | `g`, `Ctrl+G`, or `Escape`. `h` still opens help from the pager. |
| `j`, `k`, `Space`, `b` in help | Arrows and page keys |
| `Enter` in help to scroll | `Down`. `Enter` closes help. |
| `q` in help to quit the pager | Press `q` to close help, then `q` to quit. |

The old bindings in the table are retired at 0.4.22. Document links keep
heading targets and Back. Open File is a separate command for a new path.
