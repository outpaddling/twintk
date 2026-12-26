#include <stdio.h>
#include <string.h>
#include "twintk.h"

void tww_clear_eol(tww_win_t * win)
{
    /*
     * Clear buffer to eol 
     */
    twi_clear_eol(&win->image);

    /*
     * Clear to end of screen line 
     */
    TWW_SYNC_COLORS(win);
    tww_sync_modes(win);
    TWW_SYNC_CURSOR(win);

    if ((TWW_FULL_WIDTH_VIEW(win)) && (TWT_CAN_CLEAR_TO_EOL(win->terminal)))
    {
        /*
         * Clear terminal to eol 
         */
        twt_clear_eol(win->terminal);
    } else
    {
        tww_redraw_line(win, TWW_CUR_LINE(win), TWW_CUR_COL(win),
            TWW_COLS(win) - 1);
    }
}
