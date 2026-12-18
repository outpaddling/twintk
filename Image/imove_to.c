#include <stdio.h>
#include "twintk_image.h"

int imove_to(image_t * image, int line, int col)
{
    if (((unsigned)line < image->lines) && ((unsigned)col < image->cols))
    {
	image->cur_line = line;
	image->cur_col = col;
	return (SUCCESS);
    } else
    {
	fprintf(stderr, "imove_to(): Line %u, Column %u is outside image.",
	    line, col);
	return (FAILURE);
    }
}
