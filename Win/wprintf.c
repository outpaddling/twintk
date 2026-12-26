#include <stdio.h>
#include <stdarg.h>
#include "twintk.h"

#if defined(__STDC__) || defined(SCO_SV)
int tww_printf(tww_win_t * win, const char *format, ...)
#else
int tww_printf(win, format)
	tww_win_t *win;
	const char *format;
#endif

{
    va_list list;
    char temp[1024];
    int numchars;

    va_start(list, format);
    numchars = vsnprintf(temp, 1024, format, list);
    tww_puts(win, temp);
    return (numchars);
}
