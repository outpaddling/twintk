#include <stdio.h>
#include "twintk_term.h"

void tclear_eos(term_t * terminal)
{
    int l, start_line, start_col;

    /*
     * Use terminal magic sequence if possible 
     */
    if ((terminal->clr_eos != NULL) && (terminal->back_color_erase ||
            !TCOLOR_TERM(terminal)))
        /*
         * || (TCUR_BACKGROUND(terminal) == TW_BLACK)) )
         */
    {
        /*
         * Clear physical screen to eos 
         */
        raw_print(terminal, terminal->clr_eos);

        /*
         * Clear image to eos 
         */
        tw_iclear_eos(&terminal->image);
    } else                      /* Brute force method */
    {
        TFIND_CURSOR(terminal, start_line, start_col);
        tclear_eol(terminal);
        for (l = TCUR_LINE(terminal) + 1; l < terminal->lines; ++l)
        {
            tmove_to(terminal, l, 0);
            tclear_eol(terminal);
        }
        tmove_to(terminal, start_line, start_col);
    }
}
