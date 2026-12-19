#include "twintk.h"

int tw_move_up(win_t * win)
{
    int stat;

    stat = tw_imove_up(&win->image);
    if (stat == TW_SUCCESS)
	tmove_up(win->terminal);
    return (stat);
}
