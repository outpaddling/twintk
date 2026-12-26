#include <stdio.h>
#include <string.h>
#include "twintk-term.h"

void twt_delete_ch(twt_term_t * terminal)
{
    /*
     * Update screen image 
     */
    twi_delete_ch(&terminal->image);

    if ((terminal->delete_character != NULL) && (terminal->back_color_erase))
    {
        /*
         * Update screen 
         */
        twt_raw_print(terminal, terminal->delete_character);
    } else                      /* Brute force */
    {
        int line, col, ch;

        line = TWT_CUR_LINE(terminal);
        col = TWT_COLS(terminal) - 1;
        ch = TWI_CHAR(&terminal->image, line, col);
        --col;
        while ((TWI_CHAR(&terminal->image, line, col) == ch)
            && (col > TWT_CUR_COL(terminal)))
            --col;
        twt_redraw_region(terminal, TWT_CUR_LINE(terminal), TWT_CUR_COL(terminal),
            TWT_CUR_LINE(terminal), col + 1);
    }
}
