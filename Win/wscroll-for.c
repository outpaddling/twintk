#include "twintk.h"

void tw_wscroll_forward(tw_win_t * win)
{
    tw_iscroll_forward(&win->image, TW_WSCROLL_TOP(win), TW_WSCROLL_BOTTOM(win));
    tw_wscroll_forward_physical(win);
}


void tw_wscroll_forward_physical(tw_win_t * win)
{
    int top, bottom, reset;

    if (TW_WFULL_WIDTH_VIEW(win))
    {
	TW_WSYNC_COLORS(win);
	tw_wsync_modes(win);
	top = TW_TSCROLL_TOP(win->terminal);
	bottom = TW_TSCROLL_BOTTOM(win->terminal);
	reset = ((top != win->screen_line) ||
	    (bottom != win->screen_line + TW_WLINES(win) - 1));
	if (reset)
	    tw_tchange_scroll_region(win->terminal, win->screen_line,
	        win->screen_line + TW_WLINES(win) - 1);
	tw_tscroll_forward(win->terminal);
	if (reset)
	    tw_tchange_scroll_region(win->terminal, top, bottom);
    } else
	TW_WRESTORE_WIN(win);
}
