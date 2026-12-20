#include <ctype.h>
#include "twintk.h"

int tw_get_seq(tw_win_t * win, char *sequence, size_t max_len)
{
    int ch;

    /*
     * Make sure terminal cursor is in the right place 
     */
    TW_SYNC_CURSOR(win);
    TW_SYNC_COLORS(win);

    /*
     * Read character 
     */
    ch = tw_tgetseq(win->terminal, sequence, max_len);
    if (TW_TTY_LFLAG_ON(win->terminal, ECHO) && isascii(ch) && isprint(ch))
	tw_iputc(&win->image, ch);
    return (ch);
}
