#include "twintk.h"

void tww_insert_line(tww_win_t * win)
{
    int line, col;

    twi_scroll_reverse(&win->image, TWW_CUR_LINE(win), TWW_LINES(win) - 1);

    TWW_SYNC_COLORS(win);
    tww_sync_modes(win);
    if (TWW_FULL_WIDTH_VIEW(win))
    {
	TWT_FIND_CURSOR(win->terminal, line, col);
	if (TWW_FULL_SCREEN_VIEW(win))
	{
	    twt_insert_line(win->terminal);
	} else
	{
	    int save_top, save_bottom;

	    save_top = TWT_SCROLL_TOP(win->terminal);
	    save_bottom = TWT_SCROLL_BOTTOM(win->terminal);
	    twt_change_scroll_region(win->terminal, TWW_SCREEN_CUR_LINE(win),
	        TWW_SCREEN_LINE(win) + TWW_LINES(win) - 1);
	    twt_scroll_reverse(win->terminal);
	    twt_change_scroll_region(win->terminal, save_top, save_bottom);
	}
	twt_move_to(win->terminal, line, col);
    } else
	tww_redraw(win, TWW_CUR_LINE(win), 0, TWW_LINES(win) - 1,
            TWW_COLS(win) - 1);
}
