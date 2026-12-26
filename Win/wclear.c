#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "twintk.h"

void tww_clear_win(tww_win_t * win)
{
    int line;

    /*
     * Clear buffer 
     */
    twi_clear_image(&win->image);

    /*
     * Clear screen segment 
     */
    TWW_SYNC_COLORS(win);
    tww_sync_modes(win);

    if (TWW_FULL_SCREEN_VIEW(win))       /* View window is full screen */
	twt_clear_screen(win->terminal);
    else if (TWW_FULL_WIDTH_VIEW(win))   /* View window is full width of screen */
    {
	for (line = 0; line < win->view_lines; ++line)
	{
	    tww_move_to(win, line, 0);
	    tww_clear_eol(win);
	}
    } else                      /* View window is not full width */
    {
	tww_redraw(win, 0, 0, TWW_LINES(win) - 1, TWW_COLS(win) - 1);
    }

    /*
     * Home cursor 
     */
    tww_move_to(win, 0, 0);
}
