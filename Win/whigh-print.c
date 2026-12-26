#include <ctype.h>
#include "twintk.h"

/**************************************************************
 * Print a string in reverse video with characters preceded by
 * a '.' in normal text.
 **************************************************************/

void tww_high_print(tww_win_t * win, int fg, int bg, int hlfg, int hlbg, char *text)
{
    int c, ch;
    twt_term_t *terminal = win->terminal;
    twi_image_t *image = &win->image;

    if (TWT_COLOR_TERM(terminal) && !TWW_NO_COLOR(win))
    {
	TWI_SET_FOREGROUND(image, fg);
	TWI_SET_BACKGROUND(image, bg);
	for (c = 0; text[c] != '\0'; ++c)
	{
	    if (text[c] == '.')
	    {
		TWI_SET_FOREGROUND(image, hlfg);
		TWI_SET_BACKGROUND(image, hlbg);
		if (islower(ch = text[++c]))
		    ch = toupper(ch);
		twi_putc(image, ch);
		TWI_SET_FOREGROUND(image, fg);
		TWI_SET_BACKGROUND(image, bg);
	    } else
		twi_putc(image, text[c]);
	}
    } else
    {
	int mode;

	if (TWT_HAS_REVERSE_MODE(terminal))
	    mode = TWC_MODE_REVERSE;
	else
	    mode = TWC_MODE_HIGHLIGHT;

	TWI_SET_MODES(image, mode);
	for (c = 0; text[c] != '\0'; ++c)
	{
	    if (text[c] == '.')
	    {
		TWI_SET_MODES(image, TWC_MODE_BOLD);
		if (islower(ch = text[++c]))
		    ch = toupper(ch);
		twi_putc(image, ch);
		TWI_SET_MODES(image, mode);
	    } else
		twi_putc(image, text[c]);
	}
    }
}
