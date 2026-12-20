#include <stdio.h>
#include <string.h>
#include "twintk_term.h"

void tw_tdelete_ch(tw_term_t * terminal)
{
    /*
     * Update screen image 
     */
    tw_idelete_ch(&terminal->image);

    if ((terminal->delete_character != NULL) && (terminal->back_color_erase))
    {
        /*
         * Update screen 
         */
        tw_traw_print(terminal, terminal->delete_character);
    } else                      /* Brute force */
    {
        int line, col, ch;

        line = TW_TCUR_LINE(terminal);
        col = TW_TCOLS(terminal) - 1;
        ch = TW_ICHAR(&terminal->image, line, col);
        --col;
        while ((TW_ICHAR(&terminal->image, line, col) == ch)
            && (col > TW_TCUR_COL(terminal)))
            --col;
        tw_tredraw_region(terminal, TW_TCUR_LINE(terminal), TW_TCUR_COL(terminal),
            TW_TCUR_LINE(terminal), col + 1);
    }
}
