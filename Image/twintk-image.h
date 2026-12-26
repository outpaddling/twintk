#ifndef _TWINTK_IMAGE_H_
#define _TWINTK_IMAGE_H_

#ifdef  __cplusplus
extern "C" {
#endif

#ifndef _SYS_TERMIOS_H_
#include <termios.h>
#endif

#include "twintk-common.h"

typedef struct
{
    unsigned char **buff;       /* 2-D array for screen image */
    twc_attr_t **attr;

    int lines;                  /* terminal screen/window dimensions */
    int cols;

    int cur_line;               /* Cursor position */
    int cur_col;

    int scroll_top;             /* Scroll region */
    int scroll_bottom;

    twc_border_t border;         /* Border characters ASCII codes */
    twc_attr_t cur_attr;         /* Current color and attributes */
    twc_boolean auto_scroll;        /* Scroll when bottom right reached */
    twc_boolean insert_mode;        /* Enable insert mode */
    twc_boolean wrap_on;            /* Enable wraparound right edge */
    twc_boolean sub_image;          /* Image is a sub image */
} twi_image_t;

/* Window and image traits */
#define TWI_PLAIN             0x0000
#define TWI_NO_AUTO_SCROLL    0x0001
#define TWI_NO_WRAP           0x0002
#define TWI_INSERT_MODE       0x0004
#define TWI_OUT_BORDER        0x0008
#define TWI_IN_BORDER         0x0010
#define TWI_SHADOW            0x0020
#define TWI_NO_ACS            0x0040
#define TWI_NO_COLOR          0x0080

#define TWI_BOOL_TO_NO_AUTO_SCROLL(b)  ((b!=0)*TWI_NO_AUTO_SCROLL)
#define TWI_BOOL_TO_NO_WRAP(b)         ((b!=0)*TWI_NO_WRAP)
#define TWI_BOOL_TO_NO_ACS(b)          ((b!=0)*TWI_NO_ACS)
#define TWI_BOOL_TO_NO_COLOR(b)        ((b!=0)*TWI_NO_COLOR)

/* Accessors, mutators */
#define TWI_SET_FOREGROUND(i,c)     ((i)->cur_attr.foreground = (c))
#define TWI_SET_BACKGROUND(i,c)     ((i)->cur_attr.background = (c))
#define TWI_FOREGROUND(i,line,col) ((i)->attr[line][col].foreground)
#define TWI_BACKGROUND(i,line,col) ((i)->attr[line][col].background)

#define TWI_CUR_FOREGROUND(i)      ((i)->cur_attr.foreground)
#define TWI_CUR_BACKGROUND(i)      ((i)->cur_attr.background)

#define TWI_ADDC(i,l,c,ch)         ( (i)->buff[l][c] = ch,\
				  (i)->attr[l][c] = (i)->cur_attr )
#define TWI_HOME(i)                ((i)->cur_line=0, (i)->cur_col=0)
#define TWI_INSERT_MODE_ON(i)      ((i)->insert_mode)
#define TWI_MODES(i,line,col)      ((i)->attr[line][col].mode)
#define TWI_ATTR(i,line,col)       ((i)->attr[line][col])
#define TWI_SET_MODES(i,m)         ((i)->cur_attr.mode = (m))
#define TWI_CUR_MODES(i)           ((i)->cur_attr.mode)
#define TWI_CUR_ATTR(i)            ((i)->cur_attr)
#define TWI_CHAR(i,line,col)       ((i)->buff[line][col])

#define TWI_COLS(i)                ((i)->cols)
#define TWI_LINES(i)               ((i)->lines)
#define TWI_CUR_COL(i)             ((i)->cur_col)
#define TWI_CUR_LINE(i)            ((i)->cur_line)
#define TWI_FIND_CURSOR(i,l,c)     ((l) = (i)->cur_line, (c) = (i)->cur_col)
#define TWI_SCROLL_TOP(i)          ((i)->scroll_top)
#define TWI_SCROLL_BOTTOM(i)       ((i)->scroll_bottom)
#define TWI_SET_AUTO_SCROLL(i)     ((i)->auto_scroll = 1)
#define TWI_UNSET_AUTO_SCROLL(i)   ((i)->auto_scroll = 0)
#define TWI_AUTO_SCROLL(i)         ((i)->auto_scroll)
#define TWI_S_SUB_IMAGE(i)         ((i)->sub_image)

#include "twintk-image-protos.h"

#ifdef  __cplusplus
}
#endif

#endif  // #ifndef _TWINTK_IMAGE_H_
