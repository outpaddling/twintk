#include "twintk-image.h"

void twi_next_line(twi_image_t * image)
{
    if (image->cur_line == image->scroll_bottom)
    {
	/*
	 * Scroll screen image 
	 */
	if (TWI_AUTO_SCROLL(image))
	    twi_scroll_forward(image, image->scroll_top, image->scroll_bottom);
    } else
	++image->cur_line;
    image->cur_col = 0;
}
