#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include "twintk-term.h"

int tw_tgetc(tw_term_t * terminal)
{
    int ch;
    char buff[2];

    TW_TFLUSH_OUT(terminal);
    read(fileno(terminal->fpin), buff, 1);
    ch = *buff;
    if (isascii(ch) && isprint(ch) && (terminal->tty_mode.c_lflag & ECHO))
    {
        tw_iputc(&terminal->image, ch);
        TW_TFLUSH_OUT(terminal);
    }
    return (ch);
}
