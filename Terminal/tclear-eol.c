#include <stdio.h>
#include "twintk-term.h"

void twt_clear_eol(twt_term_t * terminal)
{
    /*
     * Clear image to eol 
     */
    twi_clear_eol(&terminal->image);

    /*
     * Use terminal magic sequence if possible 
     */
    if ((terminal->clr_eol != NULL) && (!TWT_COLOR_TERM(terminal) ||
            terminal->back_color_erase))
        /*
         * || (TWT_CUR_BACKGROUND(terminal) == TWC_BLACK)) )
         */
    {
        twt_raw_print(terminal, terminal->clr_eol);
    } else                      /* Brute force method */
    {
        twt_redraw_line(terminal, TWT_CUR_LINE(terminal), TWT_CUR_COL(terminal),
            TWT_COLS(terminal) - 1);
    }
}
