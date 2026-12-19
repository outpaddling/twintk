#include <stdio.h>
#include <string.h>
#include "twintk_term.h"

/*************************************************
 * Change the scrolling region on terminal screen
 *************************************************/

int tchange_scroll_region(term_t * terminal, int top, int bottom)
{
    char *sc;

    sc = terminal->change_scroll_region;

    /*
     * If terminal has scroll region capability, change it 
     */
    if (sc != NULL)
    {
        /*
         * Change terminal 
         */
        raw_print(terminal, tparm(sc, top, bottom));
    }

    /*
     * Change image 
     */
    tw_ichange_scroll_region(&terminal->image, top, bottom);
    return (TW_SUCCESS);
}
