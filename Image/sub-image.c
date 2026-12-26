#include <stdlib.h>
#include "twintk-image.h"

void
twi_sub_image(twi_image_t * parent_image, twi_image_t * image, int lines, int cols,
    int parent_line, int parent_col, int traits)
{
    int l;

    /*
     * Set up screen image buffer 
     */
    image->buff = TWC_MALLOC(lines, unsigned char *);

    image->attr = TWC_MALLOC(lines, twc_attr_t *);
    for (l = 0; l < lines; ++l)
    {
        image->buff[l] = parent_image->buff[parent_line + l] + parent_col;
        image->attr[l] = parent_image->attr[parent_line + l] + parent_col;
    }
    twi_init_image(image, lines, cols, traits);
    image->sub_image = 1;
}
