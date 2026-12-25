#include <string.h>
#include "twintk.h"

void tw_winsertc(tw_win_t * win, int ch)
{
    /*
     * Update screen image 
     */
    tw_iinsert_ch(&win->image, ch);

    /*
     * Update physical screen 
     */
    TW_WSYNC_COLORS(win);
    tw_wsync_modes(win);

    if (TW_WFULL_WIDTH_VIEW(win))
	tw_tinsert_ch(win->terminal, ch);
    else
	tw_wredraw_line(win, TW_WCUR_LINE(win), TW_WCUR_COL(win) - 1,
            TW_WCOLS(win) - 1);
}
