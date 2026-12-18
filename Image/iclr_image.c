#include "twintk_image.h"

void iclear_image(image_t * image)
{
    int l, c;

    /*
     * Clear image 
     */
    for (l = 0; l < image->lines; ++l)
	for (c = 0; c < image->cols; ++c)
	    IADDC(image, l, c, ' ');
}
