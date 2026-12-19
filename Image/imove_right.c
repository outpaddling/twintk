#include "twintk_image.h"

int imove_right(tw_image_t * image)
{
    if (ICUR_COL(image) < ICOLS(image) - 1)
    {
	++image->cur_col;
	return (TW_SUCCESS);
    } else
	return (TW_FAILURE);
}
