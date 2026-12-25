#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <xtend/string.h>       // xt_ltostrn()
#include "twintk.h"

short
tw_wget_short(tw_win_t * win, int incoming, int min, int max, int base,
    tw_event_t * event)
{
    return (short)tw_wget_long(win, (long)incoming, (long)min, (long)max, base,
        event);
}


int
tw_wget_int(tw_win_t * win, int incoming, int min, int max, int base,
    tw_event_t * event)
{
    return (int)tw_wget_long(win, (long)incoming, (long)min, (long)max, base,
        event);
}


unsigned short tw_wget_ushort(tw_win_t * win, unsigned short incoming,
    unsigned short min, unsigned short max, int base, tw_event_t * event)
{
    return (unsigned short)tw_wget_ulong(win, (unsigned long)incoming,
        (unsigned long)min, (unsigned long)max, base, event);
}


unsigned int tw_wget_uint(tw_win_t * win, unsigned int incoming, unsigned int min,
    unsigned int max, int base, tw_event_t * event)
{
    return (unsigned int)tw_wget_ulong(win, (unsigned long)incoming,
        (unsigned long)min, (unsigned long)max, base, event);
}


long tw_wget_long(tw_win_t * win, long incoming, long min, long max, int base,
    tw_event_t * event)
{
    char temp[20], *tail;
    int maxlen;
    long outgoing;

    /*
     * Find maximum length of an input value 
     */
    maxlen = TW_MAX(strlen(xt_ltostrn(temp, max, base, 19)),
        strlen(xt_ltostrn(temp, min, base, 19)));

    /*
     * Display incoming string 
     */
    xt_ltostrn(temp, incoming, base, 19);

    tw_wget_int_string(win, maxlen, base, event, temp);

    outgoing = strtol(temp, &tail, base);
    if (outgoing > max)
	outgoing = max;
    else if (outgoing < min)
	outgoing = min;
    return (outgoing);
}


unsigned long tw_wget_ulong(tw_win_t * win, unsigned long incoming,
    unsigned long min, unsigned long max, int base, tw_event_t * event)
{
    char temp[20], *tail;
    int maxlen;
    long outgoing;

    /*
     * Find maximum length of an input value 
     */
    maxlen = TW_MAX(strlen(xt_ltostrn(temp, max, base, 19)),
        strlen(xt_ltostrn(temp, min, base, 19)));

    /*
     * Display incoming string 
     */
    xt_ltostrn(temp, incoming, base, 19);

    tw_wget_int_string(win, maxlen, base, event, temp);

    outgoing = strtol(temp, &tail, base);
    if (outgoing > max)
	outgoing = max;
    else if (outgoing < min)
	outgoing = min;
    return (outgoing);
}


void tw_wget_int_string(tw_win_t * win, int maxlen, int base, tw_event_t * event,
    char *temp)
{
    int len = strlen(temp), line, col, pos = 0, p, ch, touched = 0, cooked;

    TW_WFIND_CURSOR(win, line, col);
    tw_wadd_string(win, temp, maxlen);
    tw_wmove_to(win, line, col);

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
    TW_TSELECT_INPUT(win->terminal, TW_KEY_PRESS | TW_BUTTON_PRESS);

    do
    {
	ch = tw_wget_event(win, event);
	switch (ch)
	{
	    /*
	     * Ignore mouse button events 
	     */
	case TW_KEY_MOUSE:
	    break;
	case TW_KEY_BACKSPACE:
	    if (pos > 0)
		--pos;          /* And on to TW_KEY_DC... */
	    else
		break;
	case TW_KEY_DC:
	    if (len > 0)
	    {
		--len;
		memmove(temp + pos, temp + pos + 1, len - pos);
		tw_wmove_to(win, line, col + pos);
		for (p = pos; p < len; ++p)
		    tw_wputc(win, temp[p]);
		tw_wputc(win, ' ');
		tw_wmove_to(win, line, col + pos);
	    }
	    break;
	case TW_KEY_LEFT:
	    if (pos > 0)
	    {
		--pos;
		tw_wmove_left(win);
	    }
	    break;
	case TW_KEY_RIGHT:
	    if (pos < len)
	    {
		++pos;
		tw_wmove_right(win);
	    }
	    break;
	case '\005':           /* Ctrl-E = goto eoln */
	    pos = len;
	    tw_wmove_to(win, line, col + pos);
	    break;
	case '\013':           /* Ctrl-K = kill rest of line */
	    for (p = pos; p < len; ++p)
		tw_wputc(win, ' ');
	    len = pos;
	    tw_wmove_to(win, line, col + pos);
	    break;
	case '-':
	    if (pos != 0)       /* Only accept - sign at first column */
		break;
	default:
	    if ((ch == '-') || (tw_digit(ch, base) != TW_WINVALID_DIGIT))
	    {
		if (!touched)
		{
		    tw_wblank_field(win, maxlen);
		    temp[0] = ch;
		    temp[1] = '\0';
		    len = 1;
		    pos = 1;
		    tw_wputc(win, ch);
		} else if (len < maxlen)
		{
		    memmove(temp + pos + 1, temp + pos, len - pos);
		    temp[pos] = ch;
		    for (p = pos; p <= len; ++p)
			tw_wputc(win, temp[p]);
		    ++len;
		    ++pos;
		    if (pos < len)
			tw_wmove_to(win, line, col + pos);
		}
	    }
	}
	touched = 1;
    } while (!TW_WEND_INPUT(ch, event));
    temp[len] = '\0';

    if (cooked)
	tw_tpop_tty(win->terminal);
    tw_tpop_event_mask(win->terminal);
}


int tw_digit(int ch, int base)
{
    int d;

    if (isdigit(ch))
	d = ch - '0';
    else if (isalpha(ch))
	d = tolower(ch) - 'a' + 10;
    else
	return TW_WINVALID_DIGIT;

    if (d < base)
	return d;
    else
	return TW_WINVALID_DIGIT;
}
