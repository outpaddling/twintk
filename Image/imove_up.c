#include "twintk_image.h"

int imove_up(image_t * image)
{
    if (ICUR_LINE(image) > 0)
    {
	--image->cur_line;
	return (SUCCESS);
    } else
	return (FAILURE);
}
