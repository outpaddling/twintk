#include "twintk-image.h"

int tw_imove_right(tw_image_t * image)
{
    if (TW_ICUR_COL(image) < TW_ICOLS(image) - 1)
    {
	++image->cur_col;
	return (TW_SUCCESS);
    } else
	return (TW_FAILURE);
}
