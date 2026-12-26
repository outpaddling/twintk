#include <stdio.h>
#include "twintk-image.h"

void twi_dump(twi_image_t * image)
{
    fprintf(stderr, "buff=%p\n,attr=%p\n", image->buff, image->attr);
    fprintf(stderr, "lines=%d\ncols=%d\ncur_line=%d\ncur_col=%d\n",
        image->lines, image->cols, image->cur_line, image->cur_col);
    fprintf(stderr, "scroll_top=%d\nscroll_bottom=%d\n",
        image->scroll_top, image->scroll_bottom);
    fprintf(stderr, "auto_scroll=%d\ninsert_mode=%d\nwrap_on=%d\n",
        image->auto_scroll, image->insert_mode, image->wrap_on);
}
