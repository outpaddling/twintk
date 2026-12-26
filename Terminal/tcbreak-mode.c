#include "twintk-term.h"

void twt_cbreak_mode(twt_term_t * terminal)
{
    terminal->tty_mode.c_cc[VMIN] = 1;
    terminal->tty_mode.c_cc[VTIME] = 0;
    twt_unset_tty(terminal, TWT_C_OFLAG, OPOST);
    twt_unset_tty(terminal, TWT_C_LFLAG, IEXTEN | ICANON | ECHO);
    twt_set_tty(terminal, TWT_C_LFLAG, ISIG);
    twt_unset_tty(terminal, TWT_C_IFLAG, IXON | IXOFF | ICRNL);
}
