#include <stdio.h>
#include <string.h>
#include "twintk-term.h"

/*************************************************
 * Change the scrolling region on terminal screen
 *************************************************/

int twt_change_scroll_region(twt_term_t * terminal, int top, int bottom)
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
        twt_raw_print(terminal, twt_parm(sc, top, bottom));
    }

    /*
     * Change image 
     */
    twi_change_scroll_region(&terminal->image, top, bottom);
    return (TWC_SUCCESS);
}
