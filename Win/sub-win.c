#include <stdlib.h>
#include "twintk.h"

tw_win_t *tw_wsub_win(tw_win_t * parent_win, int wlines, int wcols, int parent_line,
    int parent_col, int traits)
{
    tw_win_t *win;
    int save_line = parent_line, save_col = parent_col;

    /*
     * Check for special position specifiers 
     */
    tw_check_position(&parent_line, &parent_col, wlines, wcols,
        TW_WLINES(parent_win), TW_WCOLS(parent_win));

    if ((wlines + parent_line > TW_WLINES(parent_win)) ||
        (wcols + parent_col > TW_WCOLS(parent_win)))
    {
	fprintf(stderr,
	    "tw_wsub_win(): %dx%d at %d,%d does not fit in parent window.\n",
	    wlines, wcols, parent_line, parent_col);
	return (NULL);
    }

    win = (tw_win_t *) malloc(sizeof(tw_win_t));
    if (win != NULL)
    {
	/*
	 * Link to a terminal 
	 */
	win->terminal = parent_win->terminal;

	/*
	 * Put in terminal list for tw_wredraw_all 
	 */
	tw_wlist(win, save_line, save_col);

	/*
	 * Set window traits (image traits set by tw_sub_image()) 
	 */
	win->traits = traits;
	tw_wdefault_attr(win);

	/*
	 * Set up window image 
	 */
	tw_sub_image(&parent_win->image, &win->image, wlines, wcols,
	    parent_line, parent_col, traits);

	/*
	 * Set view size 
	 */
	tw_winit_win(win, wlines, wcols);

	/*
	 * Set screen position - already checked above 
	 */
	win->screen_line = TW_WSCREEN_LINE(parent_win) + parent_line;
	win->screen_col = TW_WSCREEN_COL(parent_win) + parent_col;

	/*
	 * Set window position on buffer 
	 */
	win->first_vis_line = win->first_vis_col = 0;
	win->parent_win = parent_win;
	return (win);
    } else
    {
	fprintf(stderr, "tw_wsub_win(): Cannot allocate window.\n");
	return (NULL);
    }
}
