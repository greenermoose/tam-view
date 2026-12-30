#ifndef VIEW_INTERFACE_H
#define VIEW_INTERFACE_H

#include <stdio.h>
#include <tam_tui.h>

#define VIEW_CONTEXT "pager"
#define VIEW_WINDOW_CONTEXT "window" /* what a window has besides */

tam_tui_actions_t *view_actions(char *err, size_t cap);
bool view_action_key(const tam_tui_event_t *event, tam_key_event_t *key);
int view_print_binds(FILE *out);

#endif
