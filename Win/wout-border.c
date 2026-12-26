#include "twintk.h"

void tww_outer_border(tww_win_t * win)
{
    int c, c2, l, ul = 201, up = 205, ur = 187, ri = 186, ll = 200, lo =
        205, lr = 188, le = 186;
    int original_mode;
    twi_image_t *image = &(win->image);

    TWW_SYNC_COLORS(win);
    tww_sync_modes(win);
    original_mode = TWT_CUR_MODES(win->terminal);

    /*
     * Set border characters 
     */
    if (!TWW_NO_ACS(win))
    {
        ul = TWT_ACS_ULCORNER(win->terminal);
        up = TWT_ACS_HLINE(win->terminal);
        ur = TWT_ACS_URCORNER(win->terminal);
        ri = TWT_ACS_VLINE(win->terminal);
        lr = TWT_ACS_LRCORNER(win->terminal);
        lo = TWT_ACS_HLINE(win->terminal);
        ll = TWT_ACS_LLCORNER(win->terminal);
        le = TWT_ACS_VLINE(win->terminal);
        if (TWT_HAS_ACS(win->terminal))
            twt_set_modes(win->terminal, TWC_MODE_ACS | original_mode);
    } else
    {
        ul = TWC_BORDER_UPPER_LEFT(&image->border);
        up = TWC_BORDER_UPPER(&image->border);
        ur = TWC_BORDER_UPPER_RIGHT(&image->border);
        ri = TWC_BORDER_RIGHT(&image->border);
        lr = TWC_BORDER_LOWER_RIGHT(&image->border);
        lo = TWC_BORDER_LOWER(&image->border);
        ll = TWC_BORDER_LOWER_LEFT(&image->border);
        le = TWC_BORDER_LEFT(&image->border);
    }

    /*
     * Top border 
     */
    if (win->screen_line > 0)
    {
        if (win->screen_col > 0)
        {
            twt_move_to(win->terminal, win->screen_line - 1, win->screen_col - 1);
            twt_putc(win->terminal, ul);
        } else
            twt_move_to(win->terminal, win->screen_line - 1, 0);
        for (c = 0; c < win->view_cols; ++c)
            twt_putc(win->terminal, up);
        if (win->screen_col + TWW_COLS(win) < TWT_COLS(win->terminal))
            twt_putc(win->terminal, ur);
    }

    /*
     * Left border 
     */
    c = win->screen_col - 1;
    c2 = win->screen_col + TWW_COLS(win);
    if (c >= 0)
    {
        for (l = 0; l < TWW_LINES(win); ++l)
        {
            twt_move_to(win->terminal, win->screen_line + l, c);
            twt_putc(win->terminal, le);
            if (c2 < TWT_COLS(win->terminal))
            {
                twt_move_to(win->terminal, win->screen_line + l, c2);
                twt_putc(win->terminal, ri);
            }
        }
    }

    /*
     * Right border 
     */
    if (c < TWT_COLS(win->terminal))
    {
        for (l = 0; l < TWW_LINES(win); ++l)
        {
        }
    }

    /*
     * Bottom border 
     */
    if (win->screen_line + TWW_LINES(win) < TWT_LINES(win->terminal) - 1)
    {
        if (win->screen_col > 0)
        {
            twt_move_to(win->terminal, win->screen_line + TWW_LINES(win),
                win->screen_col - 1);
            twt_putc(win->terminal, ll);
        } else
            twt_move_to(win->terminal, win->screen_line + TWW_LINES(win), 0);
        for (c = 0; c < win->view_cols; ++c)
            twt_putc(win->terminal, lo);
        if (win->screen_col + TWW_COLS(win) < TWT_COLS(win->terminal))
            twt_putc(win->terminal, lr);
    }

    twt_set_modes(win->terminal, original_mode);
}
