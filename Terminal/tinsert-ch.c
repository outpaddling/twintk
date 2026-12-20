#include <stdio.h>
#include <string.h>
#include "twintk-term.h"

void tw_tinsert_ch(tw_term_t * terminal, int ch)
{
    /*
     * Update screen image 
     */
    tw_iinsert_ch(&terminal->image, ch);

    /*
     * Update physical screen 
     */
    if (terminal->insert_character != NULL)
    {
        tw_traw_print(terminal, terminal->insert_character);
        putc(ch, terminal->fpout);
    } else if (terminal->enter_insert_mode != NULL)
    {
        if (!TW_TINSERT_MODE_ON(terminal))
            tw_traw_print(terminal, terminal->enter_insert_mode);
        putc(ch, terminal->fpout);
        if (!TW_TINSERT_MODE_ON(terminal))
            tw_traw_print(terminal, terminal->exit_insert_mode);
    } else
    {
        int line, lastcol, c;

        line = TW_TCUR_LINE(terminal);
        lastcol = TW_TCOLS(terminal) - 2;
        c = TW_ICHAR(&terminal->image, line, lastcol + 1);
        while ((TW_ICHAR(&terminal->image, line, lastcol) == c) && (lastcol > 0))
            --lastcol;
        tw_tredraw_line(terminal, TW_TCUR_LINE(terminal), TW_TCUR_COL(terminal) - 1,
            lastcol);
    }
}
