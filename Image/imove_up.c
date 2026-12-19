#include "twintk_image.h"

int imove_up(tw_image_t * image)
{
    if (ICUR_LINE(image) > 0)
    {
	--image->cur_line;
	return (TW_SUCCESS);
    } else
	return (TW_FAILURE);
}
