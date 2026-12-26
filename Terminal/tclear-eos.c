#include <stdio.h>
#include "twintk-term.h"

void twt_clear_eos(twt_term_t * terminal)
{
    int l, start_line, start_col;

    /*
     * Use terminal magic sequence if possible 
     */
    if ((terminal->clr_eos != NULL) && (terminal->back_color_erase ||
            !TWT_COLOR_TERM(terminal)))
        /*
         * || (TWT_CUR_BACKGROUND(terminal) == TWC_BLACK)) )
         */
    {
        /*
         * Clear physical screen to eos 
         */
        twt_raw_print(terminal, terminal->clr_eos);

        /*
         * Clear image to eos 
         */
        twi_clear_eos(&terminal->image);
    } else                      /* Brute force method */
    {
        TWT_FIND_CURSOR(terminal, start_line, start_col);
        twt_clear_eol(terminal);
        for (l = TWT_CUR_LINE(terminal) + 1; l < terminal->lines; ++l)
        {
            twt_move_to(terminal, l, 0);
            twt_clear_eol(terminal);
        }
        twt_move_to(terminal, start_line, start_col);
    }
}
