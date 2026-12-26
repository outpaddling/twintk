#include "twintk.h"

void tww_scroll_reverse(tww_win_t * win)
{
    twi_scroll_reverse(&win->image, TWW_SCROLL_TOP(win), TWW_SCROLL_BOTTOM(win));
    tww_scroll_reverse_physical(win);
}


void tww_scroll_reverse_physical(tww_win_t * win)
{
    int top, bottom, reset;

    if (TWW_FULL_WIDTH_VIEW(win))
    {
	TWW_SYNC_COLORS(win);
	tww_sync_modes(win);
	top = TWT_SCROLL_TOP(win->terminal);
	bottom = TWT_SCROLL_BOTTOM(win->terminal);
	reset = ((top != win->screen_line) ||
	    (bottom != win->screen_line + TWW_LINES(win) - 1));
	if (reset)
	    twt_change_scroll_region(win->terminal, win->screen_line,
	        win->screen_line + TWW_LINES(win) - 1);
	twt_scroll_reverse(win->terminal);
	if (reset)
	    twt_change_scroll_region(win->terminal, top, bottom);
    } else
	TWW_RESTORE_WIN(win);
}
