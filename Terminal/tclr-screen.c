#include <stdio.h>
#include <string.h>
#include "twintk-term.h"

void tw_tclear_screen(tw_term_t * terminal)
{
    /*
     * Clear image 
     */
    tw_clear_image(&terminal->image);

    /*
     * Clear physical screen 
     */
    if ((terminal->clear_screen != NULL) && (terminal->back_color_erase ||
            !TW_TCOLOR_TERM(terminal)))
        /*
         * || (TW_TCUR_BACKGROUND(terminal) == TW_BLACK)) )
         */
    {
        tw_traw_print(terminal, terminal->clear_screen);
        tw_imove_to(&terminal->image, 0, 0);
    } else
    {
        tw_tredraw_region(terminal, 0, 0, TW_TLINES(terminal) - 1, TW_TCOLS(terminal) - 1);
        tw_thome(terminal);
    }
}
