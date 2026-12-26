#include <string.h>
#include "twintk.h"
#include <stdarg.h>

#if (defined(__STDC__) || defined(_CFE)) && !defined(osf1)
void tww_print_center(tww_win_t * win, int line, char *format, ...)
#else
void tww_print_center(win, line, format)
	tww_win_t *win;
	int line;
	char *format;
#endif

{
    va_list list;
    char temp[1024] = "";

    va_start(list, format);
    vsnprintf(temp, 1024, format, list);
    tww_move_to(win, line, TWW_CENTER_STRING_COL(win, temp));
    tww_puts(win, temp);
    va_end(list);
}
