#include <ctype.h>
#include <string.h>
#include "twintk.h"

#define MAX_BUTTONS 20

void tww_draw_button(tww_win_t * win, int line, int col, char *button)
{
    int save = TWW_CUR_MODES(win);

    tww_move_to(win, line, col);
    while (!isalnum(*button) && (*button != '\0'))
        tww_putc(win, *button++);
    if (TWT_HAS_UNDERLINE_MODE(win->terminal))
        TWW_SET_MODES(win, save | TWC_MODE_UNDERLINE);
    else
        TWW_SET_MODES(win, save | TWC_MODE_BOLD);
    tww_putc(win, *button++);
    TWW_SET_MODES(win, save);
    while (*button != '\0')
        tww_putc(win, *button++);
}


int tww_button_response(tww_win_t * win, int button_line, char *buttons[])
{
    twt_event_t event;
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
        key[c] = tww_button_action_key(buttons[c]);
        len[c] = strlen(buttons[c]);
        total_len += len[c] + 2;
    }
    total_len -= 2;
    key[c] = '\0';
    button_count = c;

    /*
     * Display all but first button 
     */
    center = TWW_COLS(win) / 2;
    first_col = center - total_len / 2;
    TWW_SET_MODES(win, TWC_MODE_REVERSE);
    for (c = 1; (buttons[c] != NULL) && (c < MAX_BUTTONS); ++c)
        tww_draw_button(win, button_line, first_col + start[c], buttons[c]);

    /*
     * Get button selkection from user 
     */
    c = 0;
    twt_push_event_mask(win->terminal);
    TWT_IGNORE_EVENT(win->terminal, TWT_MOTION);
    do
    {
        TWW_SET_MODES(win, TWC_MODE_NORMAL);
        tww_draw_button(win, button_line, first_col + start[c], buttons[c]);

        TWW_CURSOR_INVISIBLE(win);
        ch = tww_get_event(win, &event);
        TWW_CURSOR_NORMAL(win);
        TWW_SET_MODES(win, TWC_MODE_REVERSE);

        /*
         * slackware 3.2 isupper() doesn't verify isascii 
         */
        if ((ch < 128) && isupper(ch))
            ch = tolower(ch);

        switch (ch)
        {
        case TWT_KEY_MOUSE:
            if (event.category == TWT_BUTTON1_PRESS)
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
        case TWT_KEY_LEFT:
        case TWT_KEY_BTAB:
            tww_draw_button(win, button_line, first_col + start[c], buttons[c]);
            c = c == 0 ? button_count - 1 : c - 1;
            break;
        case TWT_KEY_RIGHT:
        case '\t':
            tww_draw_button(win, button_line, first_col + start[c], buttons[c]);
            c = (c + 1) % button_count;
            break;
        case TWT_KEY_ENTER:
            return key[c];
        default:
            break;
        }
    } while (strchr(key, ch) == NULL);
    twt_pop_event_mask(win->terminal);
    return ch;
}


int tww_button_action_key(char *str)
{
    while (!isalnum(*str) && (*str != '\0'))
        ++str;
    return isupper(*str) ? tolower(*str) : *str;
}
