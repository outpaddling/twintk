#include "twintk_image.h"

int tw_imove_left(tw_image_t * image)
{
    if (TW_ICUR_COL(image) > 0)
    {
	--image->cur_col;
	return (TW_SUCCESS);
    } else
	return (TW_FAILURE);
}
