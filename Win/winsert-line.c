#include "twintk.h"

void tw_winsert_line(tw_win_t * win)
{
    int line, col;

    tw_iscroll_reverse(&win->image, TW_WCUR_LINE(win), TW_WLINES(win) - 1);

    TW_WSYNC_COLORS(win);
    tw_wsync_modes(win);
    if (TW_WFULL_WIDTH_VIEW(win))
    {
	TW_TFIND_CURSOR(win->terminal, line, col);
	if (TW_WFULL_SCREEN_VIEW(win))
	{
	    tw_tinsert_line(win->terminal);
	} else
	{
	    int save_top, save_bottom;

	    save_top = TW_TSCROLL_TOP(win->terminal);
	    save_bottom = TW_TSCROLL_BOTTOM(win->terminal);
	    tw_tchange_scroll_region(win->terminal, TW_WSCREEN_CUR_LINE(win),
	        TW_WSCREEN_LINE(win) + TW_WLINES(win) - 1);
	    tw_tscroll_reverse(win->terminal);
	    tw_tchange_scroll_region(win->terminal, save_top, save_bottom);
	}
	tw_tmove_to(win->terminal, line, col);
    } else
	tw_wredraw(win, TW_WCUR_LINE(win), 0, TW_WLINES(win) - 1,
            TW_WCOLS(win) - 1);
}
