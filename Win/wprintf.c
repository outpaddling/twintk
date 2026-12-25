#include <stdio.h>
#include <stdarg.h>
#include "twintk.h"

#if defined(__STDC__) || defined(SCO_SV)
int tw_wprintf(tw_win_t * win, const char *format, ...)
#else
int tw_wprintf(win, format)
	tw_win_t *win;
	const char *format;
#endif

{
    va_list list;
    char temp[1024];
    int numchars;

    va_start(list, format);
    numchars = vsnprintf(temp, 1024, format, list);
    tw_wputs(win, temp);
    return (numchars);
}
