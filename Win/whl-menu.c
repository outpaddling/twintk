#include <ctype.h>
#include <string.h>
#include "twintk.h"

void tw_whighlight_last_char(tw_win_t * win, int submenu)
{
    if (submenu)
	tw_wputc(win, '>');
    else
	tw_wputc(win, ' ');
}


void
tw_whighlight_menu_item(tw_win_t * win, char *text, int row, int no_color,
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
	tw_wmove_to(win, row, 1);
	if (TW_TCOLOR_TERM(win->terminal) && !no_color)
	{
	    tw_wset_foreground(win, fg);
	    tw_wset_background(win, bg);
	    tw_wputc(win, ' ');
	    for (c = 0; *text_ptr != '\0'; ++c)
	    {
		if (*text_ptr == '.')
		{
		    ++text_ptr;
		    tw_wset_foreground(win, hl_fg);
		    tw_wset_background(win, hl_bg);
		    if (islower(ch = *text_ptr++))
			ch = toupper(ch);
		    tw_wputc(win, ch);
		    tw_wset_foreground(win, fg);
		    tw_wset_background(win, bg);
		} else
		    tw_wputc(win, *text_ptr++);
	    }
	    while (c++ < TW_WCOLS(win) - 4)
		tw_wputc(win, ' ');
	    tw_whighlight_last_char(win, submenu);
	} else
	{
	    TW_WSET_MODES(win, main_mode);
	    tw_wputc(win, ' ');
	    for (c = 0; *text_ptr != '\0'; ++c)
	    {
		if (*text_ptr == '.')
		{
		    ++text_ptr;
		    TW_WSET_MODES(win, highlight_mode);
		    if (islower(ch = *text_ptr++))
			ch = toupper(ch);
		    tw_wputc(win, ch);
		    TW_WSET_MODES(win, main_mode);
		} else
		    tw_wputc(win, *text_ptr++);
	    }
	    while (c++ < TW_WCOLS(win) - 4)
		tw_wputc(win, ' ');
	    tw_whighlight_last_char(win, submenu);
	}
    } else
    {
	tw_wmove_to(win, row, 1);
	tw_wputc(win, lc);
	tw_wmove_to(win, row, TW_WCOLS(win) - 2);
	tw_wputc(win, rc);
    }
}
