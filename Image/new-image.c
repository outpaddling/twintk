#include <stdio.h>
#include <stdlib.h>
#include "twintk-image.h"

void tw_new_image(tw_image_t * image, int lines, int cols, int traits)
{
    int line;

    /*
     * Set up screen image buffer 
     */
    image->buff = TW_MALLOC(lines, unsigned char *);

    if (image->buff == NULL)
    {
        fprintf(stderr, "tw_new_image(): Cannot allocate %d line image array.\n",
            lines);
        exit(1);
    }
    image->attr = TW_MALLOC(lines, tw_attr_t *);
    if (image->attr == NULL)
    {
        fprintf(stderr,
            "tw_new_image(): Cannot allocate screen attribute array.\n");
        exit(1);
    }

    /*
     * Allocate lines 
     */
    for (line = 0; line < lines; ++line)
    {
        image->buff[line] = TW_MALLOC(cols, unsigned char);

        if (image->buff[line] == NULL)
        {
            fprintf(stderr, "tw_new_image(): Cannot allocate screen buffer.\n");
            exit(1);
        }
        image->attr[line] = TW_MALLOC(cols, tw_attr_t);
        if (image->attr[line] == NULL)
        {
            fprintf(stderr, "tw_new_image(): Cannot allocate screen buffer.\n");
            exit(1);
        }
    }
    tw_init_image(image, lines, cols, traits);
    image->sub_image = 0;
}
