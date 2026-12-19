#include <stdio.h>
#include "twintk_image.h"

int tw_ichange_scroll_region(tw_image_t * image, int top, int bottom)
{
    if ((top < image->lines) && (bottom < image->lines))
    {
	image->scroll_top = top;
	image->scroll_bottom = bottom;
	return (TW_SUCCESS);
    } else
    {
	fprintf(stderr, "Scroll region %u, %u is invalid.", top, bottom);
	return (TW_FAILURE);
    }
}
