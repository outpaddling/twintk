#include <stdio.h>
#include <ctype.h>
#include "twintk-term.h"

int twt_getseq(twt_term_t * terminal, char seq[], size_t max_len)
{
    int ch, code;

    *seq = '\0';
    TWT_FLUSH_OUT(terminal);
    ch = twt_getc(terminal);

    /*
     * Return printable characters as is 
     */
    /*
     * isprint() is unreliable on some systems, so check range 
     */
    if ((ch > 0) && (ch < 128) && isprint(ch))
    {
        if (terminal->tty_mode.c_lflag & ECHO)
        {
            twi_putc(&terminal->image, ch);
            TWT_FLUSH_OUT(terminal);
        }
    } else                      /* Check for terminfo sequence in keymap table:
                                 * DG200 and viewpoint use \n in wierd ways */
    {
        code = twt_st_get_seq(terminal->keymap, ch, terminal->fpin, seq, max_len);
        if ((code != TWT_SEQ_TOO_LONG) && (code != TWT_UNDEFINED_KEY))
            ch = code;
    }
    return (ch);
}
