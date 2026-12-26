#include <stdlib.h>
#include "twintk.h"

void tww_unlist_win(tww_win_t * win)
{
    tww_winlist_t *p, *parent;
    twt_term_t *terminal = win->terminal;

    /*
     * Empty list? 
     */
    if (terminal->winlist_head == NULL)
        return;

    /*
     * Only one window? 
     */
    if ((terminal->winlist_head->next == NULL) &&
        (win == terminal->winlist_head->win))
    {
        free(terminal->winlist_head);
        terminal->winlist_head = terminal->winlist_tail = NULL;
    } else                      /* At least two windows */
    {
        if (win == terminal->winlist_head->win)
        {
            p = terminal->winlist_head;
            terminal->winlist_head = terminal->winlist_head->next;
            free(p);
        } else
        {
            p = terminal->winlist_head;
            parent = NULL;
            while ((p != NULL) && (p->win != win))
            {
                parent = p;
                p = p->next;
            }
            if (p != NULL)
            {
                parent->next = p->next;
                if (p == terminal->winlist_tail)
                    terminal->winlist_tail = parent;
                free(p);
            }
        }
    }
}


int _twt_print_win_list(twt_term_t * terminal)
{
    tww_winlist_t *p;

    twt_move_to(terminal, TWT_LINES(terminal) - 10, 0);
    twt_puts(terminal, "Windows: ");
    for (p = terminal->winlist_head; p != NULL; p = p->next)
        twt_printf(terminal, "%p->", p->win);
    twt_printf(terminal, "\n\r");
    TWT_FLUSH_OUT(terminal);
    twt_getc(terminal);
    return 0;
}
