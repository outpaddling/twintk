#include <string.h>
#include "twintk-image.h"

void twi_scroll_reverse(twi_image_t * image, int topline, int bottomline)
{
    int l, c;
    unsigned char *tempbuff;
    twc_attr_t *tempattr;

    if (!TWI_S_SUB_IMAGE(image))
    {
	/*
	 * Scroll screen image 
	 */
	tempbuff = image->buff[bottomline];
	tempattr = image->attr[bottomline];
	for (l = bottomline; l > topline; --l)
	{
	    image->buff[l] = image->buff[l - 1];
	    image->attr[l] = image->attr[l - 1];
	}
	image->buff[topline] = tempbuff;
	image->attr[topline] = tempattr;
    } else
    {
	for (l = bottomline; l > topline; --l)
	{
	    memcpy(image->buff[l], image->buff[l - 1], image->cols);
	    memcpy(image->attr[l], image->attr[l - 1],
	        image->cols * sizeof(twc_attr_t));
	}
    }

    /*
     * Blank top line 
     */
    for (c = 0; c < image->cols; ++c)
    {
	image->buff[topline][c] = ' ';
	/*
	 * image->attr[topline][c] = image->cur_attr;
	 */
    }
}
