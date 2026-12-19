#include "twintk_image.h"

void iputs(tw_image_t * image, char *str)
{
    while (*str)
	iputc(image, *str++);
}
