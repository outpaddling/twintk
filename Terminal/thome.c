#include "twintk_term.h"

void thome(term_t * terminal)
{
    if (terminal->cursor_home != NULL)
    {
        raw_print(terminal, terminal->cursor_home);
        IHOME(&terminal->image);
    } else
        tmove_to(terminal, 0, 0);
}
