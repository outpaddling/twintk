#include <string.h>
#include "twintk.h"

tww_win_t *tww_message_win(twt_term_t * term, char *message[], int fg, int bg, int attr)
{
    char **p;
    int lines = 0, cols = 0, len, line;
    tww_win_t *win;

    /*
     * Determine size of window needed 
     */
    for (p = message; *p != NULL; ++p)
    {
	++lines;
	if ((len = strlen(*p)) > cols)
	    cols = len;
    }

    /*
     * Open new window 
     */
    win = tww_new_win(term, lines + 2, cols + 4, (TWT_LINES(term) - lines) / 2 - 1,
        (TWT_COLS(term) - cols) / 2 - 1, TWI_PLAIN);
    if (win != NULL)
    {
	tww_set_foreground(win, fg);
	tww_set_background(win, bg);
	TWW_SET_MODES(win, attr);
	tww_clear_win(win);
	tww_outer_border(win);

	/*
	 * Display text 
	 */
	for (line = 0; message[line] != NULL; ++line)
	{
	    tww_move_to(win, line + 1, 2);
	    tww_puts(win, message[line]);
	}
    }
    return win;
}
