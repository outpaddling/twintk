#include <string.h>
#include "twintk-image.h"

void twi_delete_ch(twi_image_t * image)
{
    int line = image->cur_line, col = image->cur_col, lastcol = image->cols;
    unsigned char *curchar;
    twc_attr_t *curattr;

    lastcol = image->cols - 1;
    curchar = &(image->buff[line][col]);
    curattr = &(image->attr[line][col]);
    memmove(curchar, curchar + 1, (lastcol - col) * sizeof(char));
    memmove(curattr, curattr + 1, (lastcol - col) * sizeof(twc_attr_t));
    image->buff[line][lastcol] = ' ';
    image->attr[line][lastcol] = image->cur_attr;
}
