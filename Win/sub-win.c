#include <stdlib.h>
#include "twintk.h"

tww_win_t *tww_sub_win(tww_win_t * parent_win, int wlines, int wcols, int parent_line,
    int parent_col, int traits)
{
    tww_win_t *win;
    int save_line = parent_line, save_col = parent_col;

    /*
     * Check for special position specifiers 
     */
    tww_check_position(&parent_line, &parent_col, wlines, wcols,
        TWW_LINES(parent_win), TWW_COLS(parent_win));

    if ((wlines + parent_line > TWW_LINES(parent_win)) ||
        (wcols + parent_col > TWW_COLS(parent_win)))
    {
	fprintf(stderr,
	    "tww_sub_win(): %dx%d at %d,%d does not fit in parent window.\n",
	    wlines, wcols, parent_line, parent_col);
	return (NULL);
    }

    win = (tww_win_t *) malloc(sizeof(tww_win_t));
    if (win != NULL)
    {
	/*
	 * Link to a terminal 
	 */
	win->terminal = parent_win->terminal;

	/*
	 * Put in terminal list for twt_redraw_all_wins 
	 */
	tww_list(win, save_line, save_col);

	/*
	 * Set window traits (image traits set by twi_sub_image()) 
	 */
	win->traits = traits;
	tww_default_attr(win);

	/*
	 * Set up window image 
	 */
	twi_sub_image(&parent_win->image, &win->image, wlines, wcols,
	    parent_line, parent_col, traits);

	/*
	 * Set view size 
	 */
	tww_init_win(win, wlines, wcols);

	/*
	 * Set screen position - already checked above 
	 */
	win->screen_line = TWW_SCREEN_LINE(parent_win) + parent_line;
	win->screen_col = TWW_SCREEN_COL(parent_win) + parent_col;

	/*
	 * Set window position on buffer 
	 */
	win->first_vis_line = win->first_vis_col = 0;
	win->parent_win = parent_win;
	return (win);
    } else
    {
	fprintf(stderr, "tww_sub_win(): Cannot allocate window.\n");
	return (NULL);
    }
}
