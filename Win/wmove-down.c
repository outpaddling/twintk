#include "twintk.h"

int tww_move_down(tw_win_t * win)
{
    int stat;

    stat = twi_move_down(&win->image);
    if (stat == TWC_SUCCESS)
	twt_move_down(win->terminal);
    return (stat);
}
