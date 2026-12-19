#include "twintk_term.h"

void tcbreak_mode(term_t * terminal)
{
    terminal->tty_mode.c_cc[VMIN] = 1;
    terminal->tty_mode.c_cc[VTIME] = 0;
    tunset_tty(terminal, TW_C_OFLAG, OPOST);
    tunset_tty(terminal, TW_C_LFLAG, IEXTEN | ICANON | ECHO);
    tset_tty(terminal, TW_C_LFLAG, ISIG);
    tunset_tty(terminal, TW_C_IFLAG, IXON | IXOFF | ICRNL);
}
