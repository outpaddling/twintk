#include <stdlib.h>
#include "twintk.h"

/*
 * Enhancement: Include location, possibly TW_WCENTER_WIN or - values
 * for offset from right or bottom.  ( Like tw_wnew_win and tw_wsub_win )
 */

void tw_wlist(tw_win_t * win, int parent_line, int parent_col)
{
    tw_winlist_t *temp;
    tw_term_t *terminal = win->terminal;

    /*
     * Empty list? 
     */
    if (terminal->winlist_head == NULL)
    {
	terminal->winlist_head = terminal->winlist_tail =
	    (tw_winlist_t *) malloc(sizeof(tw_winlist_t));
	terminal->winlist_head->win = win;
	terminal->winlist_head->parent_line = parent_line;
	terminal->winlist_head->parent_col = parent_col;
	terminal->winlist_head->next = NULL;
    } else
    {
	temp = (tw_winlist_t *) malloc(sizeof(tw_winlist_t));
	temp->win = win;
	temp->parent_line = parent_line;
	temp->parent_col = parent_col;
	temp->next = NULL;
	terminal->winlist_tail->next = temp;
	terminal->winlist_tail = temp;
    }
}
