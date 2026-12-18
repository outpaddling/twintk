#include <stdio.h>
#include <stdlib.h>
#include "twintk_image.h"

void new_image(image_t * image, int lines, int cols, int traits)
{
    int line;

    /*
     * Set up screen image buffer 
     */
    image->buff = MALLOC(lines, unsigned char *);

    if (image->buff == NULL)
    {
	fprintf(stderr, "new_image(): Cannot allocate %d line image array.\n",
	    lines);
	exit(1);
    }
    image->attr = MALLOC(lines, attr_t *);
    if (image->attr == NULL)
    {
	fprintf(stderr,
	    "new_image(): Cannot allocate screen attribute array.\n");
	exit(1);
    }

    /*
     * Allocate lines 
     */
    for (line = 0; line < lines; ++line)
    {
	image->buff[line] = MALLOC(cols, unsigned char);

	if (image->buff[line] == NULL)
	{
	    fprintf(stderr, "new_image(): Cannot allocate screen buffer.\n");
	    exit(1);
	}
	image->attr[line] = MALLOC(cols, attr_t);
	if (image->attr[line] == NULL)
	{
	    fprintf(stderr, "new_image(): Cannot allocate screen buffer.\n");
	    exit(1);
	}
    }
    init_image(image, lines, cols, traits);
    image->sub_image = 0;
}
