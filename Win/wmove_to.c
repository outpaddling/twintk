#include <stdio.h>
#include "twintk.h"

int tw_move_to(tw_win_t * win, int line, int col)
{
    int stat;

    /*
     * Move virtual cursor 
     */
    if ((stat = tw_imove_to(&win->image, line, col)) == TW_SUCCESS)
    {
	/*
	 * Move physical cursor 
	 */
	tw_tmove_to(win->terminal, TW_SCREEN_CUR_LINE(win),
	    TW_SCREEN_CUR_COL(win));
    } else
	fprintf(win->terminal->fperr, "tw_move_to(): tw_imove_to failed.");
    return (stat);
}
