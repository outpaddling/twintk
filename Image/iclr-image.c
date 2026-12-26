#include "twintk-image.h"

void twi_clear_image(twi_image_t * image)
{
    int l, c;

    /*
     * Clear image 
     */
    for (l = 0; l < image->lines; ++l)
	for (c = 0; c < image->cols; ++c)
	    TWI_ADDC(image, l, c, ' ');
}
