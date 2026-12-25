#include <ctype.h>
#include "twintk.h"

/**************************************************************
 * Print a string in reverse video with characters preceded by
 * a '.' in normal text.
 **************************************************************/

void tw_whigh_print(tw_win_t * win, int fg, int bg, int hlfg, int hlbg, char *text)
{
    int c, ch;
    tw_term_t *terminal = win->terminal;
    tw_image_t *image = &win->image;

    if (TW_TCOLOR_TERM(terminal) && !TW_WNO_COLOR(win))
    {
	TW_ISET_FOREGROUND(image, fg);
	TW_ISET_BACKGROUND(image, bg);
	for (c = 0; text[c] != '\0'; ++c)
	{
	    if (text[c] == '.')
	    {
		TW_ISET_FOREGROUND(image, hlfg);
		TW_ISET_BACKGROUND(image, hlbg);
		if (islower(ch = text[++c]))
		    ch = toupper(ch);
		tw_iputc(image, ch);
		TW_ISET_FOREGROUND(image, fg);
		TW_ISET_BACKGROUND(image, bg);
	    } else
		tw_iputc(image, text[c]);
	}
    } else
    {
	int mode;

	if (TW_THAS_REVERSE_MODE(terminal))
	    mode = TW_MODE_REVERSE;
	else
	    mode = TW_MODE_HIGHLIGHT;

	TW_ISET_MODES(image, mode);
	for (c = 0; text[c] != '\0'; ++c)
	{
	    if (text[c] == '.')
	    {
		TW_ISET_MODES(image, TW_MODE_BOLD);
		if (islower(ch = text[++c]))
		    ch = toupper(ch);
		tw_iputc(image, ch);
		TW_ISET_MODES(image, mode);
	    } else
		tw_iputc(image, text[c]);
	}
    }
}
