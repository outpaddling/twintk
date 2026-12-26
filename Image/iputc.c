#include "twintk-image.h"

void twi_putc(twi_image_t * image, int ch)
{
    int line, col;

    /*
     * Advance cursor 
     */
    switch (ch)
    {
    case '\n':
	twi_next_line(image);
	break;
    case '\r':
	image->cur_col = 0;
	break;
    case '\b':
	if (image->cur_col > 0)
	    --image->cur_col;
	break;
    default:
	TWI_FIND_CURSOR(image, line, col);
	TWI_ADDC(image, line, col, ch);
	if (col == image->cols - 1)
	    twi_next_line(image);
	else
	    ++image->cur_col;
    }
}
