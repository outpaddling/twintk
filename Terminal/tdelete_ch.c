#include <stdio.h>
#include <string.h>
#include "twintk_term.h"

void tdelete_ch(term_t * terminal)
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
        raw_print(terminal, terminal->delete_character);
    } else                      /* Brute force */
    {
        int line, col, ch;

        line = TCUR_LINE(terminal);
        col = TCOLS(terminal) - 1;
        ch = TW_ICHAR(&terminal->image, line, col);
        --col;
        while ((TW_ICHAR(&terminal->image, line, col) == ch)
            && (col > TCUR_COL(terminal)))
            --col;
        tredraw(terminal, TCUR_LINE(terminal), TCUR_COL(terminal),
            TCUR_LINE(terminal), col + 1);
    }
}
