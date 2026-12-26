#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include "twintk-term.h"

int twt_getc(twt_term_t * terminal)
{
    int ch;
    char buff[2];

    TWT_FLUSH_OUT(terminal);
    read(fileno(terminal->fpin), buff, 1);
    ch = *buff;
    if (isascii(ch) && isprint(ch) && (terminal->tty_mode.c_lflag & ECHO))
    {
        twi_putc(&terminal->image, ch);
        TWT_FLUSH_OUT(terminal);
    }
    return (ch);
}
