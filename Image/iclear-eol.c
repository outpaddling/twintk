#include "twintk-image.h"

void tw_iclear_eol(tw_image_t * image)
{
    int l = image->cur_line, c;

    /*
     * Clear screen image to end of line 
     */
    for (c = image->cur_col; c < image->cols; ++c)
	TW_IADDC(image, l, c, ' ');
}
