#include "twintk_image.h"

int tw_imove_up(tw_image_t * image)
{
    if (TW_ICUR_LINE(image) > 0)
    {
	--image->cur_line;
	return (TW_SUCCESS);
    } else
	return (TW_FAILURE);
}
