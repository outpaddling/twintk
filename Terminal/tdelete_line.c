#include <stdio.h>
#include "twintk_term.h"

void tdelete_line(term_t * terminal)
{
    int curline = TCUR_LINE(terminal), lastline = TSCROLL_BOTTOM(terminal);

    /*
     * Update image 
     */
    tw_iscroll_forward(&terminal->image, curline, lastline);

    /*
     * Update screen 
     */
    if (terminal->delete_line != NULL)
        raw_print(terminal, terminal->delete_line);
    else
        tredraw(terminal, curline, 0, lastline, TCOLS(terminal) - 1);
}
