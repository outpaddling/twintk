#include "twintk.h"

int tw_move_right(win_t * win)
{
    int stat;

    stat = tw_imove_right(&win->image);
    if (stat == TW_SUCCESS)
	tmove_right(win->terminal);
    return (stat);
}
