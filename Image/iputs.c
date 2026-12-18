#include "twintk_image.h"

void iputs(image_t * image, char *str)
{
    while (*str)
	iputc(image, *str++);
}
