#include <stdlib.h>
#include "twintk.h"

void tw_wunlist_win(tw_win_t * win)
{
    tw_winlist_t *p, *parent;
    tw_term_t *terminal = win->terminal;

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


int tw_wshow_list(tw_term_t * terminal)
{
    tw_winlist_t *p;

    tw_tmove_to(terminal, TW_TLINES(terminal) - 10, 0);
    tw_tputs(terminal, "Windows: ");
    for (p = terminal->winlist_head; p != NULL; p = p->next)
	tw_tprintf(terminal, "%p->", p->win);
    tw_tprintf(terminal, "\n\r");
    TW_TFLUSH_OUT(terminal);
    tw_tgetc(terminal);
    return 0;
}
