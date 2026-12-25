#include <string.h>
#include "twintk.h"

void tw_wdel_ch(tw_win_t * win)
{
    /*
     * Update screen image 
     */
    tw_idelete_ch(&win->image);

    /*
     * Update physical screen 
     */
    TW_WSYNC_COLORS(win);
    tw_wsync_modes(win);

    if (TW_WFULL_WIDTH_VIEW(win))
    {
	TW_WSYNC_CURSOR(win);
	tw_tdelete_ch(win->terminal);
    } else
	tw_wredraw_line(win, TW_WCUR_LINE(win), TW_WCUR_COL(win),
            TW_WCOLS(win) - 1);
}
