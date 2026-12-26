#include <stdlib.h>
#include <string.h>
//#include <xtend.h>
#include "twintk-term.h"

void twt_add_key_mouse(twt_term_t * terminal)
{
    if (((terminal->key_mouse == NULL) || (*terminal->key_mouse == '\0')) &&
        (getenv("WINDOWID") != NULL) &&
        /*
         * xterm, xterm-color, etc. 
         */
        ((memcmp(terminal->term_type, "xterm", 5) == 0) ||
            (memcmp(terminal->term_type, "rxvt", 4) == 0) ||
            /*
             * SCO ansi 
             */
            (memcmp(terminal->term_type, "ansi", 4) == 0) ||
            /*
             * scoansi and scocons 
             */
            (memcmp(terminal->term_type, "sco", 3) == 0) ||
            /*
             * vt100, vt102, vt200, etc. 
             */
            (memcmp(terminal->term_type, "vt", 2) == 0)))
    {
        terminal->get_mouse = "\033[?%p1%dh";
        terminal->key_mouse = "\033[M";
        twt_addseq(terminal, terminal->key_mouse, TWT_KEY_MOUSE);
    }
}
