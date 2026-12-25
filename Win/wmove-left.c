#include "twintk.h"

int tw_wmove_left(tw_win_t * win)
{
    int stat;

    stat = tw_imove_left(&win->image);
    if (stat == TW_SUCCESS)
	tw_tmove_left(win->terminal);
    return (stat);
}
