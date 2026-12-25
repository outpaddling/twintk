#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "twintk.h"

void tw_wclear_win(tw_win_t * win)
{
    int line;

    /*
     * Clear buffer 
     */
    tw_clear_image(&win->image);

    /*
     * Clear screen segment 
     */
    TW_WSYNC_COLORS(win);
    tw_wsync_modes(win);

    if (TW_WFULL_SCREEN_VIEW(win))       /* View window is full screen */
	tw_tclear_screen(win->terminal);
    else if (TW_WFULL_WIDTH_VIEW(win))   /* View window is full width of screen */
    {
	for (line = 0; line < win->view_lines; ++line)
	{
	    tw_wmove_to(win, line, 0);
	    tw_wclear_eol(win);
	}
    } else                      /* View window is not full width */
    {
	tw_wredraw(win, 0, 0, TW_WLINES(win) - 1, TW_WCOLS(win) - 1);
    }

    /*
     * Home cursor 
     */
    tw_wmove_to(win, 0, 0);
}
