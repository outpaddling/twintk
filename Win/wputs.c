#include "twintk.h"

void tw_wputs(tw_win_t * win, char *string)
{
    while (*string != '\0')
	tw_wputc(win, *string++);
}


void tw_wnputs(tw_win_t * win, char *string, int maxlen)
{
    while ((*string != '\0') && (maxlen-- > 0))
	tw_wputc(win, *string++);
}
