#include "twintk-image.h"

void twi_puts(tw_image_t * image, char *str)
{
    while (*str)
	twi_putc(image, *str++);
}
