#include <stdio.h>
#include <string.h>
#include "twintk_term.h"

void tinsert_ch(term_t * terminal, int ch)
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
        raw_print(terminal, terminal->insert_character);
        putc(ch, terminal->fpout);
    } else if (terminal->enter_insert_mode != NULL)
    {
        if (!TINSERT_MODE_ON(terminal))
            raw_print(terminal, terminal->enter_insert_mode);
        putc(ch, terminal->fpout);
        if (!TINSERT_MODE_ON(terminal))
            raw_print(terminal, terminal->exit_insert_mode);
    } else
    {
        int line, lastcol, c;

        line = TCUR_LINE(terminal);
        lastcol = TCOLS(terminal) - 2;
        c = TW_ICHAR(&terminal->image, line, lastcol + 1);
        while ((TW_ICHAR(&terminal->image, line, lastcol) == c) && (lastcol > 0))
            --lastcol;
        tredraw_line(terminal, TCUR_LINE(terminal), TCUR_COL(terminal) - 1,
            lastcol);
    }
}
