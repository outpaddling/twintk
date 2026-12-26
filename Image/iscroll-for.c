#include <string.h>
#include "twintk-image.h"

void twi_scroll_forward(twi_image_t * image, int topline, int bottomline)
{
    int l, c;
    unsigned char *tempbuff;
    twc_attr_t *tempattr;

    if (!TWI_S_SUB_IMAGE(image))
    {
	/*
	 * Scroll screen image 
	 */
	tempbuff = image->buff[topline];
	tempattr = image->attr[topline];
	for (l = topline; l < bottomline; ++l)
	{
	    image->buff[l] = image->buff[l + 1];
	    image->attr[l] = image->attr[l + 1];
	}
	image->buff[bottomline] = tempbuff;
	image->attr[bottomline] = tempattr;
    } else
    {
	/*
	 * Scroll screen image 
	 */
	for (l = topline; l < bottomline; ++l)
	{
	    memcpy(image->buff[l], image->buff[l + 1], image->cols);
	    memcpy(image->attr[l], image->attr[l + 1],
	        image->cols * sizeof(twc_attr_t));
	}
    }

    /*
     * Blank bottom line 
     */
    for (c = 0; c < image->cols; ++c)
    {
	image->buff[bottomline][c] = ' ';
	image->attr[bottomline][c] = image->cur_attr;
    }
}
