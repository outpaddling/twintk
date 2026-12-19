#include <stdio.h>
#include <string.h>
#include "twintk_term.h"

void tclear_screen(term_t * terminal)
{
    /*
     * Clear image 
     */
    tw_iclear_image(&terminal->image);

    /*
     * Clear physical screen 
     */
    if ((terminal->clear_screen != NULL) && (terminal->back_color_erase ||
            !TCOLOR_TERM(terminal)))
        /*
         * || (TCUR_BACKGROUND(terminal) == TW_BLACK)) )
         */
    {
        raw_print(terminal, terminal->clear_screen);
        tw_imove_to(&terminal->image, 0, 0);
    } else
    {
        tredraw(terminal, 0, 0, TLINES(terminal) - 1, TCOLS(terminal) - 1);
        thome(terminal);
    }
}
