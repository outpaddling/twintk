#include "twintk.h"

int tww_move_right(tww_win_t * win)
{
    int stat;

    stat = twi_move_right(&win->image);
    if (stat == TWC_SUCCESS)
	twt_move_right(win->terminal);
    return (stat);
}
