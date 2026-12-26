#include <stdio.h>
#include <stdlib.h>
#include "twintk-image.h"

void twi_del_image(twi_image_t * image, int subwin)
{
    int l;

    if (!subwin)
    {
	for (l = 0; l < TWI_LINES(image); ++l)
	{
	    free(image->buff[l]);
	    free(image->attr[l]);
	}
    }
    free(image->buff);
    free(image->attr);
}
