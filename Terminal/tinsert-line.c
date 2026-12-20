#include <stdio.h>
#include "twintk-term.h"

void tw_tinsert_line(tw_term_t * terminal)
{
    int curline = TW_TCUR_LINE(terminal), lastline = TW_TSCROLL_BOTTOM(terminal);

    /*
     * Update image 
     */
    tw_iscroll_reverse(&terminal->image, curline, lastline);

    /*
     * Update screen 
     */
    if (terminal->insert_line != NULL)
    {
        tw_traw_print(terminal, terminal->insert_line);
        /*
         * if ( !terminal->back_color_erase )
         * tw_tredraw_line(terminal,curline,0,TW_TCOLS(terminal)-1);
         */
    } else
        tw_tredraw_region(terminal, curline, 0, lastline, TW_TCOLS(terminal) - 1);
}
