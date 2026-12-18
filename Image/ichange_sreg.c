#include <stdio.h>
#include "twintk_image.h"

int ichange_scroll_region(image_t * image, int top, int bottom)
{
    if ((top < image->lines) && (bottom < image->lines))
    {
	image->scroll_top = top;
	image->scroll_bottom = bottom;
	return (SUCCESS);
    } else
    {
	fprintf(stderr, "Scroll region %u, %u is invalid.", top, bottom);
	return (FAILURE);
    }
}
