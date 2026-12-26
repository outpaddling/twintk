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
tww_get_item(tww_win_t * win, char *menu_text[], twt_event_t * event, int *start_line,
    int reverse_menu, char selected_text[])
{
    int line = *start_line, old_line = -1, save_line, ch, cooked, done = TWC_FALSE;
    char *dot_ptr;
    static int last_key = 0;
    twt_term_t *term = win->terminal;

    /*
     * Check terminal modes 
     */
    cooked = term->tty_mode.c_lflag & (IEXTEN | ICANON | ISIG | ECHO);
    if (cooked)
    {
        twt_push_tty(term);
        twt_unset_tty(term, TWT_C_LFLAG, IEXTEN | ICANON | ISIG | ECHO);
    }

    twt_push_event_mask(win->terminal);
    TWT_IGNORE_EVENT(win->terminal, TWT_MOTION);
    do
    {
        /*
         * Highlight current line 
         */
        if (line != old_line)
            tww_highlight_menu_item(win, menu_text[line - 1], line,
                TWW_NO_COLOR(win), reverse_menu,
                TWW_NORMAL_BG(win), TWW_NORMAL_FG(win),
                TWW_HIGHLIGHT_BG(win), TWW_HIGHLIGHT_FG(win),
                TWW_HIGHLIGHT_MODE(win), TWW_NORMAL_MODE(win), '>', '<');

        TWW_CURSOR_INVISIBLE(win);
        ch = tww_get_event(win, event);
        switch (ch)
        {
        case TWT_KEY_MOUSE:
            if (((event->category == TWT_BUTTON1_PRESS) &&
                    (event->repeat == 0)) ||
                (event->category == TWT_BUTTON1_RELEASE) ||
                (event->category == TWT_BUTTON1_MOTION))
            {
                ch = tww_mouse_action(win, menu_text, event);
                if (ch == TWW_OUTSIDE_WIN)
                {
                    if (event->category == TWT_BUTTON1_PRESS)
                        done = TWC_TRUE;
                } else if (ch != TWW_HIT_HLINE)
                {
                    if (event->mouse_line != line)
                    {
                        tww_highlight_menu_item(win, menu_text[line - 1], line,
                            TWW_NO_COLOR(win), reverse_menu,
                            TWW_NORMAL_FG(win), TWW_NORMAL_BG(win),
                            TWW_HIGHLIGHT_FG(win), TWW_HIGHLIGHT_BG(win),
                            TWW_NORMAL_MODE(win), TWW_HIGHLIGHT_MODE(win),
                            ' ', ' ');
                        line = event->mouse_line;
                        tww_highlight_menu_item(win, menu_text[line - 1], line,
                            TWW_NO_COLOR(win), reverse_menu,
                            TWW_NORMAL_BG(win), TWW_NORMAL_FG(win),
                            TWW_HIGHLIGHT_BG(win), TWW_HIGHLIGHT_FG(win),
                            TWW_HIGHLIGHT_MODE(win), TWW_NORMAL_MODE(win),
                            '>', '<');
                    }
                    done = (event->category == TWT_BUTTON1_RELEASE);
                }
            }
            break;
        case TWT_KEY_UP:
        case MOVE_UP:
            tww_highlight_menu_item(win, menu_text[line - 1], line,
                TWW_NO_COLOR(win), reverse_menu,
                TWW_NORMAL_FG(win), TWW_NORMAL_BG(win),
                TWW_HIGHLIGHT_FG(win), TWW_HIGHLIGHT_BG(win),
                TWW_NORMAL_MODE(win), TWW_HIGHLIGHT_MODE(win), ' ', ' ');
            --line;
            if ((line > 0) && (*menu_text[line - 1] == *TWW_HLINE))
                --line;
            if (line == 0)
            {
                line = TWW_LINES(win) - 2;
                if (*menu_text[line - 1] == *TWW_HLINE)
                    --line;
            }
            break;
        case TWT_KEY_DOWN:
        case MOVE_DOWN:
            tww_highlight_menu_item(win, menu_text[line - 1], line,
                TWW_NO_COLOR(win), reverse_menu,
                TWW_NORMAL_FG(win), TWW_NORMAL_BG(win),
                TWW_HIGHLIGHT_FG(win), TWW_HIGHLIGHT_BG(win),
                TWW_NORMAL_MODE(win), TWW_HIGHLIGHT_MODE(win), ' ', ' ');
            ++line;
            if (*menu_text[line - 1] == *TWW_HLINE)
                ++line;
            if (line >= TWW_LINES(win) - 1)
                line = 1;
            break;
        case TWT_KEY_ENTER:
        case '\r':
        case '\n':
            dot_ptr = strchr(menu_text[line - 1], '.');
            if (dot_ptr != NULL)
                ch = dot_ptr[1];
            done = TWC_TRUE;
            break;
        case TWT_KEY_LEFT:
        case TWT_KEY_RIGHT:
        case MOVE_LEFT:
        case MOVE_RIGHT:
        case TWT_ESC:
        case ' ':
            done = TWC_TRUE;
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
                    done = TWC_TRUE;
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
    TWW_CURSOR_NORMAL(win);
    if (cooked)
        twt_pop_tty(term);
    twt_pop_event_mask(win->terminal);
    if (selected_text != NULL)
        strlcpy(selected_text, menu_text[line - 1], TWW_MENU_TEXT_LEN);
    return last_key;            /* Also held here as static */
}


int tww_mouse_action(tww_win_t * win, char *menu_text[], twt_event_t * event)
{
    char *dot_ptr;

    /*
     * If mouse click in window, return menu item 
     */
    if ((event->mouse_line > 0) && (event->mouse_line < TWW_LINES(win) - 1) &&
        (event->mouse_col > 0) && (event->mouse_col < TWW_COLS(win) - 1))
    {
        if (*menu_text[event->mouse_line - 1] != *TWW_HLINE)
        {
            dot_ptr = strchr(menu_text[event->mouse_line - 1], '.');
            if (dot_ptr != NULL)
                return dot_ptr[1];
        } else
            return TWW_HIT_HLINE;
    }

    /*
     * If not, convert to terminal coordinates and return 
     */
    event->mouse_line += TWW_SCREEN_LINE(win);
    event->mouse_col += TWW_SCREEN_COL(win);
    return TWW_OUTSIDE_WIN;
}
