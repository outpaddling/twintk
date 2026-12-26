#include <string.h>
#include <ctype.h>
#include "twintk.h"

int
twt_response_win(twt_term_t * term, int line, int col, char *message[],
    char *buttons[], int extra_flags, twc_border_t * border)
{
    tww_win_t *win;
    int ch, flags = TWI_IN_BORDER | TWI_SHADOW | TWI_NO_AUTO_SCROLL | extra_flags;
    size_t width = 4, height, l;
    char **p;

    /*
     * Determine optimal window width 
     */
    for (p = buttons; *p != NULL; ++p)
	width += strlen(*p) + 2;
    for (p = message; *p != NULL; ++p)
	width = TWC_MAX(strlen(*p) + 8, width);
    width = TWC_MIN(width, TWT_COLS(term) - 2);
    height = 6 + (p - message);

    win = tww_new_win(term, height, width, line, col, flags);
    TWW_SET_MODES(win, TWC_MODE_REVERSE);
    TWW_SET_BORDER(win, *border);
    tww_clear_win(win);
    tww_draw_border(win);
    tww_shadow(win);
    TWW_REDRAW_WIN(win);
    for (l = 2, p = message; *p != NULL; ++p, ++l)
	tww_print_at(win, l, 4, *p);
    ch = tww_button_response(win, l + 1, buttons);
    tww_del_win(&win);
    return ch;
}
