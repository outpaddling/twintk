#include <stdio.h>
#include "twintk_image.h"

int tw_imove_to(tw_image_t * image, int line, int col)
{
    if (((unsigned)line < image->lines) && ((unsigned)col < image->cols))
    {
	image->cur_line = line;
	image->cur_col = col;
	return (TW_SUCCESS);
    } else
    {
	fprintf(stderr, "tw_imove_to(): Line %u, Column %u is outside image.",
	    line, col);
	return (TW_FAILURE);
    }
}
