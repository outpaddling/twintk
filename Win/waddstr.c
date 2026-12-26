#include <string.h>
#include <ctype.h>
#include "twintk.h"

void tww_add_string(tww_win_t * win, char *string, int maxlen)
{
    int c;

    for (c = 0; (c < maxlen) && (*string != '\0'); ++c)
	tww_putc(win, *string++);
}
