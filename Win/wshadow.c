#include "twintk.h"

void tww_shadow(tww_win_t * win)
{
    if (!TWW_HAS_SHADOW(win))
    {
	fprintf(stderr, "shadow(): Window was not defined with a shadow.\n");
	return;
    }
    if (TWT_HAS_DIM_MODE(win->terminal))
	tww_dim_shadow(win);
    else if (TWT_COLOR_TERM(win->terminal) && !TWW_NO_COLOR(win))
	tww_blank_shadow(win);
    else if (TWT_HAS_ACS(win->terminal))
	tww_checker_shadow(win);
    else
	tww_blank_shadow(win);
}


/* Make shadow border */

void tww_checker_shadow(tww_win_t * win)
{
    tww_win_t *shadow_win = win->parent_win;
    twi_image_t *image = &win->parent_win->image;
    int c, shadow = TWT_ACS_CKBOARD(win->terminal);
    int original_mode = TWI_CUR_MODES(image);

    if (!TWW_HAS_SHADOW(win))
    {
	fprintf(stderr,
	    "tww_checker_shadow(): Window was not defined with a shadow.\n");
	return;
    }

    /*
     * Underneath shadow 
     */
    /*
     * See-through corner 
     */
    twi_move_to(image, TWI_LINES(image) - 1, 0);
    if (TWT_COLOR_TERM(win->terminal) && !TWW_NO_COLOR(win))
    {
	TWI_SET_FOREGROUND(image, TWT_FOREGROUND(win->terminal,
	        TWW_SCREEN_LINE(shadow_win) + TWW_LINES(shadow_win) - 1,
	        TWW_SCREEN_COL(shadow_win)));
	TWI_SET_BACKGROUND(image, TWT_BACKGROUND(win->terminal,
	        TWW_SCREEN_LINE(shadow_win) + TWW_LINES(shadow_win) - 1,
	        TWW_SCREEN_COL(shadow_win)));
    } else
	TWI_SET_MODES(image, TWT_MODES(win->terminal,
                TWW_SCREEN_LINE(shadow_win) + TWW_LINES(shadow_win) - 1,
                TWW_SCREEN_COL(shadow_win)));
    twi_putc(image, TWT_CHAR(win->terminal,
            TWW_SCREEN_LINE(shadow_win) + TWW_LINES(shadow_win) - 1,
            TWW_SCREEN_COL(shadow_win)));

    /*
     * Checker shadow 
     */
    if (TWT_HAS_ACS(win->terminal))
	TWI_SET_MODES(image, /*TWI_CUR_MODES(image)| */ TWC_MODE_ACS);
    else
	TWI_SET_MODES(image, TWC_MODE_NORMAL);
    for (c = 0; c < TWW_COLS(shadow_win) - 1; ++c)
    {
	twi_putc(image, shadow);
    }
    TWI_SET_MODES(image, TWC_MODE_NORMAL);

    /*
     * Side shadow 
     */
    /*
     * See-through corner 
     */
    twi_move_to(image, 0, TWW_COLS(shadow_win) - 1);
    if (TWT_COLOR_TERM(win->terminal) && !TWW_NO_COLOR(win))
    {
	TWI_SET_FOREGROUND(image, TWT_FOREGROUND(win->terminal,
	        TWW_SCREEN_LINE(shadow_win),
	        TWW_SCREEN_COL(shadow_win) + TWW_COLS(shadow_win) - 1));
	TWI_SET_BACKGROUND(image, TWT_BACKGROUND(win->terminal,
	        TWW_SCREEN_LINE(shadow_win),
	        TWW_SCREEN_COL(shadow_win) + TWW_COLS(shadow_win) - 1));
    } else
	TWI_SET_MODES(image, TWT_MODES(win->terminal, TWW_SCREEN_LINE(shadow_win),
                TWW_SCREEN_COL(shadow_win) + TWW_COLS(shadow_win) - 1));
    twi_putc(image, TWT_CHAR(win->terminal, TWW_SCREEN_LINE(shadow_win),
            TWW_SCREEN_COL(shadow_win) + TWW_COLS(shadow_win) - 1));

    /*
     * Shadow 
     */
    for (c = 0; c < TWW_LINES(shadow_win) - 2; ++c)
    {
	if (TWT_COLOR_TERM(win->terminal) && !TWW_NO_COLOR(win))
	{
	    TWI_SET_FOREGROUND(image, TWT_FOREGROUND(win->terminal,
	            TWW_SCREEN_LINE(shadow_win) + 1 + c,
	            TWW_SCREEN_COL(shadow_win) + TWW_COLS(shadow_win) - 1));
	    TWI_SET_BACKGROUND(image, TWT_BACKGROUND(win->terminal,
	            TWW_SCREEN_LINE(shadow_win) + 1 + c,
	            TWW_SCREEN_COL(shadow_win) + TWW_COLS(shadow_win) - 1));
	} else
	    TWI_SET_MODES(image, TWC_MODE_NORMAL);
	if (TWT_HAS_ACS(win->terminal))
	    TWI_SET_MODES(image, TWI_CUR_MODES(image) | TWC_MODE_ACS);
	twi_addc(image, c + 1, TWW_COLS(shadow_win) - 1, shadow);
    }
    TWI_SET_MODES(image, original_mode);
}


/* Make shadow border */

void tww_blank_shadow(tww_win_t * win)
{
    tww_win_t *shadow_win = win->parent_win;
    twi_image_t *image = &win->parent_win->image;
    int c, shadow = ' ', save_bg = TWI_CUR_BACKGROUND(image);
    int original_mode = TWI_CUR_MODES(image);

    if (!TWW_HAS_SHADOW(win))
    {
	fprintf(stderr,
	    "tww_blank_shadow(): Window was not defined with a shadow.\n");
	return;
    }

    /*
     * Underneath shadow 
     */
    twi_move_to(image, TWW_LINES(shadow_win) - 1, 0);
    tww_match_term_ch(shadow_win, TWW_LINES(shadow_win) - 1, 0);
    twi_putc(image, TWT_CHAR(win->terminal,
            TWW_SCREEN_LINE(shadow_win) + TWW_LINES(shadow_win) - 1,
            TWW_SCREEN_COL(shadow_win)));

    TWI_SET_MODES(image, TWC_MODE_NORMAL);
    TWI_SET_BACKGROUND(image, TWC_BLACK);
    for (c = 0; c < TWW_COLS(shadow_win) - 1; ++c)
	twi_putc(image, shadow);

    /*
     * Side shadow 
     */
    twi_move_to(image, 0, TWW_COLS(shadow_win) - 1);
    tww_match_term_ch(shadow_win, 0, TWW_COLS(shadow_win) - 1);
    twi_putc(image, TWT_CHAR(win->terminal, TWW_SCREEN_LINE(shadow_win),
            TWW_SCREEN_COL(shadow_win) + TWW_COLS(shadow_win) - 1));

    TWI_SET_MODES(image, TWC_MODE_NORMAL);
    TWI_SET_BACKGROUND(image, TWC_BLACK);
    for (c = 0; c < TWW_LINES(shadow_win) - 1; ++c)
	twi_addc(image, c + 1, TWW_COLS(shadow_win) - 1, shadow);

    TWI_SET_MODES(image, original_mode);
    TWI_SET_BACKGROUND(image, save_bg);
}


void tww_dim_shadow(tww_win_t * win)
{
    tww_win_t *shadow_win = win->parent_win;
    twi_image_t *image = &win->parent_win->image;
    twt_term_t *terminal = win->terminal;
    int c, tline, tcol;
    int original_mode = TWI_CUR_MODES(image);

    if (!TWW_HAS_SHADOW(win))
    {
	fprintf(stderr,
	    "tww_dim_shadow(): Window was not defined with a shadow.\n");
	return;
    }

    /*
     * Underneath shadow 
     */
    twi_move_to(image, TWI_LINES(image) - 1, 0);
    tww_match_term_ch(shadow_win, TWW_LINES(shadow_win) - 1, 0);
    twi_putc(image, TWT_CHAR(win->terminal,
            TWW_SCREEN_LINE(shadow_win) + TWW_LINES(shadow_win) - 1,
            TWW_SCREEN_COL(shadow_win)));
    TWI_SET_FOREGROUND(image, TWC_WHITE);
    TWI_SET_BACKGROUND(image, TWC_BLACK);
    tline = TWW_SCREEN_LINE(shadow_win) + TWW_LINES(shadow_win) - 1;
    for (c = 0; c < TWW_COLS(shadow_win) - 1; ++c)
    {
	tcol = TWW_SCREEN_COL(shadow_win) + c + 1;
	TWI_SET_MODES(image, TWI_MODES(&terminal->image, tline, tcol) | TWC_MODE_DIM);
	twi_putc(image, TWT_CHAR(win->terminal, tline, tcol));
    }

    /*
     * Side shadow 
     */
    twi_move_to(image, 0, TWW_COLS(shadow_win) - 1);
    tww_match_term_ch(shadow_win, 0, TWW_COLS(shadow_win) - 1);
    twi_putc(image, TWT_CHAR(win->terminal, TWW_SCREEN_LINE(shadow_win),
            TWW_SCREEN_COL(shadow_win) + TWW_COLS(shadow_win) - 1));
    TWI_SET_FOREGROUND(image, TWC_WHITE);
    TWI_SET_BACKGROUND(image, TWC_BLACK);
    tcol = TWW_SCREEN_COL(shadow_win) + TWW_COLS(shadow_win) - 1;
    for (c = 0; c < TWW_LINES(shadow_win) - 1; ++c)
    {
	tline = TWW_SCREEN_LINE(shadow_win) + c + 1;
	TWI_SET_MODES(image, TWI_MODES(&terminal->image, tline, tcol) | TWC_MODE_DIM);
	twi_addc(image, c + 1, TWW_COLS(shadow_win) - 1, TWT_CHAR(win->terminal,
	        tline, tcol));
    }
    TWI_SET_MODES(image, original_mode);
}


void tww_match_term_ch(tww_win_t * win, int line, int col)
{
    line += TWW_SCREEN_LINE(win);
    col += TWW_SCREEN_COL(win);
    if (TWT_COLOR_TERM(win->terminal) && !TWW_NO_COLOR(win))
    {
	TWI_SET_FOREGROUND(&win->image, TWT_FOREGROUND(win->terminal, line, col));
	TWI_SET_BACKGROUND(&win->image, TWT_BACKGROUND(win->terminal, line, col));
    }
    TWI_SET_MODES(&win->image, TWT_MODES(win->terminal, line, col));
}
