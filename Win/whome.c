#include "twintk.h"

void tww_home_win(tww_win_t * win)
{
    if ((win->screen_line == 0) && (win->screen_col == 0))
    {
	twt_home(win->terminal);
	TWI_HOME(&win->image);
    } else
	tww_move_to(win, 0, 0);
}
