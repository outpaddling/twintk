#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <xtend/string.h>       // xt_ltostrn()
#include "twintk.h"

short
tww_get_short(tww_win_t * win, int incoming, int min, int max, int base,
    twt_event_t * event)
{
    return (short)tww_get_long(win, (long)incoming, (long)min, (long)max, base,
        event);
}


int
tww_get_int(tww_win_t * win, int incoming, int min, int max, int base,
    twt_event_t * event)
{
    return (int)tww_get_long(win, (long)incoming, (long)min, (long)max, base,
        event);
}


unsigned short tww_get_ushort(tww_win_t * win, unsigned short incoming,
    unsigned short min, unsigned short max, int base, twt_event_t * event)
{
    return (unsigned short)tww_get_ulong(win, (unsigned long)incoming,
        (unsigned long)min, (unsigned long)max, base, event);
}


unsigned int tww_get_uint(tww_win_t * win, unsigned int incoming, unsigned int min,
    unsigned int max, int base, twt_event_t * event)
{
    return (unsigned int)tww_get_ulong(win, (unsigned long)incoming,
        (unsigned long)min, (unsigned long)max, base, event);
}


long tww_get_long(tww_win_t * win, long incoming, long min, long max, int base,
    twt_event_t * event)
{
    char temp[20], *tail;
    int maxlen;
    long outgoing;

    /*
     * Find maximum length of an input value 
     */
    maxlen = TWC_MAX(strlen(xt_ltostrn(temp, max, base, 19)),
        strlen(xt_ltostrn(temp, min, base, 19)));

    /*
     * Display incoming string 
     */
    xt_ltostrn(temp, incoming, base, 19);

    tww_get_int_string(win, maxlen, base, event, temp);

    outgoing = strtol(temp, &tail, base);
    if (outgoing > max)
	outgoing = max;
    else if (outgoing < min)
	outgoing = min;
    return (outgoing);
}


unsigned long tww_get_ulong(tww_win_t * win, unsigned long incoming,
    unsigned long min, unsigned long max, int base, twt_event_t * event)
{
    char temp[20], *tail;
    int maxlen;
    long outgoing;

    /*
     * Find maximum length of an input value 
     */
    maxlen = TWC_MAX(strlen(xt_ltostrn(temp, max, base, 19)),
        strlen(xt_ltostrn(temp, min, base, 19)));

    /*
     * Display incoming string 
     */
    xt_ltostrn(temp, incoming, base, 19);

    tww_get_int_string(win, maxlen, base, event, temp);

    outgoing = strtol(temp, &tail, base);
    if (outgoing > max)
	outgoing = max;
    else if (outgoing < min)
	outgoing = min;
    return (outgoing);
}


void tww_get_int_string(tww_win_t * win, int maxlen, int base, twt_event_t * event,
    char *temp)
{
    int len = strlen(temp), line, col, pos = 0, p, ch, touched = 0, cooked;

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
	case '-':
	    if (pos != 0)       /* Only accept - sign at first column */
		break;
	default:
	    if ((ch == '-') || (tww_digit(ch, base) != TWW_INVALID_DIGIT))
	    {
		if (!touched)
		{
		    tww_blank_field(win, maxlen);
		    temp[0] = ch;
		    temp[1] = '\0';
		    len = 1;
		    pos = 1;
		    tww_putc(win, ch);
		} else if (len < maxlen)
		{
		    memmove(temp + pos + 1, temp + pos, len - pos);
		    temp[pos] = ch;
		    for (p = pos; p <= len; ++p)
			tww_putc(win, temp[p]);
		    ++len;
		    ++pos;
		    if (pos < len)
			tww_move_to(win, line, col + pos);
		}
	    }
	}
	touched = 1;
    } while (!TWW_END_INPUT(ch, event));
    temp[len] = '\0';

    if (cooked)
	twt_pop_tty(win->terminal);
    twt_pop_event_mask(win->terminal);
}


int tww_digit(int ch, int base)
{
    int d;

    if (isdigit(ch))
	d = ch - '0';
    else if (isalpha(ch))
	d = tolower(ch) - 'a' + 10;
    else
	return TWW_INVALID_DIGIT;

    if (d < base)
	return d;
    else
	return TWW_INVALID_DIGIT;
}
