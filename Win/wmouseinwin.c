#include "twintk.h"

int tww_mouse_in_win(tww_win_t * win, tww_win_t * event_win, twt_event_t * event)
{
    int term_line = event->mouse_line + TWW_SCREEN_LINE(event_win),
        term_col = event->mouse_col + TWW_SCREEN_COL(event_win), in_win;

    in_win = (term_line >= TWW_SCREEN_LINE(win)) &&
        (term_line < TWW_SCREEN_LINE(win) + TWW_LINES(win)) &&
        (term_col >= TWW_SCREEN_COL(win)) &&
        (term_col < TWW_SCREEN_COL(win) + TWW_COLS(win));
    return in_win;
}
