#include <stdio.h>
#include <string.h>
#include "twintk-term.h"

void twt_insert_ch(twt_term_t * terminal, int ch)
{
    /*
     * Update screen image 
     */
    twi_insert_ch(&terminal->image, ch);

    /*
     * Update physical screen 
     */
    if (terminal->insert_character != NULL)
    {
        twt_raw_print(terminal, terminal->insert_character);
        putc(ch, terminal->fpout);
    } else if (terminal->enter_insert_mode != NULL)
    {
        if (!TWT_INSERT_MODE_ON(terminal))
            twt_raw_print(terminal, terminal->enter_insert_mode);
        putc(ch, terminal->fpout);
        if (!TWT_INSERT_MODE_ON(terminal))
            twt_raw_print(terminal, terminal->exit_insert_mode);
    } else
    {
        int line, lastcol, c;

        line = TWT_CUR_LINE(terminal);
        lastcol = TWT_COLS(terminal) - 2;
        c = TWI_CHAR(&terminal->image, line, lastcol + 1);
        while ((TWI_CHAR(&terminal->image, line, lastcol) == c) && (lastcol > 0))
            --lastcol;
        twt_redraw_line(terminal, TWT_CUR_LINE(terminal), TWT_CUR_COL(terminal) - 1,
            lastcol);
    }
}
