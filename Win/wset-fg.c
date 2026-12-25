#include "twintk.h"

int tw_wset_foreground(tw_win_t * win, int color)
{
    if (TW_TMAX_COLORS(win->terminal) != -1)
    {
	TW_ISET_FOREGROUND(&win->image, color);
	return 0;
    } else
    {
	return (-1);
    }
}
