#include <string.h>
#include "twintk.h"

void tww_del_ch(tww_win_t * win)
{
    /*
     * Update screen image 
     */
    twi_delete_ch(&win->image);

    /*
     * Update physical screen 
     */
    TWW_SYNC_COLORS(win);
    tww_sync_modes(win);

    if (TWW_FULL_WIDTH_VIEW(win))
    {
	TWW_SYNC_CURSOR(win);
	twt_delete_ch(win->terminal);
    } else
	tww_redraw_line(win, TWW_CUR_LINE(win), TWW_CUR_COL(win),
            TWW_COLS(win) - 1);
}
