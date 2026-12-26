#include <stdio.h>
#include <string.h>
#include "twintk-term.h"

void twt_clear_screen(twt_term_t * terminal)
{
    /*
     * Clear image 
     */
    twi_clear_image(&terminal->image);

    /*
     * Clear physical screen 
     */
    if ((terminal->clear_screen != NULL) && (terminal->back_color_erase ||
            !TWT_COLOR_TERM(terminal)))
        /*
         * || (TWT_CUR_BACKGROUND(terminal) == TWC_BLACK)) )
         */
    {
        twt_raw_print(terminal, terminal->clear_screen);
        twi_move_to(&terminal->image, 0, 0);
    } else
    {
        twt_redraw_region(terminal, 0, 0, TWT_LINES(terminal) - 1, TWT_COLS(terminal) - 1);
        twt_home(terminal);
    }
}
