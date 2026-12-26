#include "twintk-image.h"

int twi_move_right(twi_image_t * image)
{
    if (TWI_CUR_COL(image) < TWI_COLS(image) - 1)
    {
	++image->cur_col;
	return (TWC_SUCCESS);
    } else
	return (TWC_FAILURE);
}
