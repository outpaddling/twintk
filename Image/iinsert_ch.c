#include <string.h>
#include "twintk_image.h"

void iinsert_ch(tw_image_t * image, int ch)
{
    int line, col;
    unsigned char *curchar;
    tw_attr_t *curattr;

    IFIND_CURSOR(image, line, col);
    curchar = &(image->buff[line][col]);
    curattr = &(image->attr[line][col]);
    memmove(curchar + 1, curchar, (image->cols - col - 1) * sizeof(char));
    memmove(curattr + 1, curattr, (image->cols - col - 1) * sizeof(tw_attr_t));
    iputc(image, ch);
}
