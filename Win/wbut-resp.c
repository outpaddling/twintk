#include <ctype.h>
#include <string.h>
#include "twintk.h"

#define MAX_BUTTONS 20

void tw_wdraw_button(tw_win_t * win, int line, int col, char *button)
{
    int save = TW_WCUR_MODES(win);

    tw_wmove_to(win, line, col);
    while (!isalnum(*button) && (*button != '\0'))
	tw_wputc(win, *button++);
    if (TW_THAS_UNDERLINE_MODE(win->terminal))
	TW_WSET_MODES(win, save | TW_MODE_UNDERLINE);
    else
	TW_WSET_MODES(win, save | TW_MODE_BOLD);
    tw_wputc(win, *button++);
    TW_WSET_MODES(win, save);
    while (*button != '\0')
	tw_wputc(win, *button++);
}


int tw_wbutton_response(tw_win_t * win, int button_line, char *buttons[])
{
    tw_event_t event;
    int ch, center, start[MAX_BUTTONS], len[MAX_BUTTONS], c, total_len,
        first_col, mouse_col, button_count, c2;
    char key[MAX_BUTTONS + 1];

    if (buttons[0] == NULL)
	return 'y';

    /*
     * Compute locations for buttons 
     */
    for (c = 0, total_len = 0; (buttons[c] != NULL) && (c < MAX_BUTTONS); ++c)
    {
	start[c] = total_len;
	key[c] = tw_wbutton_action_key(buttons[c]);
	len[c] = strlen(buttons[c]);
	total_len += len[c] + 2;
    }
    total_len -= 2;
    key[c] = '\0';
    button_count = c;

    /*
     * Display all but first button 
     */
    center = TW_WCOLS(win) / 2;
    first_col = center - total_len / 2;
    TW_WSET_MODES(win, TW_MODE_REVERSE);
    for (c = 1; (buttons[c] != NULL) && (c < MAX_BUTTONS); ++c)
	tw_wdraw_button(win, button_line, first_col + start[c], buttons[c]);

    /*
     * Get button selkection from user 
     */
    c = 0;
    tw_tpush_event_mask(win->terminal);
    TW_TIGNORE_EVENT(win->terminal, TW_MOTION);
    do
    {
	TW_WSET_MODES(win, TW_MODE_NORMAL);
	tw_wdraw_button(win, button_line, first_col + start[c], buttons[c]);

	TW_WCURSOR_INVISIBLE(win);
	ch = tw_wget_event(win, &event);
	TW_WCURSOR_NORMAL(win);
	TW_WSET_MODES(win, TW_MODE_REVERSE);

	/*
	 * slackware 3.2 isupper() doesn't verify isascii 
	 */
	if ((ch < 128) && isupper(ch))
	    ch = tolower(ch);

	switch (ch)
	{
	case TW_KEY_MOUSE:
	    if (event.type == TW_BUTTON1_PRESS)
		if (event.mouse_line == button_line)
		{
		    mouse_col = event.mouse_col - first_col;
		    for (c2 = 0; (buttons[c2] != NULL) && (c2 < MAX_BUTTONS);
		        ++c2)
		    {
			if ((mouse_col >= start[c2])
			    && (mouse_col < start[c2] + len[c2]))
			    ch = key[c2];
		    }
		}
	    break;
	case TW_KEY_LEFT:
	case TW_KEY_BTAB:
	    tw_wdraw_button(win, button_line, first_col + start[c], buttons[c]);
	    c = c == 0 ? button_count - 1 : c - 1;
	    break;
	case TW_KEY_RIGHT:
	case '\t':
	    tw_wdraw_button(win, button_line, first_col + start[c], buttons[c]);
	    c = (c + 1) % button_count;
	    break;
	case TW_KEY_ENTER:
	    return key[c];
	default:
	    break;
	}
    } while (strchr(key, ch) == NULL);
    tw_tpop_event_mask(win->terminal);
    return ch;
}


int tw_wbutton_action_key(char *str)
{
    while (!isalnum(*str) && (*str != '\0'))
	++str;
    return isupper(*str) ? tolower(*str) : *str;
}
