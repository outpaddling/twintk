#include "twintk.h"

void tw_wdel_line(tw_win_t * win)
{
    tw_iscroll_forward(&win->image, TW_WCUR_LINE(win), TW_WLINES(win) - 1);

    if (TW_WFULL_WIDTH_VIEW(win))
    {
	TW_WSYNC_COLORS(win);
	tw_wsync_modes(win);
	if (TW_WFULL_SCREEN_VIEW(win))
	{
	    tw_tdelete_line(win->terminal);
	} else
	{
	    int save_top, save_bottom, line, col;

	    save_top = TW_TSCROLL_TOP(win->terminal);
	    save_bottom = TW_TSCROLL_BOTTOM(win->terminal);
	    tw_tchange_scroll_region(win->terminal, TW_WSCREEN_CUR_LINE(win),
	        win->screen_line + TW_WLINES(win) - 1);
	    tw_tscroll_forward(win->terminal);
	    tw_tchange_scroll_region(win->terminal, save_top, save_bottom);
	    /*
	     * Make sure bottom line is cleared 
	     */
	    TW_WFIND_CURSOR(win, line, col);
	    tw_wmove_to(win, TW_WLINES(win) - 1, 0);
	    tw_wclear_eol(win);
	    tw_wmove_to(win, line, col);
	}
    } else
	tw_wredraw(win, TW_WCUR_LINE(win), 0, TW_WLINES(win) - 1,
            TW_WCOLS(win) - 1);
}
