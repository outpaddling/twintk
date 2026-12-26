#include <stdarg.h>
#include "twintk.h"

#if defined(__STDC__) || defined(SCO_SV) || defined(UnixWare)
int tww_print_at(tww_win_t * win, int line, int col, char *format, ...)
#else
int tww_print_at(win, line, col, format)
	tww_win_t *win;
	int line, col;
	char *format;
#endif

{
    va_list list;
    char temp[1024];
    int numchars;

    if (tww_move_to(win, line, col) == TWC_SUCCESS)
    {
	va_start(list, format);
	numchars = vsnprintf(temp, 1024, format, list);
	tww_puts(win, temp);
	return (numchars);
    } else
	return -1;              /* Cheezy */
}
