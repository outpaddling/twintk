#include "twintk.h"

void twt_redraw_all_wins(twt_term_t * terminal)
{
    twt_winlist_t *p;
    int parent_line, parent_col;

    for (p = terminal->winlist_head; p != NULL; p = p->next)
    {
	parent_line = p->parent_line;
	parent_col = p->parent_col;

	/*
	 * Move window to desired location 
	 */
	if (TWW_IS_SUBWIN(p->win))
	{
	    tww_check_position(&parent_line, &parent_col,
	        TWW_LINES(p->win), TWW_COLS(p->win),
	        TWW_LINES(p->win->parent_win), TWW_COLS(p->win->parent_win));
	    p->win->screen_line =
	        TWW_SCREEN_LINE(p->win->parent_win) + parent_line;
	    p->win->screen_col =
	        TWW_SCREEN_COL(p->win->parent_win) + parent_col;
	} else
	{
	    tww_check_position(&parent_line, &parent_col,
	        TWW_LINES(p->win), TWW_COLS(p->win),
	        TWT_LINES(terminal), TWT_COLS(terminal));
	    p->win->screen_line = parent_line;
	    p->win->screen_col = parent_col;
	}

	/*
	 * Redraw 
	 */
	TWW_REDRAW_WIN(p->win);  /* Was causing crash on shadow parent win. */
	TWW_SYNC_CURSOR(p->win);
    }
}
