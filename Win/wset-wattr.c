#include "twintk.h"

/*
 * Set default attributes for a window
 */

void
tww_set_attr(tww_win_t * win, int normal_mode, int normal_fg, int normal_bg,
    int highlight_mode, int highlight_fg, int highlight_bg)
{
    win->normal.mode = normal_mode;
    win->normal.foreground = normal_fg;
    win->normal.background = normal_bg;
    win->highlight.mode = highlight_mode;
    win->highlight.foreground = highlight_fg;
    win->highlight.background = highlight_bg;
}
