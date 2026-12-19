#include <stdio.h>
#include "twintk_term.h"

void tclear_eol(term_t * terminal)
{
    /*
     * Clear image to eol 
     */
    tw_iclear_eol(&terminal->image);

    /*
     * Use terminal magic sequence if possible 
     */
    if ((terminal->clr_eol != NULL) && (!TCOLOR_TERM(terminal) ||
            terminal->back_color_erase))
        /*
         * || (TCUR_BACKGROUND(terminal) == TW_BLACK)) )
         */
    {
        raw_print(terminal, terminal->clr_eol);
    } else                      /* Brute force method */
    {
        tredraw_line(terminal, TCUR_LINE(terminal), TCUR_COL(terminal),
            TCOLS(terminal) - 1);
    }
}
