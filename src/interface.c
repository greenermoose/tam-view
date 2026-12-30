#include "interface.h"

#include <string.h>

static const tam_tui_action_t commands[] = {
    {"guidance", "Guide", {"g", "Ctrl+G", "h"}, TAM_TUI_HINT},
    {"quit", "Quit", {"q", "Ctrl+Q"}, TAM_TUI_HINT},
    {"execute", "Commands", {"Ctrl+E"}, TAM_TUI_HINT},
    {"reload-keys", "Reload keys", {NULL}, 0},
    {"open", "Open File", {"Ctrl+O"}, TAM_TUI_MENU},
    {"cancel", "Cancel", {"Escape"}, 0},
    {"pause", "Pause", {"Ctrl+P"}, 0},
    {"copy", "Copy line", {"Ctrl+C"}, TAM_TUI_MENU},
    {"up", "Previous line", {"Up", "k"}, 0},
    {"down", "Next line", {"Down", "j"}, 0},
    {"page-up", "Previous page", {"PageUp", "b"}, 0},
    {"page-down", "Next page", {"PageDown", "Space"}, 0},
    {"half-page-up", "Half page up", {"u"}, 0},
    {"half-page-down", "Half page down", {"d"}, 0},
    {"link-back", "Back in link history", {"Left", "Backspace"}, TAM_TUI_MENU},
    {"follow-link", "Follow link", {"Enter", "Right", "o"}, TAM_TUI_MENU},
    {"next-link", "Next link", {"Tab"}, 0},
    {"previous-link", "Previous link", {"Shift+Tab"}, 0},
    {"scroll-left", "Scroll left", {"Shift+Left"}, 0},
    {"scroll-right", "Scroll right", {"Shift+Right"}, 0},
    {"first", "First line", {"Home", "<"}, 0},
    {"last", "Last page", {"End"}, 0},
    {"go-to-line", "Go to Line", {NULL}, TAM_TUI_MENU},
    {"find", "Find", {"Ctrl+F", "/"}, TAM_TUI_MENU},
    {"find-backward", "Find backward", {"?"}, TAM_TUI_MENU},
    {"find-next", "Repeat find", {"n"}, 0},
    {"find-prev", "Reverse find", {"N"}, 0},
    {"follow", "Follow growing input", {"F"}, 0},
    {"mark", "Set mark", {"m"}, 0},
    {"go-to-mark", "Go to mark", {"'"}, 0},
    {"files", "File list commands", {":"}, 0},
    {"chop", "Wrap or chop lines", {"S"}, 0},
    {"render", "Rendered or raw view", {"R"}, 0},
    {"color", "Toggle color", {"C"}, 0},
};

/* Only a window has these. */
static const tam_tui_action_t window_commands[] = {
    {"zoom-in", "Larger text", {"Ctrl+=", "Ctrl++"}, 0},
    {"zoom-out", "Smaller text", {"Ctrl+-"}, 0},
    {"zoom-reset", "Normal text size", {"Ctrl+0"}, 0},
};

tam_tui_actions_t *view_actions(char *err, size_t cap)
{
    tam_tui_actions_t *actions = tam_tui_actions_new("tam-view");
    if (!actions)
        return NULL;
    if (tam_tui_actions_add(actions, VIEW_CONTEXT, commands,
                            sizeof(commands) / sizeof(*commands)) < 0 ||
        tam_tui_actions_add(actions, VIEW_WINDOW_CONTEXT, window_commands,
                            sizeof(window_commands) / sizeof(*window_commands)) < 0)
        goto fail;
    if (tam_tui_actions_load(actions, true, NULL, err, cap) < 0) {
        char key[64];
        if (!tam_tui_actions_key(actions, VIEW_CONTEXT, "quit", key, sizeof key))
            goto fail;
    }
    return actions;

fail:
    tam_tui_actions_free(actions);
    return NULL;
}

bool view_action_key(const tam_tui_event_t *event, tam_key_event_t *key)
{
    if (event->type == TAM_TUI_EVENT_TEXT) {
        *key = event->key;
        return true;
    }
    if (event->type != TAM_TUI_EVENT_ACTION)
        return false;
    for (size_t i = 0; i < sizeof(commands) / sizeof(*commands); i++) {
        if (strcmp(event->action, commands[i].id) != 0)
            continue;
        for (size_t k = 0; k < TAM_TUI_KEYS_MAX && commands[i].keys[k]; k++) {
            tam_key_event_t binding;
            if (!tam_key_name_parse(commands[i].keys[k], &binding))
                continue;
            if (k == 0)
                *key = binding;
            if (event->key.type == binding.type && event->key.mods == binding.mods &&
                event->key.codepoint == binding.codepoint) {
                *key = event->key;
                return true;
            }
        }
        return commands[i].keys[0] != NULL;
    }
    return false;
}

static int write_binds(void *ctx, const char *bytes, size_t len)
{
    return fwrite(bytes, 1, len, ctx) == len ? 0 : -1;
}

int view_print_binds(FILE *out)
{
    char err[256] = "";
    tam_tui_actions_t *actions = view_actions(err, sizeof(err));
    if (err[0])
        fprintf(stderr, "tam-view: %s\n", err);
    if (!actions)
        return -1;
    int rc = tam_tui_actions_binds(actions, write_binds, out);
    tam_tui_actions_free(actions);
    return rc;
}
