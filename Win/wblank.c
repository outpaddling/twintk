#include <string.h>
#include <ctype.h>
#include "twintk.h"

void tw_wblank_field(tw_win_t * win, int len)
{
    int c, y, x;

    TW_WFIND_CURSOR(win, y, x);
    for (c = 0; c < len; ++c)
	tw_wputc(win, ' ');
    tw_wmove_to(win, y, x);
}
