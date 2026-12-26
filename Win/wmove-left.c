#include "twintk.h"

int tww_move_left(tw_win_t * win)
{
    int stat;

    stat = twi_move_left(&win->image);
    if (stat == TWC_SUCCESS)
	twt_move_left(win->terminal);
    return (stat);
}
