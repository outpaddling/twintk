#include "twintk_image.h"

int imove_right(image_t * image)
{
    if (ICUR_COL(image) < ICOLS(image) - 1)
    {
	++image->cur_col;
	return (SUCCESS);
    } else
	return (FAILURE);
}
