#include <string.h>
#include <ctype.h>
#include <xtend/string.h>       // strlcpy() on Linux
#include "twintk.h"

int tww_get_enum(tww_win_t * win, char *string, char *list[],
    int str_max, twt_event_t * event)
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
    TWW_FIND_CURSOR(win, y, x);
    tww_add_string(win, list[c], str_max);
    tww_blank_field(win, str_max - strlen(list[c]));
    tww_move_to(win, y, x);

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
    TWT_IGNORE_EVENT(win->terminal, TWT_MOTION);
    /*
     * Update value 
     */
    do
    {
        ch = tww_get_event(win, event);
        switch (ch)
        {
            /*
             * Toggle on button1 click.  Ignore other mouse button events 
             */
        case TWT_KEY_MOUSE:
            if ((event->category != TWT_BUTTON1_PRESS) ||
                (event->mouse_line != y) || (event->mouse_col < x) ||
                (event->mouse_col > x + str_max))
                break;
        case ' ':
        case TWT_KEY_NPAGE:
        case TWT_KEY_RIGHT:
            c = (list[++c] == NULL) ? 0 : c;
            tww_blank_field(win, str_max);
            TWW_FIND_CURSOR(win, y, x);
            tww_add_string(win, list[c], str_max);
            tww_move_to(win, y, x);
            break;
        case TWT_KEY_PPAGE:
        case TWT_KEY_LEFT:
            if (--c == -1)
                c = last_item;
            tww_blank_field(win, str_max);
            TWW_FIND_CURSOR(win, y, x);
            tww_add_string(win, list[c], str_max);
            tww_move_to(win, y, x);
            break;
        default:
            break;
        }
    } while (!TWW_END_INPUT(ch, event));

    if (cooked)
        twt_pop_tty(win->terminal);
    strlcpy(string, list[c], str_max);
    twt_pop_event_mask(win->terminal);
    return (ch);
}
