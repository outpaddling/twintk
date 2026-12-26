#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "twintk.h"

/*
 *  Write character ch to window win.
 *  This function writes character `ch' into the window 'win', and
 *  also to the corresponding image.  The character is immediately written
 *  to the output stream, but may or may not immediately appear on screen
 *  due to stream buffering.  Calling fflush(terminal->fpout) will cause
 *  immediate display of all characters in the stream buffer, as will
 *  calling any TWIN function that performs an fflush(), such as tww_getc().
 */

void tww_putc(tww_win_t * win, int ch)
{
    static int start_line, start_col, modes;
    static int acs_missing;

    acs_missing = (ch & TWT_ACS_MISSING) && (TWW_CUR_MODES(win) & TWC_MODE_ACS);
    if (acs_missing)
    {
	modes = TWW_CUR_MODES(win);
	TWW_SET_MODES(win, modes & ~TWC_MODE_ACS);
	ch &= ~TWT_ACS_MISSING;     /* Strip off TWT_ACS_MISSING flag */
    }

    /*
     * Check for insert mode 
     */
    if (TWW_INSERT_MODE_ON(win))
    {
	tww_insertc(win, ch);
	return;
    }

    /*
     * Set terminal color if necessary 
     */
    TWW_SYNC_COLORS(win);
    tww_sync_modes(win);
    TWW_SYNC_CURSOR(win);

    /*
     * Get starting cursor position 
     */
    TWW_FIND_CURSOR(win, start_line, start_col);

    /*
     * Update image 
     */
    twi_putc(&win->image, ch);

    /*
     * Print character on screen 
     */
    if (TWW_CURSOR_IN_VIEW(win) && (isprint(ch) || (ch > 127)))
	twt_putc(win->terminal, ch);

    /*
     * Scroll if necessary 
     */
    /*
     * Better yet...
     * switch(ch)
     * {
     * case    '\n':
     * case    '\r':
     * default:
     * }
     */

    if ((ch == '\n') || (start_col == TWW_COLS(win) - 1))
    {
	if ((start_line == TWW_SCROLL_BOTTOM(win)) && TWW_AUTO_SCROLL(win))
	{
	    /*
	     * twi_putc() already scrolled image 
	     */
	    /*
	     * Watch for bottom line of terminal - terminal will auto
	     * scroll when at bottom right 
	     */
	    if ((TWW_SCREEN_LINE(win) + start_line != TWT_LINES(win->terminal) - 1)
	        || (ch == '\n'))
		tww_scroll_forward_physical(win);
	    tww_move_to(win, TWW_CUR_LINE(win), 0);
	}
    }
    if (acs_missing)
	TWW_SET_MODES(win, modes);
}
