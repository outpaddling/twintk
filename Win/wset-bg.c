#include "twintk.h"

int tww_set_background(tww_win_t * win, int color)
{
    if (TWT_MAX_COLORS(win->terminal) != -1)
    {
	TWI_SET_BACKGROUND(&win->image, color);
	return 0;
    } else
    {
	return (-1);
    }
}
