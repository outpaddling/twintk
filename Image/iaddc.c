#include "twintk_image.h"

void iaddc(image_t * image, int l, int c, int ch)
{
    image->buff[l][c] = ch;
    image->attr[l][c] = image->cur_attr;
}
