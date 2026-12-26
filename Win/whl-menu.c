#include <ctype.h>
#include <string.h>
#include "twintk.h"

void tww_highlight_last_char(tww_win_t * win, int submenu)
{
    if (submenu)
	tww_putc(win, '>');
    else
	tww_putc(win, ' ');
}


void
tww_highlight_menu_item(tww_win_t * win, char *text, int row, int no_color,
    int reverse_menu, int fg, int bg, int hl_fg, int hl_bg, int main_mode,
    int highlight_mode, int lc, int rc)
{
    int c, ch, submenu;
    char *text_ptr;

    if (memcmp(text, "SUBMENU", 7) == 0)
    {
	text_ptr = text + 8;
	submenu = 1;
    } else
    {
	text_ptr = text;
	submenu = 0;
    }

    if (reverse_menu)
    {
	tww_move_to(win, row, 1);
	if (TWT_COLOR_TERM(win->terminal) && !no_color)
	{
	    tww_set_foreground(win, fg);
	    tww_set_background(win, bg);
	    tww_putc(win, ' ');
	    for (c = 0; *text_ptr != '\0'; ++c)
	    {
		if (*text_ptr == '.')
		{
		    ++text_ptr;
		    tww_set_foreground(win, hl_fg);
		    tww_set_background(win, hl_bg);
		    if (islower(ch = *text_ptr++))
			ch = toupper(ch);
		    tww_putc(win, ch);
		    tww_set_foreground(win, fg);
		    tww_set_background(win, bg);
		} else
		    tww_putc(win, *text_ptr++);
	    }
	    while (c++ < TWW_COLS(win) - 4)
		tww_putc(win, ' ');
	    tww_highlight_last_char(win, submenu);
	} else
	{
	    TWW_SET_MODES(win, main_mode);
	    tww_putc(win, ' ');
	    for (c = 0; *text_ptr != '\0'; ++c)
	    {
		if (*text_ptr == '.')
		{
		    ++text_ptr;
		    TWW_SET_MODES(win, highlight_mode);
		    if (islower(ch = *text_ptr++))
			ch = toupper(ch);
		    tww_putc(win, ch);
		    TWW_SET_MODES(win, main_mode);
		} else
		    tww_putc(win, *text_ptr++);
	    }
	    while (c++ < TWW_COLS(win) - 4)
		tww_putc(win, ' ');
	    tww_highlight_last_char(win, submenu);
	}
    } else
    {
	tww_move_to(win, row, 1);
	tww_putc(win, lc);
	tww_move_to(win, row, TWW_COLS(win) - 2);
	tww_putc(win, rc);
    }
}
