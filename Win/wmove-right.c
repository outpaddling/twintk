#include "twintk.h"

int tw_move_right(tw_win_t * win)
{
    int stat;

    stat = tw_imove_right(&win->image);
    if (stat == TW_SUCCESS)
	tw_tmove_right(win->terminal);
    return (stat);
}
