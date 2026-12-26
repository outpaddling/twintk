#include "twintk-image.h"

int twi_move_down(twi_image_t * image)
{
    if (TWI_CUR_LINE(image) < TWI_LINES(image) - 1)
    {
	++image->cur_line;
	return (TWC_SUCCESS);
    } else
	return (TWC_FAILURE);
}
