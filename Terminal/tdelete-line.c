#include <stdio.h>
#include "twintk-term.h"

void tw_tdelete_line(tw_term_t * terminal)
{
    int curline = TW_TCUR_LINE(terminal), lastline = TW_TSCROLL_BOTTOM(terminal);

    /*
     * Update image 
     */
    tw_iscroll_forward(&terminal->image, curline, lastline);

    /*
     * Update screen 
     */
    if (terminal->delete_line != NULL)
        tw_traw_print(terminal, terminal->delete_line);
    else
        tw_tredraw_region(terminal, curline, 0, lastline, TW_TCOLS(terminal) - 1);
}
