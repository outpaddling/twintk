#include "twintk.h"

void tww_puts(tw_win_t * win, char *string)
{
    while (*string != '\0')
	tww_putc(win, *string++);
}


void tww_nputs(tw_win_t * win, char *string, int maxlen)
{
    while ((*string != '\0') && (maxlen-- > 0))
	tww_putc(win, *string++);
}
