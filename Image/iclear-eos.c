#include "twintk-image.h"

void twi_clear_eos(twi_image_t * image)
{
    int l, c;

    c = image->cur_col;
    for (l = image->cur_line; l < image->lines; ++l)
    {
	while (c < image->cols)
	{
	    TWI_ADDC(image, l, c, ' ');
	    ++c;
	}
	c = 0;
    }
}
