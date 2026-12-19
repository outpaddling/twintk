#include "twintk_image.h"

void iclear_eol(tw_image_t * image)
{
    int l = image->cur_line, c;

    /*
     * Clear screen image to end of line 
     */
    for (c = image->cur_col; c < image->cols; ++c)
	IADDC(image, l, c, ' ');
}
