#include "twintk.h"

int tw_wmove_down(tw_win_t * win)
{
    int stat;

    stat = tw_imove_down(&win->image);
    if (stat == TW_SUCCESS)
	tw_tmove_down(win->terminal);
    return (stat);
}
