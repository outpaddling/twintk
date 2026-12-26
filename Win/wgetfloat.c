#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "twintk.h"

float
tww_get_float(tww_win_t * win, double incoming, double min, double max,
    twt_event_t * event)
{
    return (float)tww_get_double(win, (long)incoming, (long)min, (long)max,
        event);
}


double
tww_get_double(tww_win_t * win, double incoming, double min, double max,
    twt_event_t * event)
{
    int len, pos = 0, p, ch, line, col, maxlen, touched = 0, cooked;
    char temp[20], *tail;
    double outgoing;

    /*
     * Find maximum length of an input value 
     */
    maxlen = 19;
    /*
     * TWC_MAX(strlen(xt_ltostrn(temp,max,base,19)),
     * strlen(xt_ltostrn(temp,min,base,19)));
     */

    /*
     * Display incoming string 
     */
    snprintf(temp, 19, "%f", incoming);
    len = strlen(temp);

    TWW_FIND_CURSOR(win, line, col);
    tww_add_string(win, temp, maxlen);
    tww_move_to(win, line, col);

    /*
     * Check terminal modes 
     */
    cooked = win->terminal->tty_mode.c_lflag & (IEXTEN | ICANON | ISIG | ECHO);
    if (cooked)
    {
	twt_push_tty(win->terminal);
	twt_unset_tty(win->terminal, TWT_C_LFLAG, IEXTEN | ICANON | ISIG | ECHO);
    }

    twt_push_event_mask(win->terminal);
    TWT_SELECT_INPUT(win->terminal, TWT_KEY_PRESS | TWT_BUTTON_PRESS);

    do
    {
	ch = tww_get_event(win, event);
	switch (ch)
	{
	    /*
	     * Ignore mouse button events 
	     */
	case TWT_KEY_MOUSE:
	    break;
	case TWT_KEY_BACKSPACE:
	    if (pos > 0)
		--pos;          /* And on to TWT_KEY_DC... */
	    else
		break;
	case TWT_KEY_DC:
	    if (len > 0)
	    {
		--len;
		memmove(temp + pos, temp + pos + 1, len - pos);
		tww_move_to(win, line, col + pos);
		for (p = pos; p < len; ++p)
		    tww_putc(win, temp[p]);
		tww_putc(win, ' ');
		tww_move_to(win, line, col + pos);
	    }
	    break;
	case TWT_KEY_LEFT:
	    if (pos > 0)
	    {
		--pos;
		tww_move_left(win);
	    }
	    break;
	case TWT_KEY_RIGHT:
	    if (pos < len)
	    {
		++pos;
		tww_move_right(win);
	    }
	    break;
	case '\005':           /* Ctrl-E = goto eoln */
	    pos = len;
	    tww_move_to(win, line, col + pos);
	    break;
	case '\013':           /* Ctrl-K = kill rest of line */
	    for (p = pos; p < len; ++p)
		tww_putc(win, ' ');
	    len = pos;
	    tww_move_to(win, line, col + pos);
	    break;
	case '.':
	case 'e':
	case 'E':
	    /*
	     * Only allow one of these per number 
	     */
	    tww_insert_float_digit(win, temp, ch, &pos, maxlen, line, col, &len,
	        touched);
	    break;
	case '-':
	    if (pos != 0)       /* Only accept - sign at first column */
		break;
	default:
	    tww_insert_float_digit(win, temp, ch, &pos, maxlen, line, col, &len,
	        touched);
	}
	touched = 1;
    } while (!TWW_END_INPUT(ch, event));

    temp[len] = '\0';
    outgoing = strtod(temp, &tail);
    if (outgoing > max)
	outgoing = max;
    else if (outgoing < min)
	outgoing = min;
    if (cooked)
	twt_pop_tty(win->terminal);
    twt_pop_event_mask(win->terminal);
    return (outgoing);
}


int tww_insert_float_digit(tww_win_t * win, char *temp, int ch, int *pos,
    int maxlen, int line, int col, int *len, int touched)
{
    int p;

    if ((strchr("-.Ee", ch) != NULL) || (tww_digit(ch, 10) != TWW_INVALID_DIGIT))
    {
	if (!touched)
	{
	    tww_blank_field(win, maxlen);
	    temp[0] = ch;
	    temp[1] = '\0';
	    *len = 1;
	    *pos = 1;
	    tww_putc(win, ch);
	} else if (*len < maxlen)
	{
	    memmove(temp + *pos + 1, temp + *pos, *len - *pos);
	    temp[*pos] = ch;
	    for (p = *pos; p <= *len; ++p)
		tww_putc(win, temp[p]);
	    ++*len;
	    ++*pos;
	    if (*pos < *len)
		tww_move_to(win, line, col + *pos);
	}
    }
    return 0;
}
