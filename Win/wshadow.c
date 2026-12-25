#include "twintk.h"

void tw_wshadow(tw_win_t * win)
{
    if (!TW_WHAS_SHADOW(win))
    {
	fprintf(stderr, "shadow(): Window was not defined with a shadow.\n");
	return;
    }
    if (TW_THAS_DIM_MODE(win->terminal))
	tw_wdim_shadow(win);
    else if (TW_TCOLOR_TERM(win->terminal) && !TW_WNO_COLOR(win))
	tw_wblank_shadow(win);
    else if (TW_THAS_ACS(win->terminal))
	tw_wchecker_shadow(win);
    else
	tw_wblank_shadow(win);
}


/* Make shadow border */

void tw_wchecker_shadow(tw_win_t * win)
{
    tw_win_t *shadow_win = win->parent_win;
    tw_image_t *image = &win->parent_win->image;
    int c, shadow = TW_ACS_CKBOARD(win->terminal);
    int original_mode = TW_ICUR_MODES(image);

    if (!TW_WHAS_SHADOW(win))
    {
	fprintf(stderr,
	    "tw_wchecker_shadow(): Window was not defined with a shadow.\n");
	return;
    }

    /*
     * Underneath shadow 
     */
    /*
     * See-through corner 
     */
    tw_imove_to(image, TW_ILINES(image) - 1, 0);
    if (TW_TCOLOR_TERM(win->terminal) && !TW_WNO_COLOR(win))
    {
	TW_ISET_FOREGROUND(image, TW_TFOREGROUND(win->terminal,
	        TW_WSCREEN_LINE(shadow_win) + TW_WLINES(shadow_win) - 1,
	        TW_WSCREEN_COL(shadow_win)));
	TW_ISET_BACKGROUND(image, TW_TBACKGROUND(win->terminal,
	        TW_WSCREEN_LINE(shadow_win) + TW_WLINES(shadow_win) - 1,
	        TW_WSCREEN_COL(shadow_win)));
    } else
	TW_ISET_MODES(image, TW_TMODES(win->terminal,
                TW_WSCREEN_LINE(shadow_win) + TW_WLINES(shadow_win) - 1,
                TW_WSCREEN_COL(shadow_win)));
    tw_iputc(image, TW_TCHAR(win->terminal,
            TW_WSCREEN_LINE(shadow_win) + TW_WLINES(shadow_win) - 1,
            TW_WSCREEN_COL(shadow_win)));

    /*
     * Checker shadow 
     */
    if (TW_THAS_ACS(win->terminal))
	TW_ISET_MODES(image, /*TW_ICUR_MODES(image)| */ TW_MODE_ACS);
    else
	TW_ISET_MODES(image, TW_MODE_NORMAL);
    for (c = 0; c < TW_WCOLS(shadow_win) - 1; ++c)
    {
	tw_iputc(image, shadow);
    }
    TW_ISET_MODES(image, TW_MODE_NORMAL);

    /*
     * Side shadow 
     */
    /*
     * See-through corner 
     */
    tw_imove_to(image, 0, TW_WCOLS(shadow_win) - 1);
    if (TW_TCOLOR_TERM(win->terminal) && !TW_WNO_COLOR(win))
    {
	TW_ISET_FOREGROUND(image, TW_TFOREGROUND(win->terminal,
	        TW_WSCREEN_LINE(shadow_win),
	        TW_WSCREEN_COL(shadow_win) + TW_WCOLS(shadow_win) - 1));
	TW_ISET_BACKGROUND(image, TW_TBACKGROUND(win->terminal,
	        TW_WSCREEN_LINE(shadow_win),
	        TW_WSCREEN_COL(shadow_win) + TW_WCOLS(shadow_win) - 1));
    } else
	TW_ISET_MODES(image, TW_TMODES(win->terminal, TW_WSCREEN_LINE(shadow_win),
                TW_WSCREEN_COL(shadow_win) + TW_WCOLS(shadow_win) - 1));
    tw_iputc(image, TW_TCHAR(win->terminal, TW_WSCREEN_LINE(shadow_win),
            TW_WSCREEN_COL(shadow_win) + TW_WCOLS(shadow_win) - 1));

    /*
     * Shadow 
     */
    for (c = 0; c < TW_WLINES(shadow_win) - 2; ++c)
    {
	if (TW_TCOLOR_TERM(win->terminal) && !TW_WNO_COLOR(win))
	{
	    TW_ISET_FOREGROUND(image, TW_TFOREGROUND(win->terminal,
	            TW_WSCREEN_LINE(shadow_win) + 1 + c,
	            TW_WSCREEN_COL(shadow_win) + TW_WCOLS(shadow_win) - 1));
	    TW_ISET_BACKGROUND(image, TW_TBACKGROUND(win->terminal,
	            TW_WSCREEN_LINE(shadow_win) + 1 + c,
	            TW_WSCREEN_COL(shadow_win) + TW_WCOLS(shadow_win) - 1));
	} else
	    TW_ISET_MODES(image, TW_MODE_NORMAL);
	if (TW_THAS_ACS(win->terminal))
	    TW_ISET_MODES(image, TW_ICUR_MODES(image) | TW_MODE_ACS);
	tw_iaddc(image, c + 1, TW_WCOLS(shadow_win) - 1, shadow);
    }
    TW_ISET_MODES(image, original_mode);
}


/* Make shadow border */

void tw_wblank_shadow(tw_win_t * win)
{
    tw_win_t *shadow_win = win->parent_win;
    tw_image_t *image = &win->parent_win->image;
    int c, shadow = ' ', save_bg = TW_ICUR_BACKGROUND(image);
    int original_mode = TW_ICUR_MODES(image);

    if (!TW_WHAS_SHADOW(win))
    {
	fprintf(stderr,
	    "tw_wblank_shadow(): Window was not defined with a shadow.\n");
	return;
    }

    /*
     * Underneath shadow 
     */
    tw_imove_to(image, TW_WLINES(shadow_win) - 1, 0);
    tw_wmatch_term_ch(shadow_win, TW_WLINES(shadow_win) - 1, 0);
    tw_iputc(image, TW_TCHAR(win->terminal,
            TW_WSCREEN_LINE(shadow_win) + TW_WLINES(shadow_win) - 1,
            TW_WSCREEN_COL(shadow_win)));

    TW_ISET_MODES(image, TW_MODE_NORMAL);
    TW_ISET_BACKGROUND(image, TW_BLACK);
    for (c = 0; c < TW_WCOLS(shadow_win) - 1; ++c)
	tw_iputc(image, shadow);

    /*
     * Side shadow 
     */
    tw_imove_to(image, 0, TW_WCOLS(shadow_win) - 1);
    tw_wmatch_term_ch(shadow_win, 0, TW_WCOLS(shadow_win) - 1);
    tw_iputc(image, TW_TCHAR(win->terminal, TW_WSCREEN_LINE(shadow_win),
            TW_WSCREEN_COL(shadow_win) + TW_WCOLS(shadow_win) - 1));

    TW_ISET_MODES(image, TW_MODE_NORMAL);
    TW_ISET_BACKGROUND(image, TW_BLACK);
    for (c = 0; c < TW_WLINES(shadow_win) - 1; ++c)
	tw_iaddc(image, c + 1, TW_WCOLS(shadow_win) - 1, shadow);

    TW_ISET_MODES(image, original_mode);
    TW_ISET_BACKGROUND(image, save_bg);
}


void tw_wdim_shadow(tw_win_t * win)
{
    tw_win_t *shadow_win = win->parent_win;
    tw_image_t *image = &win->parent_win->image;
    tw_term_t *terminal = win->terminal;
    int c, tline, tcol;
    int original_mode = TW_ICUR_MODES(image);

    if (!TW_WHAS_SHADOW(win))
    {
	fprintf(stderr,
	    "tw_wdim_shadow(): Window was not defined with a shadow.\n");
	return;
    }

    /*
     * Underneath shadow 
     */
    tw_imove_to(image, TW_ILINES(image) - 1, 0);
    tw_wmatch_term_ch(shadow_win, TW_WLINES(shadow_win) - 1, 0);
    tw_iputc(image, TW_TCHAR(win->terminal,
            TW_WSCREEN_LINE(shadow_win) + TW_WLINES(shadow_win) - 1,
            TW_WSCREEN_COL(shadow_win)));
    TW_ISET_FOREGROUND(image, TW_WHITE);
    TW_ISET_BACKGROUND(image, TW_BLACK);
    tline = TW_WSCREEN_LINE(shadow_win) + TW_WLINES(shadow_win) - 1;
    for (c = 0; c < TW_WCOLS(shadow_win) - 1; ++c)
    {
	tcol = TW_WSCREEN_COL(shadow_win) + c + 1;
	TW_ISET_MODES(image, TW_IMODES(&terminal->image, tline, tcol) | TW_MODE_DIM);
	tw_iputc(image, TW_TCHAR(win->terminal, tline, tcol));
    }

    /*
     * Side shadow 
     */
    tw_imove_to(image, 0, TW_WCOLS(shadow_win) - 1);
    tw_wmatch_term_ch(shadow_win, 0, TW_WCOLS(shadow_win) - 1);
    tw_iputc(image, TW_TCHAR(win->terminal, TW_WSCREEN_LINE(shadow_win),
            TW_WSCREEN_COL(shadow_win) + TW_WCOLS(shadow_win) - 1));
    TW_ISET_FOREGROUND(image, TW_WHITE);
    TW_ISET_BACKGROUND(image, TW_BLACK);
    tcol = TW_WSCREEN_COL(shadow_win) + TW_WCOLS(shadow_win) - 1;
    for (c = 0; c < TW_WLINES(shadow_win) - 1; ++c)
    {
	tline = TW_WSCREEN_LINE(shadow_win) + c + 1;
	TW_ISET_MODES(image, TW_IMODES(&terminal->image, tline, tcol) | TW_MODE_DIM);
	tw_iaddc(image, c + 1, TW_WCOLS(shadow_win) - 1, TW_TCHAR(win->terminal,
	        tline, tcol));
    }
    TW_ISET_MODES(image, original_mode);
}


void tw_wmatch_term_ch(tw_win_t * win, int line, int col)
{
    line += TW_WSCREEN_LINE(win);
    col += TW_WSCREEN_COL(win);
    if (TW_TCOLOR_TERM(win->terminal) && !TW_WNO_COLOR(win))
    {
	TW_ISET_FOREGROUND(&win->image, TW_TFOREGROUND(win->terminal, line, col));
	TW_ISET_BACKGROUND(&win->image, TW_TBACKGROUND(win->terminal, line, col));
    }
    TW_ISET_MODES(&win->image, TW_TMODES(win->terminal, line, col));
}
