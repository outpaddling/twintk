#include "twintk_image.h"

void iputc(tw_image_t * image, int ch)
{
    int line, col;

    /*
     * Advance cursor 
     */
    switch (ch)
    {
    case '\n':
	inext_line(image);
	break;
    case '\r':
	image->cur_col = 0;
	break;
    case '\b':
	if (image->cur_col > 0)
	    --image->cur_col;
	break;
    default:
	IFIND_CURSOR(image, line, col);
	IADDC(image, line, col, ch);
	if (col == image->cols - 1)
	    inext_line(image);
	else
	    ++image->cur_col;
    }
}
