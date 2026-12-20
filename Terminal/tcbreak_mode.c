#include "twintk_term.h"

void tw_tcbreak_mode(tw_term_t * terminal)
{
    terminal->tty_mode.c_cc[VMIN] = 1;
    terminal->tty_mode.c_cc[VTIME] = 0;
    tw_tunset_tty(terminal, TW_C_OFLAG, OPOST);
    tw_tunset_tty(terminal, TW_C_LFLAG, IEXTEN | ICANON | ECHO);
    tw_tset_tty(terminal, TW_C_LFLAG, ISIG);
    tw_tunset_tty(terminal, TW_C_IFLAG, IXON | IXOFF | ICRNL);
}
