#include "twintk_image.h"

int imove_left(image_t * image)
{
    if (ICUR_COL(image) > 0)
    {
	--image->cur_col;
	return (SUCCESS);
    } else
	return (FAILURE);
}
