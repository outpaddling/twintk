#include <string.h>
#include "twintk.h"

tw_win_t *tw_wmenu(tw_term_t * terminal, int row, int col, char *text[],
    tw_border_t * border, int no_acs, int no_color, int foreground,
    int background, int hl_foreground, int hl_background)
{
    tw_win_t *win;
    int s, lines, c, len, maxlen, cur_modes, flags = TW_IMAGE_NO_AUTO_SCROLL | TW_IMAGE_SHADOW;
    tw_image_t *image;

    maxlen = strlen(text[0]);

    /*
     *  FIXME: Make menus scrollable in case they are too tall for the
     *  terminal.  For now just truncate the menu to fit by checking TW_TLINES.
     */
    for (lines = 0; (*text[lines] != '\0') &&
        (lines < TW_TLINES(terminal) - row - 3); ++lines)
    {
	if ((len = strlen(text[lines])) > maxlen)
	    maxlen = len - 1;
    }

    if (no_color)
	flags |= TW_IMAGE_NO_COLOR;
    if (no_acs)
	flags |= TW_IMAGE_NO_ACS;
    if ((win =
            tw_wnew_win(terminal, lines + 2, maxlen + 4, row, col,
                flags)) == NULL)
	return NULL;

    tw_wset_attr(win, TW_MODE_REVERSE, foreground, background,
        TW_MODE_BOLD, hl_foreground, hl_background);
    tw_wshadow(win);
    TW_WSET_BORDER(win, *border);

    if (win != NULL)
    {
	image = &win->image;
	if (TW_TCOLOR_TERM(terminal) && !no_color)
	{
	    TW_ISET_FOREGROUND(image, foreground);
	    TW_ISET_BACKGROUND(image, background);
	    /*
	     * Normal 
	     */
	    tw_wdraw_border(win);
	} else
	{
	    /*
	     * Reverse 
	     */
	    if (TW_THAS_REVERSE_MODE(terminal))
		TW_WSET_MODES(win, TW_MODE_REVERSE);        /* Also for tw_iputc below */
	    else
		TW_WSET_MODES(win, TW_MODE_HIGHLIGHT);
	    tw_wdraw_border(win);
	}

	for (s = 0; s < lines; ++s)
	{
	    // FIXME: Change '1' to something descriptive throughout
	    if (*text[s] == *TW_WHLINE)
	    {
		if (TW_THAS_ACS(terminal) && !no_acs)
		{
		    tw_imove_to(image, s + 1, 0);
		    cur_modes = TW_ICUR_MODES(image);
		    TW_ISET_MODES(image, cur_modes | TW_MODE_ACS);
		    tw_iputc(image, TW_ACS_LTEE(terminal));
		    for (c = 0; c < TW_WCOLS(win) - 2; ++c)
			tw_iputc(image, TW_ACS_HLINE(terminal));
		    tw_iputc(image, TW_ACS_RTEE(terminal));
		    TW_ISET_MODES(image, cur_modes);
		} else
		{
		    tw_imove_to(image, s + 1, 0);
		    tw_iputc(image, TW_BORDER_LEFT_TEE(border));
		    for (c = 0; c < TW_WCOLS(win) - 2; ++c)
			tw_iputc(image, TW_BORDER_DIVIDER(border));
		    tw_iputc(image, TW_BORDER_RIGHT_TEE(border));
		}
	    } else
	    {
		char *text_start;

		tw_imove_to(image, s + 1, 1);
		tw_iputc(image, ' ');
		if (memcmp(text[s], "SUBMENU", 7) == 0)
		    text_start = text[s] + 8;
		else
		    text_start = text[s];

		tw_whigh_print(win, foreground, background,
		    hl_foreground, hl_background, text_start);
		for (c = strlen(text_start); c < maxlen + 1; ++c)
		    tw_iputc(image, ' ');
		if (memcmp(text[s], "SUBMENU", 7) == 0)
		    tw_iputc(image, '>');
		else
		    tw_iputc(image, ' ');
	    }
	}
	TW_WREDRAW_WIN(win);
    }
    return (win);
}
