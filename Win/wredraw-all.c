#include "twintk.h"

void tw_wredraw_all(tw_term_t * terminal)
{
    tw_winlist_t *p;
    int parent_line, parent_col;

    for (p = terminal->winlist_head; p != NULL; p = p->next)
    {
	parent_line = p->parent_line;
	parent_col = p->parent_col;

	/*
	 * Move window to desired location 
	 */
	if (TW_WIS_SUBWIN(p->win))
	{
	    tw_check_position(&parent_line, &parent_col,
	        TW_WLINES(p->win), TW_WCOLS(p->win),
	        TW_WLINES(p->win->parent_win), TW_WCOLS(p->win->parent_win));
	    p->win->screen_line =
	        TW_WSCREEN_LINE(p->win->parent_win) + parent_line;
	    p->win->screen_col =
	        TW_WSCREEN_COL(p->win->parent_win) + parent_col;
	} else
	{
	    tw_check_position(&parent_line, &parent_col,
	        TW_WLINES(p->win), TW_WCOLS(p->win),
	        TW_TLINES(terminal), TW_TCOLS(terminal));
	    p->win->screen_line = parent_line;
	    p->win->screen_col = parent_col;
	}

	/*
	 * Redraw 
	 */
	TW_WREDRAW_WIN(p->win);  /* Was causing crash on shadow parent win. */
	TW_WSYNC_CURSOR(p->win);
    }
}
