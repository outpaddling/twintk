#include "twintk.h"

int tw_wmove_up(tw_win_t * win)
{
    int stat;

    stat = tw_imove_up(&win->image);
    if (stat == TW_SUCCESS)
	tw_tmove_up(win->terminal);
    return (stat);
}
