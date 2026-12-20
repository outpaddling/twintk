#include <stdio.h>
#include <string.h>
#include "twintk-term.h"

/*************************************************
 * Change the scrolling region on terminal screen
 *************************************************/

int tw_tchange_scroll_region(tw_term_t * terminal, int top, int bottom)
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
        tw_traw_print(terminal, tw_tparm(sc, top, bottom));
    }

    /*
     * Change image 
     */
    tw_ichange_scroll_region(&terminal->image, top, bottom);
    return (TW_SUCCESS);
}
