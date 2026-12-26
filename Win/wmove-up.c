#include "twintk.h"

int tww_move_up(tww_win_t * win)
{
    int stat;

    stat = twi_move_up(&win->image);
    if (stat == TWC_SUCCESS)
	twt_move_up(win->terminal);
    return (stat);
}
