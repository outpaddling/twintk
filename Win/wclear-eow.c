#include "twintk.h"

void tww_clear_to_eow(tww_win_t * win)
{
    int l, start_line, start_col;

    TWW_FIND_CURSOR(win, start_line, start_col);

    /*
     * If window bottom is screen bottom 
     */
    if (TWW_BOTTOM_OF_SCREEN(win) && TWW_FULL_WIDTH_VIEW(win))
    {
	twi_clear_eos(&win->image);
	twt_clear_eos(win->terminal);
    } else
    {
	/*
	 * Clear from cursor to eol 
	 */
	tww_clear_eol(win);

	/*
	 * Clear remaining lines 
	 */
	for (l = TWW_CUR_LINE(win) + 1; l < TWW_VIEW_LINES(win); ++l)
	{
	    tww_move_to(win, l, 0);
	    tww_clear_eol(win);
	}
    }
    tww_move_to(win, start_line, start_col);
}
