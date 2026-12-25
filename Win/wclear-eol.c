#include <stdio.h>
#include <string.h>
#include "twintk.h"

void tw_wclear_eol(tw_win_t * win)
{
    /*
     * Clear buffer to eol 
     */
    tw_iclear_eol(&win->image);

    /*
     * Clear to end of screen line 
     */
    TW_WSYNC_COLORS(win);
    tw_wsync_modes(win);
    TW_WSYNC_CURSOR(win);

    if ((TW_WFULL_WIDTH_VIEW(win)) && (TW_TCAN_CLEAR_TO_EOL(win->terminal)))
    {
        /*
         * Clear terminal to eol 
         */
        tw_tclear_eol(win->terminal);
    } else
    {
        tw_wredraw_line(win, TW_WCUR_LINE(win), TW_WCUR_COL(win),
            TW_WCOLS(win) - 1);
    }
}
