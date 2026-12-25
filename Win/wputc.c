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
 *  calling any TWIN function that performs an fflush(), such as tw_wgetc().
 */

void tw_wputc(tw_win_t * win, int ch)
{
    static int start_line, start_col, modes;
    static int acs_missing;

    acs_missing = (ch & TW_ACS_MISSING) && (TW_WCUR_MODES(win) & TW_MODE_ACS);
    if (acs_missing)
    {
	modes = TW_WCUR_MODES(win);
	TW_WSET_MODES(win, modes & ~TW_MODE_ACS);
	ch &= ~TW_ACS_MISSING;     /* Strip off TW_ACS_MISSING flag */
    }

    /*
     * Check for insert mode 
     */
    if (TW_WINSERT_MODE_ON(win))
    {
	tw_winsertc(win, ch);
	return;
    }

    /*
     * Set terminal color if necessary 
     */
    TW_WSYNC_COLORS(win);
    tw_wsync_modes(win);
    TW_WSYNC_CURSOR(win);

    /*
     * Get starting cursor position 
     */
    TW_WFIND_CURSOR(win, start_line, start_col);

    /*
     * Update image 
     */
    tw_iputc(&win->image, ch);

    /*
     * Print character on screen 
     */
    if (TW_WCURSOR_IN_VIEW(win) && (isprint(ch) || (ch > 127)))
	tw_tputc(win->terminal, ch);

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

    if ((ch == '\n') || (start_col == TW_WCOLS(win) - 1))
    {
	if ((start_line == TW_WSCROLL_BOTTOM(win)) && TW_WAUTO_SCROLL(win))
	{
	    /*
	     * tw_iputc() already scrolled image 
	     */
	    /*
	     * Watch for bottom line of terminal - terminal will auto
	     * scroll when at bottom right 
	     */
	    if ((TW_WSCREEN_LINE(win) + start_line != TW_TLINES(win->terminal) - 1)
	        || (ch == '\n'))
		tw_wscroll_forward_physical(win);
	    tw_wmove_to(win, TW_WCUR_LINE(win), 0);
	}
    }
    if (acs_missing)
	TW_WSET_MODES(win, modes);
}
