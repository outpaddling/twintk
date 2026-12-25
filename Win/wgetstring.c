#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <glob.h>
#include <xtend/string.h>       // strlcpy() on Linux
#include "twintk.h"

void tw_wget_string_putc(tw_win_t * win, int ch, tw_wstr_t string_type)
{
    if (string_type == TW_WSECURE)
	tw_wputc(win, '*');
    else
	tw_wputc(win, ch);
}


char *tw_wget_string(tw_win_t * win, char *string, int maxlen, int field_width,
    tw_wstr_t string_type, tw_event_t * event)
{
    return tw_wget_string_hist(win, string, maxlen, field_width, string_type,
        event, NULL);
}


char *tw_wget_string_hist(tw_win_t * win, char *string, int maxlen,
    int field_width, tw_wstr_t string_type, tw_event_t * event, char *history[])
{
    int len, pos = 0, first_pos = 0, p, ch, line, col, touched = 0,
        cooked, hist_index = 0, hist_count = 0;
    char *temp = (char *)malloc(maxlen + 1);
    tw_term_t *term = win->terminal;

    /*
     * If secure (invisible) input, always start with a blank string. 
     */
    if (string_type == TW_WSECURE)
	*string = '\0';

    /*
     * Go to end of history list 
     */
    if (history != NULL)
    {
	for (hist_index = 0; history[hist_index] != NULL; ++hist_index)
	    ;
	hist_count = hist_index;
    }

    /*
     * Check terminal modes 
     */
    cooked = term->tty_mode.c_lflag & (IEXTEN | ICANON | ISIG | ECHO);
    if (cooked)
    {
	tw_tpush_tty(term);
	tw_tunset_tty(term, TW_C_LFLAG, IEXTEN | ICANON | ISIG | ECHO);
    }
    tw_tpush_event_mask(term);
    TW_TIGNORE_EVENT(term, TW_BUTTON_RELEASE);

    /*
     * Display incoming string 
     */
    /*
     * FIXME: Display in reverse video to indicate that it will be
     * blanked by the first keystroke 
     */
    len = strlen(string);
    strlcpy(temp, string, maxlen);

    TW_WFIND_CURSOR(win, line, col);
    tw_wmove_to(win, line, col);
    tw_wadd_string(win, string, field_width);
    tw_wblank_field(win, TW_MAX(field_width - len, 0));
    tw_wmove_to(win, line, col);

    TW_TIGNORE_EVENT(win->terminal, TW_MOTION);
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
	    /*
	     * Don't try to delete if at end of string 
	     */
	    if (pos < len)
	    {
		--len;
		memmove(temp + pos, temp + pos + 1, len - pos);
		if ((first_pos > 0) && (ch == TW_KEY_BACKSPACE))
		{
		    --first_pos;
		    tw_wmove_to(win, line, col);
		    for (p = first_pos; p < TW_MIN(len, first_pos + field_width);
		        ++p)
			tw_wget_string_putc(win, temp[p], string_type);
		    tw_wmove_to(win, line, col + pos - first_pos);
		} else
		{
		    tw_wmove_to(win, line, col + pos - first_pos);
		    for (p = pos; p < TW_MIN(len, first_pos + field_width); ++p)
			tw_wget_string_putc(win, temp[p], string_type);
		    tw_wputc(win, ' ');
		    tw_wmove_to(win, line, col + pos - first_pos);
		}
	    }
	    break;
	case TW_KEY_LEFT:
	    if (pos > 0)
	    {
		--pos;
		if (pos >= first_pos)
		{
		    tw_wmove_left(win);
		} else
		{
		    if (first_pos > 0)
		    {
			--first_pos;
			for (p = first_pos;
			    p < TW_MIN(len, first_pos + field_width); ++p)
			    tw_wget_string_putc(win, temp[p], string_type);
			tw_wmove_to(win, line, col);
		    }
		}
	    }
	    break;
	case TW_KEY_RIGHT:
	    if (pos < len)
	    {
		++pos;
		if (pos <= first_pos + field_width)
		    tw_wmove_right(win);
		else
		{
		    ++first_pos;
		    tw_wmove_to(win, line, col);
		    for (p = pos - field_width; p < pos; ++p)
			tw_wget_string_putc(win, temp[p], string_type);
		}
	    }
	    break;
	    /*
	     * Filename completion.  Fall into eoln code if successful 
	     */
	case '\t':             /* Filename completion */
	    break;
	    /*
	     * snprintf(pattern,PATH_MAX,"%s*",temp);
	     * glob(pattern,0,NULL,&glob_list);
	     * if ( glob_list.gl_matchc != 1 )
	     * break;
	     * strlcpy(temp,glob_list.gl_pathv[0],maxlen);
	     * globfree(&glob_list);
	     */
	case '\002':           /* Ctrl+B = goto beginning */
	case TW_KEY_HOME:
	    pos = first_pos = 0;
	    tw_wmove_to(win, line, col);
	    for (p = 0; (p < field_width) && (p < len); ++p)
		tw_wget_string_putc(win, temp[p], string_type);
	    tw_wmove_to(win, line, col);
	    break;
	case '\005':           /* Ctrl-E = goto eoln */
	case TW_KEY_END:
	    pos = len;
	    if (pos > first_pos + field_width)
	    {
		first_pos = len - field_width;
		tw_wmove_to(win, line, col);
		for (p = first_pos; p < len; ++p)
		    tw_wget_string_putc(win, temp[p], string_type);
	    } else
		tw_wmove_to(win, line, col + pos - first_pos);
	    break;
	case '\013':           /* Ctrl-K = kill rest of line */
	    for (p = pos; (p < len) && (p < first_pos + field_width); ++p)
		tw_wputc(win, ' ');
	    len = pos;
	    tw_wmove_to(win, line, col + pos - first_pos);
	    break;
	case TW_KEY_UP:
	    if (history != NULL)
		if (hist_index > 0)
		{
		    --hist_index;
		    strlcpy(temp, history[hist_index], maxlen);
		    len = strlen(temp);
		    pos = 0;
		}
	    break;
	case TW_KEY_DOWN:
	    if (history != NULL)
		if (history[hist_index] != NULL)
		{
		    ++hist_index;
		    strlcpy(temp, history[hist_index], maxlen);
		    len = strlen(temp);
		    pos = 0;
		}
	    break;
	default:
	    if (isascii(ch) && isprint(ch))
	    {
		if (!touched)
		{
		    tw_wblank_field(win, len);
		    len = 0;
		}
		if (len < maxlen)
		{
		    memmove(temp + pos + 1, temp + pos, len - pos);
		    switch (string_type)
		    {
		    case TW_WUPPER_CASE:
			temp[pos] = toupper(ch);
			break;
		    case TW_WCAPS:
			if ((pos == 0) || ((pos > 0)
			        && isspace(temp[pos - 1])))
			{
			    temp[pos] = toupper(ch);
			    break;
			}
			/*
			 * No break - let it run to default 
			 */
		    default:
			temp[pos] = ch;
		    }

		    /*
		     * Insert char into window 
		     */
		    if (pos < first_pos + field_width)
		    {
			for (p = pos;
			    p <= TW_MIN(len, first_pos + field_width - 1); ++p)
			    tw_wget_string_putc(win, temp[p], string_type);
		    } else      /* Scroll left and add new char */
		    {
			++first_pos;
			tw_wmove_to(win, line, col);
			for (p = first_pos;
			    p <= TW_MIN(len, first_pos + field_width - 1); ++p)
			    tw_wget_string_putc(win, temp[p], string_type);
		    }
		    ++len;
		    ++pos;
		    if (pos < len)
			tw_wmove_to(win, line, col + pos - first_pos);
		}
	    }
	}                       /* Switch */
	touched = 1;
    } while (!TW_WEND_INPUT(ch, event));

    temp[len] = '\0';
    tw_wmove_to(win, line, col);
    for (p = 0; p < TW_MIN(len, field_width); ++p)
	tw_wget_string_putc(win, temp[p], string_type);
    strlcpy(string, temp, maxlen);

    if (history != NULL)
    {
	history[hist_count++] = strdup(string);
	history[hist_count] = NULL;
    }

    if (cooked)
	tw_tpop_tty(term);
    tw_tpop_event_mask(term);

    free(temp);
    return (string);
}
