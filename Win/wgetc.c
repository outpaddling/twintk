#include <ctype.h>
#include "twintk.h"

int tw_wgetc(tw_win_t * win)
{
    int ch;

    /*
     * Make sure terminal cursor is in the right place 
     */
    TW_WSYNC_CURSOR(win);
    TW_WSYNC_COLORS(win);

    /*
     * Read character 
     */
    ch = tw_tgetc(win->terminal);
    if (TW_TTY_LFLAG_ON(win->terminal, ECHO) && isascii(ch) && isprint(ch))
	tw_iputc(&win->image, ch);
    return (ch);
}
