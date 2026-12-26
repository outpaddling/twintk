#include "twintk-term.h"

void twt_home(twt_term_t * terminal)
{
    if (terminal->cursor_home != NULL)
    {
        twt_raw_print(terminal, terminal->cursor_home);
        TWI_HOME(&terminal->image);
    } else
        twt_move_to(terminal, 0, 0);
}
