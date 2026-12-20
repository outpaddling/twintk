#include "twintk-image.h"

void tw_clear_image(tw_image_t * image)
{
    int l, c;

    /*
     * Clear image 
     */
    for (l = 0; l < image->lines; ++l)
	for (c = 0; c < image->cols; ++c)
	    TW_IADDC(image, l, c, ' ');
}
