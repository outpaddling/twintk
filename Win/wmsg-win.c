#include <string.h>
#include "twintk.h"

tw_win_t *tw_wmessage_win(tw_term_t * term, char *message[], int fg, int bg, int attr)
{
    char **p;
    int lines = 0, cols = 0, len, line;
    tw_win_t *win;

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
    win = tw_wnew_win(term, lines + 2, cols + 4, (TW_TLINES(term) - lines) / 2 - 1,
        (TW_TCOLS(term) - cols) / 2 - 1, TW_IMAGE_PLAIN);
    if (win != NULL)
    {
	tw_wset_foreground(win, fg);
	tw_wset_background(win, bg);
	TW_WSET_MODES(win, attr);
	tw_wclear_win(win);
	tw_wouter_border(win);

	/*
	 * Display text 
	 */
	for (line = 0; message[line] != NULL; ++line)
	{
	    tw_wmove_to(win, line + 1, 2);
	    tw_wputs(win, message[line]);
	}
    }
    return win;
}
