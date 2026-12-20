#include <stdio.h>
#include <stdlib.h>
#include "twintk-image.h"

void tw_del_image(tw_image_t * image, int subwin)
{
    int l;

    if (!subwin)
    {
	for (l = 0; l < TW_ILINES(image); ++l)
	{
	    free(image->buff[l]);
	    free(image->attr[l]);
	}
    }
    free(image->buff);
    free(image->attr);
}
