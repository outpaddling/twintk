#include "twintk.h"

void
tw_wrestore(tw_win_t * win, int topline, int leftcol, int bottomline, int rightcol)
{
    int line, start_line, start_col, auto_scroll = TW_WAUTO_SCROLL(win);

    TW_WFIND_CURSOR(win, start_line, start_col);
    TW_WUNSET_AUTO_SCROLL(win);

    /*
     * restore all but bottom line on terminal 
     */
    for (line = topline; (line <= bottomline) &&
        (line + win->screen_line < TW_TLINES(win->terminal) - 1); ++line)
	tw_wrestore_line_leave_cursor(win, line, leftcol, rightcol);

    /*
     * restore all but last char on bottom of terminal to avoid scroll 
     */
    if (line == bottomline)
    {
	if (win->screen_col + TW_WCOLS(win) == TW_TCOLS(win->terminal))
	    tw_wrestore_line_leave_cursor(win, line, leftcol, rightcol - 1);
	else
	    tw_wrestore_line_leave_cursor(win, line, leftcol, rightcol);
    }
    tw_wmove_to(win, start_line, start_col);
    if (auto_scroll)
	TW_WSET_AUTO_SCROLL(win);
}
