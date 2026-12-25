#include "twintk.h"

void tw_whome_win(tw_win_t * win)
{
    if ((win->screen_line == 0) && (win->screen_col == 0))
    {
	tw_thome(win->terminal);
	TW_IHOME(&win->image);
    } else
	tw_wmove_to(win, 0, 0);
}
