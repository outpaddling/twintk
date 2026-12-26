#include <stdio.h>
#include "twintk.h"

int tww_move_to(tww_win_t * win, int line, int col)
{
    int stat;

    /*
     * Move virtual cursor 
     */
    if ((stat = twi_move_to(&win->image, line, col)) == TWC_SUCCESS)
    {
	/*
	 * Move physical cursor 
	 */
	twt_move_to(win->terminal, TWW_SCREEN_CUR_LINE(win),
	    TWW_SCREEN_CUR_COL(win));
    } else
	fprintf(win->terminal->fperr, "tww_move_to(): twi_move_to failed.");
    return (stat);
}
