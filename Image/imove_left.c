#include "twintk_image.h"

int imove_left(tw_image_t * image)
{
    if (ICUR_COL(image) > 0)
    {
	--image->cur_col;
	return (TW_SUCCESS);
    } else
	return (TW_FAILURE);
}
