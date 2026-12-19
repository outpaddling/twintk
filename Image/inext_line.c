#include "twintk_image.h"

void inext_line(tw_image_t * image)
{
    if (image->cur_line == image->scroll_bottom)
    {
	/*
	 * Scroll screen image 
	 */
	if (IAUTO_SCROLL(image))
	    iscroll_forward(image, image->scroll_top, image->scroll_bottom);
    } else
	++image->cur_line;
    image->cur_col = 0;
}
