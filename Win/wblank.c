#include <string.h>
#include <ctype.h>
#include "twintk.h"

void tww_blank_field(tww_win_t * win, int len)
{
    int c, y, x;

    TWW_FIND_CURSOR(win, y, x);
    for (c = 0; c < len; ++c)
	tww_putc(win, ' ');
    tww_move_to(win, y, x);
}
