#include <ctype.h>
#include "twintk.h"

int tww_getc(tww_win_t * win)
{
    int ch;

    /*
     * Make sure terminal cursor is in the right place 
     */
    TWW_SYNC_CURSOR(win);
    TWW_SYNC_COLORS(win);

    /*
     * Read character 
     */
    ch = twt_getc(win->terminal);
    if (TWT_TTY_LFLAG_ON(win->terminal, ECHO) && isascii(ch) && isprint(ch))
	twi_putc(&win->image, ch);
    return (ch);
}
