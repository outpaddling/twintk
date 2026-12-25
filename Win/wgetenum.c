#include <string.h>
#include <ctype.h>
#include <xtend/string.h>       // strlcpy() on Linux
#include "twintk.h"

int tw_wget_enum(tw_win_t * win, char *string, char *list[],
    int str_max, tw_event_t * event)
{
    int c = 0, ch, x, y, cooked, last_item;

    /*
     * Find current string value 
     */
    if (*string == '\0')
    {
	// FIXME: Does str_max apply to string?
	strlcpy(string, list[0], str_max);
    } else
    {
	for (c = 0; (list[c] != NULL) && strcmp(list[c], string); ++c)
	    ;
	if ((list[c] == NULL) || (*list[c] == '\0'))
	    c = 0;
    }

    for (last_item = 0; list[last_item] != NULL; ++last_item)
	;
    --last_item;

    /*
     * Display incoming string, or 1st if incoming was not in list 
     */
    TW_WFIND_CURSOR(win, y, x);
    tw_wadd_string(win, list[c], str_max);
    tw_wblank_field(win, str_max - strlen(list[c]));
    tw_wmove_to(win, y, x);

    /*
     * Check terminal modes 
     */
    cooked = win->terminal->tty_mode.c_lflag & (IEXTEN | ICANON | ISIG | ECHO);
    if (cooked)
    {
	tw_tpush_tty(win->terminal);
	tw_tunset_tty(win->terminal, TW_C_LFLAG, IEXTEN | ICANON | ISIG | ECHO);
    }

    tw_tpush_event_mask(win->terminal);
    TW_TIGNORE_EVENT(win->terminal, TW_MOTION);
    /*
     * Update value 
     */
    do
    {
	ch = tw_wget_event(win, event);
	switch (ch)
	{
	    /*
	     * Toggle on button1 click.  Ignore other mouse button events 
	     */
	case TW_KEY_MOUSE:
	    if ((event->type != TW_BUTTON1_PRESS) ||
	        (event->mouse_line != y) || (event->mouse_col < x) ||
	        (event->mouse_col > x + str_max))
		break;
	case ' ':
	case TW_KEY_NPAGE:
	case TW_KEY_RIGHT:
	    c = (list[++c] == NULL) ? 0 : c;
	    tw_wblank_field(win, str_max);
	    TW_WFIND_CURSOR(win, y, x);
	    tw_wadd_string(win, list[c], str_max);
	    tw_wmove_to(win, y, x);
	    break;
	case TW_KEY_PPAGE:
	case TW_KEY_LEFT:
	    if (--c == -1)
		c = last_item;
	    tw_wblank_field(win, str_max);
	    TW_WFIND_CURSOR(win, y, x);
	    tw_wadd_string(win, list[c], str_max);
	    tw_wmove_to(win, y, x);
	    break;
	default:
	    break;
	}
    } while (!TW_WEND_INPUT(ch, event));

    if (cooked)
	tw_tpop_tty(win->terminal);
    strlcpy(string, list[c], str_max);
    tw_tpop_event_mask(win->terminal);
    return (ch);
}
