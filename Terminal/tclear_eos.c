#include <stdio.h>
#include "twintk_term.h"

void tw_tclear_eos(tw_term_t * terminal)
{
    int l, start_line, start_col;

    /*
     * Use terminal magic sequence if possible 
     */
    if ((terminal->clr_eos != NULL) && (terminal->back_color_erase ||
            !TW_TCOLOR_TERM(terminal)))
        /*
         * || (TW_TCUR_BACKGROUND(terminal) == TW_BLACK)) )
         */
    {
        /*
         * Clear physical screen to eos 
         */
        tw_traw_print(terminal, terminal->clr_eos);

        /*
         * Clear image to eos 
         */
        tw_iclear_eos(&terminal->image);
    } else                      /* Brute force method */
    {
        TW_TFIND_CURSOR(terminal, start_line, start_col);
        tw_tclear_eol(terminal);
        for (l = TW_TCUR_LINE(terminal) + 1; l < terminal->lines; ++l)
        {
            tw_tmove_to(terminal, l, 0);
            tw_tclear_eol(terminal);
        }
        tw_tmove_to(terminal, start_line, start_col);
    }
}
