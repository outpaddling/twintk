#include "twintk-image.h"

int tw_imove_down(tw_image_t * image)
{
    if (TW_ICUR_LINE(image) < TW_ILINES(image) - 1)
    {
	++image->cur_line;
	return (TW_SUCCESS);
    } else
	return (TW_FAILURE);
}
