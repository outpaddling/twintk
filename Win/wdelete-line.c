#include "twintk.h"

void tww_del_line(tww_win_t * win)
{
    twi_scroll_forward(&win->image, TWW_CUR_LINE(win), TWW_LINES(win) - 1);

    if (TWW_FULL_WIDTH_VIEW(win))
    {
	TWW_SYNC_COLORS(win);
	tww_sync_modes(win);
	if (TWW_FULL_SCREEN_VIEW(win))
	{
	    twt_delete_line(win->terminal);
	} else
	{
	    int save_top, save_bottom, line, col;

	    save_top = TWT_SCROLL_TOP(win->terminal);
	    save_bottom = TWT_SCROLL_BOTTOM(win->terminal);
	    twt_change_scroll_region(win->terminal, TWW_SCREEN_CUR_LINE(win),
	        win->screen_line + TWW_LINES(win) - 1);
	    twt_scroll_forward(win->terminal);
	    twt_change_scroll_region(win->terminal, save_top, save_bottom);
	    /*
	     * Make sure bottom line is cleared 
	     */
	    TWW_FIND_CURSOR(win, line, col);
	    tww_move_to(win, TWW_LINES(win) - 1, 0);
	    tww_clear_eol(win);
	    tww_move_to(win, line, col);
	}
    } else
	tww_redraw(win, TWW_CUR_LINE(win), 0, TWW_LINES(win) - 1,
            TWW_COLS(win) - 1);
}
