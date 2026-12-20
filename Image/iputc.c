#include "twintk-image.h"

void tw_iputc(tw_image_t * image, int ch)
{
    int line, col;

    /*
     * Advance cursor 
     */
    switch (ch)
    {
    case '\n':
	tw_inext_line(image);
	break;
    case '\r':
	image->cur_col = 0;
	break;
    case '\b':
	if (image->cur_col > 0)
	    --image->cur_col;
	break;
    default:
	TW_IFIND_CURSOR(image, line, col);
	TW_IADDC(image, line, col, ch);
	if (col == image->cols - 1)
	    tw_inext_line(image);
	else
	    ++image->cur_col;
    }
}
