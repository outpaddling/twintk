#ifndef _TWINTK_IMAGE_H_
#define _TWINTK_IMAGE_H_

#ifdef  __cplusplus
extern "C" {
#endif

#ifndef _SYS_TERMIOS_H_
#include <termios.h>
#endif

#include "twintk-common.h"

// FIXME:
//  Bundle with the character to something like tw_char_t.
//  Currently using parallel arrays of char and tw_attr_t.
//  Move to a separate header with opaque structure and treat as a class.
typedef struct
{
    short mode;                 /* Underline, bright, etc. */
    char foreground;            /* Foreground color */
    char background;            /* Background color */
} tw_attr_t;

typedef struct tw_mode_llist tw_mode_llist_t;

// FIXME:
//  Move to a separate header with opaque structure and treat as a class.
struct tw_mode_llist
{
    struct termios mode;
    tw_mode_llist_t *next;
};

// FIXME:
//  Move to a separate header with opaque structure and treat as a class.
/* upper_left should be first and right_tee last to stay compatible
   with functions that loop through the structure */
typedef struct
{
    unsigned char upper_left;   /* Keep this one first for looping. */
    unsigned char upper;
    unsigned char upper_right;
    unsigned char right;
    unsigned char lower_right;
    unsigned char lower;
    unsigned char lower_left;
    unsigned char left;
    unsigned char divider;
    unsigned char left_tee;
    unsigned char right_tee;    /* Keep this one last for looping. */
} tw_border_t;

#define TW_BORDER_UPPER_LEFT(b)   ((b)->upper_left)
#define TW_BORDER_UPPER(b)        ((b)->upper)
#define TW_BORDER_UPPER_RIGHT(b)  ((b)->upper_right)
#define TW_BORDER_RIGHT(b)        ((b)->right)
#define TW_BORDER_LOWER_RIGHT(b)  ((b)->lower_right)
#define TW_BORDER_LOWER(b)        ((b)->lower)
#define TW_BORDER_LOWER_LEFT(b)   ((b)->lower_left)
#define TW_BORDER_LEFT(b)         ((b)->left)
#define TW_BORDER_DIVIDER(b)      ((b)->divider)
#define TW_BORDER_LEFT_TEE(b)     ((b)->left_tee)
#define TW_BORDER_RIGHT_TEE(b)    ((b)->right_tee)

typedef struct
{
    unsigned char **buff;       /* 2-D array for screen image */
    tw_attr_t **attr;

    int lines;                  /* terminal screen/window dimensions */
    int cols;

    int cur_line;               /* Cursor position */
    int cur_col;

    int scroll_top;             /* Scroll region */
    int scroll_bottom;

    tw_border_t border;         /* Border characters ASCII codes */
    tw_attr_t cur_attr;         /* Current color and attributes */
    boolean auto_scroll;        /* Scroll when bottom right reached */
    boolean insert_mode;        /* Enable insert mode */
    boolean wrap_on;            /* Enable wraparound right edge */
    boolean sub_image;          /* Image is a sub image */
} tw_image_t;

/**********************
 * Attributes & colors
 **********************/

/* Color */
#define TW_BLACK   0
#define TW_RED     1
#define TW_GREEN   2
#define TW_YELLOW  3
#define TW_BLUE    4
#define TW_MAGENTA 5
#define TW_CYAN    6
#define TW_WHITE   7

/* Window and image traits */
#define TW_IMAGE_PLAIN             0x0000
#define TW_IMAGE_NO_AUTO_SCROLL    0x0001
#define TW_IMAGE_NO_WRAP           0x0002
#define TW_IMAGE_INSERT_MODE       0x0004
#define TW_IMAGE_OUT_BORDER        0x0008
#define TW_IMAGE_IN_BORDER         0x0010
#define TW_IMAGE_SHADOW            0x0020
#define TW_IMAGE_NO_ACS            0x0040
#define TW_IMAGE_NO_COLOR          0x0080

#define TW_BOOL_TO_NO_AUTO_SCROLL(b)  ((b!=0)*TW_IMAGE_NO_AUTO_SCROLL)
#define TW_BOOL_TO_NO_WRAP(b)         ((b!=0)*TW_IMAGE_NO_WRAP)
#define TW_BOOL_TO_NO_ACS(b)          ((b!=0)*TW_IMAGE_NO_ACS)
#define TW_BOOL_TO_NO_COLOR(b)        ((b!=0)*TW_IMAGE_NO_COLOR)

/* Attributes.  draw_modes_bar() depends on TW_MODE_NORMAL being first and
   TW_MODE_HIGHLIGHT last */
#define TW_MODE_NORMAL      0x001
#define TW_MODE_BLINK       0x002
#define TW_MODE_REVERSE     0x004
#define TW_MODE_BRIGHT      0x008
#define TW_MODE_HALF_BRIGHT 0x010
#define TW_MODE_UNDERLINE   0x020
#define TW_MODE_STANDOUT    0x040
#define TW_MODE_HIGHLIGHT   0x080
#define TW_MODE_ACS         0x100

/*
 *  Bit masks for terminfo ncv (no color video capability).
 *  I.e. which attributes cannot be used with color.
 */
#define TW_NCV_STANDOUT      0x001
#define TW_NCV_UNDERLINE     0x002
#define TW_NCV_REVERSE       0x004
#define TW_NCV_BLINK         0x008
#define TW_NCV_DIM           0x010
#define TW_NCV_BOLD          0x020
#define TW_NCV_INVIS         0x040
#define TW_NCV_PROTECT       0x080
#define TW_NCV_ACS           0x100

/* Synonyms */
#define TW_MODE_BOLD        TW_MODE_BRIGHT
#define TW_MODE_DIM         TW_MODE_HALF_BRIGHT
#define TW_MODE_FLASH       TW_MODE_BLINK

/* Accessors, mutators */
#define TW_ISET_FOREGROUND(i,c)     ((i)->cur_attr.foreground = (c))
#define TW_ISET_BACKGROUND(i,c)     ((i)->cur_attr.background = (c))
#define TW_IFOREGROUND(i,line,col) ((i)->attr[line][col].foreground)
#define TW_IBACKGROUND(i,line,col) ((i)->attr[line][col].background)

#define TW_ICUR_FOREGROUND(i)      ((i)->cur_attr.foreground)
#define TW_ICUR_BACKGROUND(i)      ((i)->cur_attr.background)

#define TW_IADDC(i,l,c,ch)         ( (i)->buff[l][c] = ch,\
				  (i)->attr[l][c] = (i)->cur_attr )
#define TW_IHOME(i)                ((i)->cur_line=0, (i)->cur_col=0)
#define TW_IINSERT_MODE_ON(i)      ((i)->insert_mode)
#define TW_IMODES(i,line,col)      ((i)->attr[line][col].mode)
#define TW_IATTR(i,line,col)       ((i)->attr[line][col])
#define TW_ISET_MODES(i,m)         ((i)->cur_attr.mode = (m))
#define TW_ICUR_MODES(i)           ((i)->cur_attr.mode)
#define TW_ICUR_ATTR(i)            ((i)->cur_attr)
#define TW_ICHAR(i,line,col)       ((i)->buff[line][col])

#define TW_ICOLS(i)                ((i)->cols)
#define TW_ILINES(i)               ((i)->lines)
#define TW_ICUR_COL(i)             ((i)->cur_col)
#define TW_ICUR_LINE(i)            ((i)->cur_line)
#define TW_IFIND_CURSOR(i,l,c)     ((l) = (i)->cur_line, (c) = (i)->cur_col)
#define TW_ISCROLL_TOP(i)          ((i)->scroll_top)
#define TW_ISCROLL_BOTTOM(i)       ((i)->scroll_bottom)
#define TW_ISET_AUTO_SCROLL(i)     ((i)->auto_scroll = 1)
#define TW_IUNSET_AUTO_SCROLL(i)   ((i)->auto_scroll = 0)
#define TW_IAUTO_SCROLL(i)         ((i)->auto_scroll)
#define TW_IS_SUB_IMAGE(i)         ((i)->sub_image)

#include "twintk-image-protos.h"

#ifdef  __cplusplus
}
#endif

#endif  // #ifndef _TWINTK_IMAGE_H_
