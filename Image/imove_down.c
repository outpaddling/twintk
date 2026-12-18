#include "twintk_image.h"

int imove_down(image_t * image)
{
    if (ICUR_LINE(image) < ILINES(image) - 1)
    {
	++image->cur_line;
	return (SUCCESS);
    } else
	return (FAILURE);
}
