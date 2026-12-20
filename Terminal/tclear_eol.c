#include <stdio.h>
#include "twintk_term.h"

void tw_tclear_eol(tw_term_t * terminal)
{
    /*
     * Clear image to eol 
     */
    tw_iclear_eol(&terminal->image);

    /*
     * Use terminal magic sequence if possible 
     */
    if ((terminal->clr_eol != NULL) && (!TW_TCOLOR_TERM(terminal) ||
            terminal->back_color_erase))
        /*
         * || (TW_TCUR_BACKGROUND(terminal) == TW_BLACK)) )
         */
    {
        tw_traw_print(terminal, terminal->clr_eol);
    } else                      /* Brute force method */
    {
        tw_tredraw_line(terminal, TW_TCUR_LINE(terminal), TW_TCUR_COL(terminal),
            TW_TCOLS(terminal) - 1);
    }
}
