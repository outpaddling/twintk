#include "twintk_image.h"

void init_image(image_t * image, int lines, int cols, int traits)
{
    /*
     * Initialize screen control variables 
     */
    image->cur_line = image->cur_col = 0;
    image->scroll_top = 0;
    image->scroll_bottom = lines - 1;
    image->lines = lines;
    image->cols = cols;

    /*
     * Initialize to normal video cur_attr 
     */
    /*
     * Force first tset_*ground to send magic sequences 
     */
    /*
     * If it thinks the current color = requested, it won't 
     */
    image->cur_attr.foreground = WHITE;
    image->cur_attr.background = BLACK;
    image->cur_attr.mode = NORMAL_MODE;

    /*
     * Set traits 
     */
    image->wrap_on = !(traits & NO_WRAP);
    image->insert_mode = traits & INSERT_MODE;
    image->auto_scroll = !(traits & NO_AUTO_SCROLL);
}
