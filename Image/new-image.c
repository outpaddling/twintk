#include <stdio.h>
#include <stdlib.h>
#include "twintk-image.h"

void twi_new_image(twi_image_t * image, int lines, int cols, int traits)
{
    int line;

    /*
     * Set up screen image buffer 
     */
    image->buff = TWC_MALLOC(lines, unsigned char *);

    if (image->buff == NULL)
    {
        fprintf(stderr, "twi_new_image(): Cannot allocate %d line image array.\n",
            lines);
        exit(1);
    }
    image->attr = TWC_MALLOC(lines, twc_attr_t *);
    if (image->attr == NULL)
    {
        fprintf(stderr,
            "twi_new_image(): Cannot allocate screen attribute array.\n");
        exit(1);
    }

    /*
     * Allocate lines 
     */
    for (line = 0; line < lines; ++line)
    {
        image->buff[line] = TWC_MALLOC(cols, unsigned char);

        if (image->buff[line] == NULL)
        {
            fprintf(stderr, "twi_new_image(): Cannot allocate screen buffer.\n");
            exit(1);
        }
        image->attr[line] = TWC_MALLOC(cols, twc_attr_t);
        if (image->attr[line] == NULL)
        {
            fprintf(stderr, "twi_new_image(): Cannot allocate screen buffer.\n");
            exit(1);
        }
    }
    twi_init_image(image, lines, cols, traits);
    image->sub_image = 0;
}
