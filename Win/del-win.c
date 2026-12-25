#include <stdlib.h>
#include "twintk.h"

void tw_wdel_win(tw_win_t ** win)
{
    tw_win_t *w = *win, *shadow = NULL;

    if (w != NULL)
    {
	/*
	 * Remove from terminal winlist 
	 */
	tw_wunlist_win(w);

	/*
	 * Delete scroll bars if necessary 
	 */
	if (w->bscroll_bar != NULL)
	    tw_wdel_win(&w->bscroll_bar);
	if (w->rscroll_bar != NULL)
	    tw_wdel_win(&w->rscroll_bar);
	if (w->tscroll_bar != NULL)
	    tw_wdel_win(&w->tscroll_bar);
	if (w->lscroll_bar != NULL)
	    tw_wdel_win(&w->lscroll_bar);

	/*
	 * Delete shadow and outer border if necessary 
	 */
	if (TW_WHAS_SHADOW(w) || TW_WHAS_OUTBORDER(w))
	    shadow = w->parent_win;

	/*
	 * Delete window - subwin first if shadow or border 
	 */
	TW_WSYNC_COLORS(w);
	tw_wsync_modes(w);
	tw_del_image(&(w->image), TW_WIS_SUBWIN(w));
	free(w);
	*win = NULL;

	if (shadow != NULL)
	    tw_wdel_win(&shadow);
    }
}
