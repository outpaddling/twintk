#include <stdio.h>
#include "twintk-image.h"

int twi_change_scroll_region(twi_image_t * image, int top, int bottom)
{
    if ((top < image->lines) && (bottom < image->lines))
    {
	image->scroll_top = top;
	image->scroll_bottom = bottom;
	return (TWC_SUCCESS);
    } else
    {
	fprintf(stderr, "Scroll region %u, %u is invalid.", top, bottom);
	return (TWC_FAILURE);
    }
}
