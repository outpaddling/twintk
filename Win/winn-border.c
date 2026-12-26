#include "twintk.h"

void tww_draw_border(tww_win_t * win)
{
    int c, top_left, top, top_right, right,
        bottom_right, bottom, bottom_left, left;
    int original_mode = TWW_CUR_MODES(win);
    twi_image_t *image = &(win->image);

    if (!TWW_NO_ACS(win))
    {
        top_left = TWT_ACS_ULCORNER(win->terminal);
        top = TWT_ACS_HLINE(win->terminal);
        top_right = TWT_ACS_URCORNER(win->terminal);
        right = TWT_ACS_VLINE(win->terminal);
        bottom_right = TWT_ACS_LRCORNER(win->terminal);
        bottom = TWT_ACS_HLINE(win->terminal);
        bottom_left = TWT_ACS_LLCORNER(win->terminal);
        left = TWT_ACS_VLINE(win->terminal);
        if (TWT_HAS_ACS(win->terminal))
            TWI_SET_MODES(image, original_mode | TWC_MODE_ACS);
    } else
    {
        top_left = TWC_BORDER_UPPER_LEFT(&image->border);
        top = TWC_BORDER_UPPER(&image->border);
        top_right = TWC_BORDER_UPPER_RIGHT(&image->border);
        right = TWC_BORDER_RIGHT(&image->border);
        bottom_right = TWC_BORDER_LOWER_RIGHT(&image->border);
        bottom = TWC_BORDER_LOWER(&image->border);
        bottom_left = TWC_BORDER_LOWER_LEFT(&image->border);
        left = TWC_BORDER_LEFT(&image->border);
    }

    /*
     * Should use TWI_ADDC instead of twi_putc 
     */
    /*
     * Draw top line 
     */
    twi_move_to(image, 0, 0);
    twi_putc(image, top_left);
    for (c = 0; c < TWI_COLS(image) - 2; ++c)
        twi_putc(image, top);
    twi_putc(image, top_right);

    /*
     * Draw side lines 
     */
    for (c = 0; c < TWI_LINES(image) - 2; ++c)
    {
        twi_move_to(image, c + 1, 0);
        twi_putc(image, left);
        twi_move_to(image, c + 1, TWI_COLS(image) - 1);
        twi_putc(image, right);
    }

    /*
     * Draw bottom line 
     */
    twi_move_to(image, TWI_LINES(image) - 1, 0);
    twi_putc(image, bottom_left);
    for (c = 0; c < TWI_COLS(image) - 2; ++c)
        twi_putc(image, bottom);
    twi_putc(image, bottom_right);

    /*
     * Restore original mode 
     */
    TWW_SET_MODES(win, original_mode);
}
