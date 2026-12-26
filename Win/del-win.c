#include <stdlib.h>
#include "twintk.h"

void tww_del_win(tww_win_t ** win)
{
    tww_win_t *w = *win, *shadow = NULL;

    if (w != NULL)
    {
	/*
	 * Remove from terminal tww_winlist 
	 */
	tww_unlist_win(w);

	/*
	 * Delete scroll bars if necessary 
	 */
	if (w->bscroll_bar != NULL)
	    tww_del_win(&w->bscroll_bar);
	if (w->rscroll_bar != NULL)
	    tww_del_win(&w->rscroll_bar);
	if (w->tscroll_bar != NULL)
	    tww_del_win(&w->tscroll_bar);
	if (w->lscroll_bar != NULL)
	    tww_del_win(&w->lscroll_bar);

	/*
	 * Delete shadow and outer border if necessary 
	 */
	if (TWW_HAS_SHADOW(w) || TWW_HAS_OUTBORDER(w))
	    shadow = w->parent_win;

	/*
	 * Delete window - subwin first if shadow or border 
	 */
	TWW_SYNC_COLORS(w);
	tww_sync_modes(w);
	twi_del_image(&(w->image), TWW_IS_SUBWIN(w));
	free(w);
	*win = NULL;

	if (shadow != NULL)
	    tww_del_win(&shadow);
    }
}
