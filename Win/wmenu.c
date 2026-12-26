#include <string.h>
#include "twintk.h"

tww_win_t *tww_menu(twt_term_t * terminal, int row, int col, char *text[],
    twc_border_t * border, int no_acs, int no_color, int foreground,
    int background, int hl_foreground, int hl_background)
{
    tww_win_t *win;
    int s, lines, c, len, maxlen, cur_modes, flags = TWI_NO_AUTO_SCROLL | TWI_SHADOW;
    twi_image_t *image;

    maxlen = strlen(text[0]);

    /*
     *  FIXME: Make menus scrollable in case they are too tall for the
     *  terminal.  For now just truncate the menu to fit by checking TWT_LINES.
     */
    for (lines = 0; (*text[lines] != '\0') &&
        (lines < TWT_LINES(terminal) - row - 3); ++lines)
    {
	if ((len = strlen(text[lines])) > maxlen)
	    maxlen = len - 1;
    }

    if (no_color)
	flags |= TWI_NO_COLOR;
    if (no_acs)
	flags |= TWI_NO_ACS;
    if ((win =
            tww_new_win(terminal, lines + 2, maxlen + 4, row, col,
                flags)) == NULL)
	return NULL;

    tww_set_attr(win, TWC_MODE_REVERSE, foreground, background,
        TWC_MODE_BOLD, hl_foreground, hl_background);
    tww_shadow(win);
    TWW_SET_BORDER(win, *border);

    if (win != NULL)
    {
	image = &win->image;
	if (TWT_COLOR_TERM(terminal) && !no_color)
	{
	    TWI_SET_FOREGROUND(image, foreground);
	    TWI_SET_BACKGROUND(image, background);
	    /*
	     * Normal 
	     */
	    tww_draw_border(win);
	} else
	{
	    /*
	     * Reverse 
	     */
	    if (TWT_HAS_REVERSE_MODE(terminal))
		TWW_SET_MODES(win, TWC_MODE_REVERSE);        /* Also for twi_putc below */
	    else
		TWW_SET_MODES(win, TWC_MODE_HIGHLIGHT);
	    tww_draw_border(win);
	}

	for (s = 0; s < lines; ++s)
	{
	    // FIXME: Change '1' to something descriptive throughout
	    if (*text[s] == *TWW_HLINE)
	    {
		if (TWT_HAS_ACS(terminal) && !no_acs)
		{
		    twi_move_to(image, s + 1, 0);
		    cur_modes = TWI_CUR_MODES(image);
		    TWI_SET_MODES(image, cur_modes | TWC_MODE_ACS);
		    twi_putc(image, TWT_ACS_LTEE(terminal));
		    for (c = 0; c < TWW_COLS(win) - 2; ++c)
			twi_putc(image, TWT_ACS_HLINE(terminal));
		    twi_putc(image, TWT_ACS_RTEE(terminal));
		    TWI_SET_MODES(image, cur_modes);
		} else
		{
		    twi_move_to(image, s + 1, 0);
		    twi_putc(image, TWC_BORDER_LEFT_TEE(border));
		    for (c = 0; c < TWW_COLS(win) - 2; ++c)
			twi_putc(image, TWC_BORDER_DIVIDER(border));
		    twi_putc(image, TWC_BORDER_RIGHT_TEE(border));
		}
	    } else
	    {
		char *text_start;

		twi_move_to(image, s + 1, 1);
		twi_putc(image, ' ');
		if (memcmp(text[s], "SUBMENU", 7) == 0)
		    text_start = text[s] + 8;
		else
		    text_start = text[s];

		tww_high_print(win, foreground, background,
		    hl_foreground, hl_background, text_start);
		for (c = strlen(text_start); c < maxlen + 1; ++c)
		    twi_putc(image, ' ');
		if (memcmp(text[s], "SUBMENU", 7) == 0)
		    twi_putc(image, '>');
		else
		    twi_putc(image, ' ');
	    }
	}
	TWW_REDRAW_WIN(win);
    }
    return (win);
}
