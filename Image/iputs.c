#include "twintk-image.h"

void tw_iputs(tw_image_t * image, char *str)
{
    while (*str)
	tw_iputc(image, *str++);
}
