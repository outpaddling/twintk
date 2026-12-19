#include "twintk_image.h"

int imove_down(tw_image_t * image)
{
    if (ICUR_LINE(image) < ILINES(image) - 1)
    {
	++image->cur_line;
	return (TW_SUCCESS);
    } else
	return (TW_FAILURE);
}
