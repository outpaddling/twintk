#include <stdio.h>
#include "twintk-term.h"

void twt_delete_line(twt_term_t * terminal)
{
    int curline = TWT_CUR_LINE(terminal), lastline = TWT_SCROLL_BOTTOM(terminal);

    /*
     * Update image 
     */
    twi_scroll_forward(&terminal->image, curline, lastline);

    /*
     * Update screen 
     */
    if (terminal->delete_line != NULL)
        twt_raw_print(terminal, terminal->delete_line);
    else
        twt_redraw_region(terminal, curline, 0, lastline, TWT_COLS(terminal) - 1);
}
