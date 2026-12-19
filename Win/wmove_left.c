#include "twintk.h"

int tw_move_left(win_t * win)
{
    int stat;

    stat = tw_imove_left(&win->image);
    if (stat == TW_SUCCESS)
	tmove_left(win->terminal);
    return (stat);
}
