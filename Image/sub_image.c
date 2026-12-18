#include <stdlib.h>
#include "twintk_image.h"

void
sub_image(image_t * parent_image, image_t * image, int lines, int cols,
    int parent_line, int parent_col, int traits)
{
    int l;

    /*
     * Set up screen image buffer 
     */
    image->buff = MALLOC(lines, unsigned char *);

    image->attr = MALLOC(lines, attr_t *);
    for (l = 0; l < lines; ++l)
    {
	image->buff[l] = parent_image->buff[parent_line + l] + parent_col;
	image->attr[l] = parent_image->attr[parent_line + l] + parent_col;
    }
    init_image(image, lines, cols, traits);
    image->sub_image = 1;
}
