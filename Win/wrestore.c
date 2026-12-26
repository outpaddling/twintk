#include "twintk.h"

void
tww_restore(tww_win_t * win, int topline, int leftcol, int bottomline, int rightcol)
{
    int line, start_line, start_col, auto_scroll = TWW_AUTO_SCROLL(win);

    TWW_FIND_CURSOR(win, start_line, start_col);
    TWW_UNSET_AUTO_SCROLL(win);

    /*
     * restore all but bottom line on terminal 
     */
    for (line = topline; (line <= bottomline) &&
        (line + win->screen_line < TWT_LINES(win->terminal) - 1); ++line)
	tww_restore_line_leave_cursor(win, line, leftcol, rightcol);

    /*
     * restore all but last char on bottom of terminal to avoid scroll 
     */
    if (line == bottomline)
    {
	if (win->screen_col + TWW_COLS(win) == TWT_COLS(win->terminal))
	    tww_restore_line_leave_cursor(win, line, leftcol, rightcol - 1);
	else
	    tww_restore_line_leave_cursor(win, line, leftcol, rightcol);
    }
    tww_move_to(win, start_line, start_col);
    if (auto_scroll)
	TWW_SET_AUTO_SCROLL(win);
}
