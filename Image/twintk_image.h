#ifndef _SYS_TERMIOS_H_
#include <termios.h>
#endif

#define __IMAGE_H__

#define TW_SUCCESS 0
#define TW_FAILURE -1

#ifndef MIN
#define MIN(a,b)    ((a) < (b) ? (a) : (b))
#endif

#ifndef TW_MALLOC
#define TW_MALLOC(nelem,type)   (type *)malloc(nelem*sizeof(type))
#endif

#ifndef TW_REALLOC
#define TW_REALLOC(ptr,nelem,type) ((type *)realloc((ptr),(nelem)*sizeof(type)))
#endif

#ifndef TW_FALSE
#define TW_FALSE 0
#endif

#ifndef TW_TRUE
#define TW_TRUE -1     /* All bits 1 */
#endif

typedef int boolean;

typedef struct
{   
    short  mode;           /* Underline, bright, etc. */
    char   foreground;     /* Foreground color */
    char   background;     /* Background color */
}   tw_attr_t;

typedef struct tw_node_st tw_node_t;

struct tw_node_st
{   
    struct termios  mode;
    tw_node_t          *next;
};

/* upper_left should be first and right_tee last to stay compatible
   with functions that loop through the structure */
typedef struct
{
    unsigned char   upper_left;     /* Keep this one first for looping. */
    unsigned char   upper;
    unsigned char   upper_right;
    unsigned char   right;
    unsigned char   lower_right;
    unsigned char   lower;
    unsigned char   lower_left;
    unsigned char   left;
    unsigned char   divider;
    unsigned char   left_tee;
    unsigned char   right_tee;      /* Keep this one last for looping. */
}   tw_border_t;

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
    unsigned char   **buff;     /* 2-D array for screen image */
    tw_attr_t          **attr;

    int    lines;               /* terminal screen/window dimensions */
    int    cols;
    
    int    cur_line;            /* Cursor position */
    int    cur_col;
    
    int    scroll_top;          /* Scroll region */
    int    scroll_bottom;

    tw_border_t    border;         /* Border characters ASCII codes */
    tw_attr_t      cur_attr;       /* Current color and attributes */
    boolean     auto_scroll;    /* Scroll when bottom right reached */
    boolean     insert_mode;    /* Enable insert mode */
    boolean     wrap_on;        /* Enable wraparound right edge */
    boolean     sub_image;      /* Image is a sub image */
}   tw_image_t;

extern int TERM_DEBUG;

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
#define TW_MODE_NORMAL      0x0001
#define TW_MODE_BLINK       0x0002
#define TW_MODE_REVERSE     0x0004
#define TW_MODE_BRIGHT      0x0008
#define TW_MODE_HALF_BRIGHT 0x0010
#define TW_MODE_UNDERLINE   0x0020
#define TW_MODE_STANDOUT    0x0040
#define TW_MODE_HIGHLIGHT   0x0080
#define TW_MODE_ACS         0x0100

/* Bit masks for terminfo ncv (no color video capability) */
#define TW_NCV_STANDOUT      0x01
#define TW_NCV_UNDERLINE     0x02
#define TW_NCV_REVERSE       0x04
#define TW_NCV_BLINK         0x08
#define TW_NCV_DIM           0x10
#define TW_NCV_BOLD          0x20
#define TW_NCV_INVIS         0x40
#define TW_NCV_PROTECT       0x80
#define TW_NCV_ACS           0x100

/* Synonyms */
#define TW_MODE_BOLD        TW_MODE_BRIGHT
#define TW_MODE_DIM         TW_MODE_HALF_BRIGHT
#define TW_MODE_FLASH       TW_MODE_BLINK

#define ISET_FOREGROUND(i,c)     ((i)->cur_attr.foreground = (c))
#define ISET_BACKGROUND(i,c)     ((i)->cur_attr.background = (c))
#define IFOREGROUND(i,line,col) ((i)->attr[line][col].foreground)
#define IBACKGROUND(i,line,col) ((i)->attr[line][col].background)

#define ICUR_FOREGROUND(i)      ((i)->cur_attr.foreground)
#define ICUR_BACKGROUND(i)      ((i)->cur_attr.background)

#define IADDC(i,l,c,ch)         ( (i)->buff[l][c] = ch,\
				  (i)->attr[l][c] = (i)->cur_attr )
#define IHOME(i)                ((i)->cur_line=0, (i)->cur_col=0)
#define IINSERT_MODE_ON(i)      ((i)->insert_mode)
#define IMODES(i,line,col)      ((i)->attr[line][col].mode)
#define IATTR(i,line,col)       ((i)->attr[line][col])
#define ISET_MODES(i,m)         ((i)->cur_attr.mode = (m))
#define ICUR_MODES(i)           ((i)->cur_attr.mode)
#define ICUR_ATTR(i)            ((i)->cur_attr)
#define ICHAR(i,line,col)       ((i)->buff[line][col])

#define ICOLS(i)                ((i)->cols)
#define ILINES(i)               ((i)->lines)
#define ICUR_COL(i)             ((i)->cur_col)
#define ICUR_LINE(i)            ((i)->cur_line)
#define IFIND_CURSOR(i,l,c)     ((l) = (i)->cur_line, (c) = (i)->cur_col)
#define ISCROLL_TOP(i)          ((i)->scroll_top)
#define ISCROLL_BOTTOM(i)       ((i)->scroll_bottom)
#define ISET_AUTO_SCROLL(i)     ((i)->auto_scroll = 1)
#define IUNSET_AUTO_SCROLL(i)   ((i)->auto_scroll = 0)
#define IAUTO_SCROLL(i)         ((i)->auto_scroll)
#define IS_SUB_IMAGE(i)         ((i)->sub_image)

/* ti_del_image.c */
void ti_del_image (tw_image_t *image, int subwin);

/* iaddc.c */
void iaddc (tw_image_t *image, int l, int c, int ch);

/* ichange_sreg.c */
int ichange_scroll_region (tw_image_t *image, int top, int bottom);

/* iclear_eol.c */
void iclear_eol (tw_image_t *image);

/* iclear_eos.c */
void iclear_eos (tw_image_t *image);

/* iclr_image.c */
void iclear_image (tw_image_t *image);

/* idelete_ch.c */
void idelete_ch (tw_image_t *image);

/* idump.c */
void idump (tw_image_t *image);

/* iinsert_ch.c */
void iinsert_ch (tw_image_t *image, int ch);

/* imove_down.c */
int imove_down (tw_image_t *image);

/* imove_left.c */
int imove_left (tw_image_t *image);

/* imove_right.c */
int imove_right (tw_image_t *image);

/* imove_to.c */
int imove_to (tw_image_t *image, int line, int col);

/* imove_up.c */
int imove_up (tw_image_t *image);

/* inext_line.c */
void inext_line (tw_image_t *image);

/* init_image.c */
void init_image (tw_image_t *image, int lines, int cols, int traits);

/* iputc.c */
void iputc (tw_image_t *image, int ch);

/* iputs.c */
void iputs (tw_image_t *image, char *str);

/* iscroll_for.c */
void iscroll_forward (tw_image_t *image, int topline, int bottomline);

/* iscroll_rev.c */
void iscroll_reverse (tw_image_t *image, int topline, int bottomline);

/* new_image.c */
void new_image (tw_image_t *image, int lines, int cols, int traits);

/* sub_image.c */
void sub_image (tw_image_t *parent_image, tw_image_t *image, int lines, int cols, int parent_line, int parent_col, int traits);
