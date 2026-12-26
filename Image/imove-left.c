#include "twintk-image.h"

int twi_move_left(twi_image_t * image)
{
    if (TWI_CUR_COL(image) > 0)
    {
	--image->cur_col;
	return (TWC_SUCCESS);
    } else
	return (TWC_FAILURE);
}
