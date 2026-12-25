#include <string.h>
#include <ctype.h>
#include <xtend/string.h>       // strlcpy() on Linux
#include "twintk.h"

#define MOVE_UP     '\003'
#define MOVE_RIGHT  '\026'
#define MOVE_DOWN   '\030'
#define MOVE_LEFT   '\032'

/**
 *
 *  \param  selected_text gets a copy of the menu text if not null
 */

int
tw_wget_item(tw_win_t * win, char *menu_text[], tw_event_t * event, int *start_line,
    int reverse_menu, char selected_text[])
{
    int line = *start_line, old_line = -1, save_line, ch, cooked, done = TW_FALSE;
    char *dot_ptr;
    static int last_key = 0;
    tw_term_t *term = win->terminal;

    /*
     * Check terminal modes 
     */
    cooked = term->tty_mode.c_lflag & (IEXTEN | ICANON | ISIG | ECHO);
    if (cooked)
    {
	tw_tpush_tty(term);
	tw_tunset_tty(term, TW_C_LFLAG, IEXTEN | ICANON | ISIG | ECHO);
    }

    tw_tpush_event_mask(win->terminal);
    TW_TIGNORE_EVENT(win->terminal, TW_MOTION);
    do
    {
	/*
	 * Highlight current line 
	 */
	if (line != old_line)
	    tw_whighlight_menu_item(win, menu_text[line - 1], line,
	        TW_WNO_COLOR(win), reverse_menu,
	        TW_WNORMAL_BG(win), TW_WNORMAL_FG(win),
	        TW_WHIGHLIGHT_BG(win), TW_WHIGHLIGHT_FG(win),
	        TW_WHIGHLIGHT_MODE(win), TW_WNORMAL_MODE(win), '>', '<');

	TW_WCURSOR_INVISIBLE(win);
	ch = tw_wget_event(win, event);
	switch (ch)
	{
	case TW_KEY_MOUSE:
	    if (((event->type == TW_BUTTON1_PRESS) &&
	            (event->repeat == 0)) ||
	        (event->type == TW_BUTTON1_RELEASE) ||
	        (event->type == TW_BUTTON1_MOTION))
	    {
		ch = tw_wmouse_action(win, menu_text, event);
		if (ch == TW_WOUTSIDE_WIN)
		{
		    if (event->type == TW_BUTTON1_PRESS)
			done = TW_TRUE;
		} else if (ch != TW_WHIT_HLINE)
		{
		    if (event->mouse_line != line)
		    {
			tw_whighlight_menu_item(win, menu_text[line - 1], line,
			    TW_WNO_COLOR(win), reverse_menu,
			    TW_WNORMAL_FG(win), TW_WNORMAL_BG(win),
			    TW_WHIGHLIGHT_FG(win), TW_WHIGHLIGHT_BG(win),
			    TW_WNORMAL_MODE(win), TW_WHIGHLIGHT_MODE(win),
			    ' ', ' ');
			line = event->mouse_line;
			tw_whighlight_menu_item(win, menu_text[line - 1], line,
			    TW_WNO_COLOR(win), reverse_menu,
			    TW_WNORMAL_BG(win), TW_WNORMAL_FG(win),
			    TW_WHIGHLIGHT_BG(win), TW_WHIGHLIGHT_FG(win),
			    TW_WHIGHLIGHT_MODE(win), TW_WNORMAL_MODE(win),
			    '>', '<');
		    }
		    done = (event->type == TW_BUTTON1_RELEASE);
		}
	    }
	    break;
	case TW_KEY_UP:
	case MOVE_UP:
	    tw_whighlight_menu_item(win, menu_text[line - 1], line,
	        TW_WNO_COLOR(win), reverse_menu,
	        TW_WNORMAL_FG(win), TW_WNORMAL_BG(win),
	        TW_WHIGHLIGHT_FG(win), TW_WHIGHLIGHT_BG(win),
	        TW_WNORMAL_MODE(win), TW_WHIGHLIGHT_MODE(win), ' ', ' ');
	    --line;
	    if ((line > 0) && (*menu_text[line - 1] == *TW_WHLINE))
		--line;
	    if (line == 0)
	    {
		line = TW_WLINES(win) - 2;
		if (*menu_text[line - 1] == *TW_WHLINE)
		    --line;
	    }
	    break;
	case TW_KEY_DOWN:
	case MOVE_DOWN:
	    tw_whighlight_menu_item(win, menu_text[line - 1], line,
	        TW_WNO_COLOR(win), reverse_menu,
	        TW_WNORMAL_FG(win), TW_WNORMAL_BG(win),
	        TW_WHIGHLIGHT_FG(win), TW_WHIGHLIGHT_BG(win),
	        TW_WNORMAL_MODE(win), TW_WHIGHLIGHT_MODE(win), ' ', ' ');
	    ++line;
	    if (*menu_text[line - 1] == *TW_WHLINE)
		++line;
	    if (line >= TW_WLINES(win) - 1)
		line = 1;
	    break;
	case TW_KEY_ENTER:
	case '\r':
	case '\n':
	    dot_ptr = strchr(menu_text[line - 1], '.');
	    if (dot_ptr != NULL)
		ch = dot_ptr[1];
	    done = TW_TRUE;
	    break;
	case TW_KEY_LEFT:
	case TW_KEY_RIGHT:
	case MOVE_LEFT:
	case MOVE_RIGHT:
	case TW_ESC:
	case ' ':
	    done = TW_TRUE;
	    break;
	default:
	    /*
	     * Determine line so we can set selected_text 
	     */
	    save_line = line;
	    for (line = 0; (*menu_text[line] != '\0'); ++line)
	    {
		if (((dot_ptr = strchr(menu_text[line], '.')) != NULL)
		    && (tolower(dot_ptr[1]) == tolower(ch)))
		{
		    done = TW_TRUE;
		    ++line;
		    break;
		}
	    }
	    if (!done)
		line = save_line;
	    break;
	}
    } while (!done);

    *start_line = line;
    /*
     * isascii() broken in RedHat, isupper() in solaris gcc 
     */
    last_key = (ch < 128) && isupper(ch) ? tolower(ch) : ch;
    TW_WCURSOR_NORMAL(win);
    if (cooked)
	tw_tpop_tty(term);
    tw_tpop_event_mask(win->terminal);
    if (selected_text != NULL)
	strlcpy(selected_text, menu_text[line - 1], TW_WMENU_TEXT_LEN);
    return last_key;            /* Also held here as static */
}


int tw_wmouse_action(tw_win_t * win, char *menu_text[], tw_event_t * event)
{
    char *dot_ptr;

    /*
     * If mouse click in window, return menu item 
     */
    if ((event->mouse_line > 0) && (event->mouse_line < TW_WLINES(win) - 1) &&
        (event->mouse_col > 0) && (event->mouse_col < TW_WCOLS(win) - 1))
    {
	if (*menu_text[event->mouse_line - 1] != *TW_WHLINE)
	{
	    dot_ptr = strchr(menu_text[event->mouse_line - 1], '.');
	    if (dot_ptr != NULL)
		return dot_ptr[1];
	} else
	    return TW_WHIT_HLINE;
    }

    /*
     * If not, convert to terminal coordinates and return 
     */
    event->mouse_line += TW_WSCREEN_LINE(win);
    event->mouse_col += TW_WSCREEN_COL(win);
    return TW_WOUTSIDE_WIN;
}
