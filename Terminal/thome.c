#include "twintk-term.h"

void tw_thome(tw_term_t * terminal)
{
    if (terminal->cursor_home != NULL)
    {
        tw_traw_print(terminal, terminal->cursor_home);
        TW_IHOME(&terminal->image);
    } else
        tw_tmove_to(terminal, 0, 0);
}
