#include <stdio.h>
#include "twintk-image.h"

int twi_move_to(twi_image_t * image, int line, int col)
{
    if (((unsigned)line < image->lines) && ((unsigned)col < image->cols))
    {
	image->cur_line = line;
	image->cur_col = col;
	return (TWC_SUCCESS);
    } else
    {
	fprintf(stderr, "twi_move_to(): Line %u, Column %u is outside image.",
	    line, col);
	return (TWC_FAILURE);
    }
}
