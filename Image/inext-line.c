#include "twintk-image.h"

void tw_inext_line(tw_image_t * image)
{
    if (image->cur_line == image->scroll_bottom)
    {
	/*
	 * Scroll screen image 
	 */
	if (TW_IAUTO_SCROLL(image))
	    tw_iscroll_forward(image, image->scroll_top, image->scroll_bottom);
    } else
	++image->cur_line;
    image->cur_col = 0;
}
