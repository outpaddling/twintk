#include "twintk_image.h"

void iclear_eos(tw_image_t * image)
{
    int l, c;

    c = image->cur_col;
    for (l = image->cur_line; l < image->lines; ++l)
    {
	while (c < image->cols)
	{
	    IADDC(image, l, c, ' ');
	    ++c;
	}
	c = 0;
    }
}
