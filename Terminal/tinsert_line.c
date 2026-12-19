#include <stdio.h>
#include "twintk_term.h"

void tinsert_line(term_t * terminal)
{
    int curline = TCUR_LINE(terminal), lastline = TSCROLL_BOTTOM(terminal);

    /*
     * Update image 
     */
    tw_iscroll_reverse(&terminal->image, curline, lastline);

    /*
     * Update screen 
     */
    if (terminal->insert_line != NULL)
    {
        raw_print(terminal, terminal->insert_line);
        /*
         * if ( !terminal->back_color_erase )
         * tredraw_line(terminal,curline,0,TCOLS(terminal)-1);
         */
    } else
        tredraw(terminal, curline, 0, lastline, TCOLS(terminal) - 1);
}
