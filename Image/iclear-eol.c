#include "twintk-image.h"

void twi_clear_eol(twi_image_t * image)
{
    int l = image->cur_line, c;

    /*
     * Clear screen image to end of line 
     */
    for (c = image->cur_col; c < image->cols; ++c)
	TWI_ADDC(image, l, c, ' ');
}
