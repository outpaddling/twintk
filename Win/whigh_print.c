#include <ctype.h>
#include "twintk.h"

/**************************************************************
 * Print a string in reverse video with characters preceded by
 * a '.' in normal text.
 **************************************************************/

void tw_high_print(win_t * win, int fg, int bg, int hlfg, int hlbg, char *text)
{
    int c, ch;
    term_t *terminal = win->terminal;
    tw_image_t *image = &win->image;

    if (TCOLOR_TERM(terminal) && !TW_NO_COLOR(win))
    {
	ISET_FOREGROUND(image, fg);
	ISET_BACKGROUND(image, bg);
	for (c = 0; text[c] != '\0'; ++c)
	{
	    if (text[c] == '.')
	    {
		ISET_FOREGROUND(image, hlfg);
		ISET_BACKGROUND(image, hlbg);
		if (islower(ch = text[++c]))
		    ch = toupper(ch);
		iputc(image, ch);
		ISET_FOREGROUND(image, fg);
		ISET_BACKGROUND(image, bg);
	    } else
		iputc(image, text[c]);
	}
    } else
    {
	int mode;

	if (THAS_REVERSE_MODE(terminal))
	    mode = TW_MODE_REVERSE;
	else
	    mode = TW_MODE_HIGHLIGHT;

	ISET_MODES(image, mode);
	for (c = 0; text[c] != '\0'; ++c)
	{
	    if (text[c] == '.')
	    {
		ISET_MODES(image, TW_MODE_BOLD);
		if (islower(ch = text[++c]))
		    ch = toupper(ch);
		iputc(image, ch);
		ISET_MODES(image, mode);
	    } else
		iputc(image, text[c]);
	}
    }
}
