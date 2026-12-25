#include "twintk.h"

void tw_wouter_border(tw_win_t * win)
{
    int c, c2, l, ul = 201, up = 205, ur = 187, ri = 186, ll = 200, lo =
        205, lr = 188, le = 186;
    int original_mode;
    tw_image_t *image = &(win->image);

    TW_WSYNC_COLORS(win);
    tw_wsync_modes(win);
    original_mode = TW_TCUR_MODES(win->terminal);

    /*
     * Set border characters 
     */
    if (!TW_WNO_ACS(win))
    {
        ul = TW_ACS_ULCORNER(win->terminal);
        up = TW_ACS_HLINE(win->terminal);
        ur = TW_ACS_URCORNER(win->terminal);
        ri = TW_ACS_VLINE(win->terminal);
        lr = TW_ACS_LRCORNER(win->terminal);
        lo = TW_ACS_HLINE(win->terminal);
        ll = TW_ACS_LLCORNER(win->terminal);
        le = TW_ACS_VLINE(win->terminal);
        if (TW_THAS_ACS(win->terminal))
            tw_tset_modes(win->terminal, TW_MODE_ACS | original_mode);
    } else
    {
        ul = TW_BORDER_UPPER_LEFT(&image->border);
        up = TW_BORDER_UPPER(&image->border);
        ur = TW_BORDER_UPPER_RIGHT(&image->border);
        ri = TW_BORDER_RIGHT(&image->border);
        lr = TW_BORDER_LOWER_RIGHT(&image->border);
        lo = TW_BORDER_LOWER(&image->border);
        ll = TW_BORDER_LOWER_LEFT(&image->border);
        le = TW_BORDER_LEFT(&image->border);
    }

    /*
     * Top border 
     */
    if (win->screen_line > 0)
    {
        if (win->screen_col > 0)
        {
            tw_tmove_to(win->terminal, win->screen_line - 1, win->screen_col - 1);
            tw_tputc(win->terminal, ul);
        } else
            tw_tmove_to(win->terminal, win->screen_line - 1, 0);
        for (c = 0; c < win->view_cols; ++c)
            tw_tputc(win->terminal, up);
        if (win->screen_col + TW_WCOLS(win) < TW_TCOLS(win->terminal))
            tw_tputc(win->terminal, ur);
    }

    /*
     * Left border 
     */
    c = win->screen_col - 1;
    c2 = win->screen_col + TW_WCOLS(win);
    if (c >= 0)
    {
        for (l = 0; l < TW_WLINES(win); ++l)
        {
            tw_tmove_to(win->terminal, win->screen_line + l, c);
            tw_tputc(win->terminal, le);
            if (c2 < TW_TCOLS(win->terminal))
            {
                tw_tmove_to(win->terminal, win->screen_line + l, c2);
                tw_tputc(win->terminal, ri);
            }
        }
    }

    /*
     * Right border 
     */
    if (c < TW_TCOLS(win->terminal))
    {
        for (l = 0; l < TW_WLINES(win); ++l)
        {
        }
    }

    /*
     * Bottom border 
     */
    if (win->screen_line + TW_WLINES(win) < TW_TLINES(win->terminal) - 1)
    {
        if (win->screen_col > 0)
        {
            tw_tmove_to(win->terminal, win->screen_line + TW_WLINES(win),
                win->screen_col - 1);
            tw_tputc(win->terminal, ll);
        } else
            tw_tmove_to(win->terminal, win->screen_line + TW_WLINES(win), 0);
        for (c = 0; c < win->view_cols; ++c)
            tw_tputc(win->terminal, lo);
        if (win->screen_col + TW_WCOLS(win) < TW_TCOLS(win->terminal))
            tw_tputc(win->terminal, lr);
    }

    tw_tset_modes(win->terminal, original_mode);
}
