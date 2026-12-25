#include "twintk.h"

void tw_wclear_to_eow(tw_win_t * win)
{
    int l, start_line, start_col;

    TW_WFIND_CURSOR(win, start_line, start_col);

    /*
     * If window bottom is screen bottom 
     */
    if (TW_WBOTTOM_OF_SCREEN(win) && TW_WFULL_WIDTH_VIEW(win))
    {
	tw_iclear_eos(&win->image);
	tw_tclear_eos(win->terminal);
    } else
    {
	/*
	 * Clear from cursor to eol 
	 */
	tw_wclear_eol(win);

	/*
	 * Clear remaining lines 
	 */
	for (l = TW_WCUR_LINE(win) + 1; l < TW_WVIEW_LINES(win); ++l)
	{
	    tw_wmove_to(win, l, 0);
	    tw_wclear_eol(win);
	}
    }
    tw_wmove_to(win, start_line, start_col);
}
