#include <stdio.h>
#include <ctype.h>
#include "twintk_term.h"

int tw_tgetseq(tw_term_t * terminal, char seq[], size_t max_len)
{
    int ch, code;

    *seq = '\0';
    TW_TFLUSH_OUT(terminal);
    ch = tw_tgetc(terminal);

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
            tw_iputc(&terminal->image, ch);
            TW_TFLUSH_OUT(terminal);
        }
    } else                      /* Check for terminfo sequence in keymap table:
                                 * DG200 and viewpoint use \n in wierd ways */
    {
        code = tw_st_get_seq(terminal->keymap, ch, terminal->fpin, seq, max_len);
        if ((code != TW_SEQ_TOO_LONG) && (code != TW_UNDEFINED_KEY))
            ch = code;
    }
    return (ch);
}
