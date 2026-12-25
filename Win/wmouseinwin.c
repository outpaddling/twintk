#include "twintk.h"

int tw_wmouse_in_win(tw_win_t * win, tw_win_t * event_win, tw_event_t * event)
{
    int term_line = event->mouse_line + TW_WSCREEN_LINE(event_win),
        term_col = event->mouse_col + TW_WSCREEN_COL(event_win), in_win;

    in_win = (term_line >= TW_WSCREEN_LINE(win)) &&
        (term_line < TW_WSCREEN_LINE(win) + TW_WLINES(win)) &&
        (term_col >= TW_WSCREEN_COL(win)) &&
        (term_col < TW_WSCREEN_COL(win) + TW_WCOLS(win));
    return in_win;
}
