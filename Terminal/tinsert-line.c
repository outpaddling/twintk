#include <stdio.h>
#include "twintk-term.h"

void twt_insert_line(twt_term_t * terminal)
{
    int curline = TWT_CUR_LINE(terminal), lastline = TWT_SCROLL_BOTTOM(terminal);

    /*
     * Update image 
     */
    twi_scroll_reverse(&terminal->image, curline, lastline);

    /*
     * Update screen 
     */
    if (terminal->insert_line != NULL)
    {
        twt_raw_print(terminal, terminal->insert_line);
        /*
         * if ( !terminal->back_color_erase )
         * twt_redraw_line(terminal,curline,0,TWT_COLS(terminal)-1);
         */
    } else
        twt_redraw_region(terminal, curline, 0, lastline, TWT_COLS(terminal) - 1);
}
