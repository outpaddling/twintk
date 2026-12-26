#include "twintk-image.h"

int twi_move_up(twi_image_t * image)
{
    if (TWI_CUR_LINE(image) > 0)
    {
	--image->cur_line;
	return (TWC_SUCCESS);
    } else
	return (TWC_FAILURE);
}
