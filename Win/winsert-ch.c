#include <string.h>
#include "twintk.h"

void tww_insertc(tww_win_t * win, int ch)
{
    /*
     * Update screen image 
     */
    twi_insert_ch(&win->image, ch);

    /*
     * Update physical screen 
     */
    TWW_SYNC_COLORS(win);
    tww_sync_modes(win);

    if (TWW_FULL_WIDTH_VIEW(win))
	twt_insert_ch(win->terminal, ch);
    else
	tww_redraw_line(win, TWW_CUR_LINE(win), TWW_CUR_COL(win) - 1,
            TWW_COLS(win) - 1);
}
