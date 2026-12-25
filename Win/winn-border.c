#include "twintk.h"

void tw_wdraw_border(tw_win_t * win)
{
    int c, top_left, top, top_right, right,
        bottom_right, bottom, bottom_left, left;
    int original_mode = TW_WCUR_MODES(win);
    tw_image_t *image = &(win->image);

    if (!TW_WNO_ACS(win))
    {
        top_left = TW_ACS_ULCORNER(win->terminal);
        top = TW_ACS_HLINE(win->terminal);
        top_right = TW_ACS_URCORNER(win->terminal);
        right = TW_ACS_VLINE(win->terminal);
        bottom_right = TW_ACS_LRCORNER(win->terminal);
        bottom = TW_ACS_HLINE(win->terminal);
        bottom_left = TW_ACS_LLCORNER(win->terminal);
        left = TW_ACS_VLINE(win->terminal);
        if (TW_THAS_ACS(win->terminal))
            TW_ISET_MODES(image, original_mode | TW_MODE_ACS);
    } else
    {
        top_left = TW_BORDER_UPPER_LEFT(&image->border);
        top = TW_BORDER_UPPER(&image->border);
        top_right = TW_BORDER_UPPER_RIGHT(&image->border);
        right = TW_BORDER_RIGHT(&image->border);
        bottom_right = TW_BORDER_LOWER_RIGHT(&image->border);
        bottom = TW_BORDER_LOWER(&image->border);
        bottom_left = TW_BORDER_LOWER_LEFT(&image->border);
        left = TW_BORDER_LEFT(&image->border);
    }

    /*
     * Should use TW_IADDC instead of tw_iputc 
     */
    /*
     * Draw top line 
     */
    tw_imove_to(image, 0, 0);
    tw_iputc(image, top_left);
    for (c = 0; c < TW_ICOLS(image) - 2; ++c)
        tw_iputc(image, top);
    tw_iputc(image, top_right);

    /*
     * Draw side lines 
     */
    for (c = 0; c < TW_ILINES(image) - 2; ++c)
    {
        tw_imove_to(image, c + 1, 0);
        tw_iputc(image, left);
        tw_imove_to(image, c + 1, TW_ICOLS(image) - 1);
        tw_iputc(image, right);
    }

    /*
     * Draw bottom line 
     */
    tw_imove_to(image, TW_ILINES(image) - 1, 0);
    tw_iputc(image, bottom_left);
    for (c = 0; c < TW_ICOLS(image) - 2; ++c)
        tw_iputc(image, bottom);
    tw_iputc(image, bottom_right);

    /*
     * Restore original mode 
     */
    TW_WSET_MODES(win, original_mode);
}
