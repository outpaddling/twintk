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
    boolean     tw_sub_image;      /* Image is a sub image */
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
#define TW_IS_SUB_IMAGE(i)         ((i)->tw_sub_image)

/* tw_idel_image.c */
void tw_idel_image (tw_image_t *image, int subwin);

/* tw_iaddc.c */
void tw_iaddc (tw_image_t *image, int l, int c, int ch);

/* ichange_sreg.c */
int tw_ichange_scroll_region (tw_image_t *image, int top, int bottom);

/* tw_iclear_eol.c */
void tw_iclear_eol (tw_image_t *image);

/* tw_iclear_eos.c */
void tw_iclear_eos (tw_image_t *image);

/* iclr_image.c */
void tw_iclear_image (tw_image_t *image);

/* tw_idelete_ch.c */
void tw_idelete_ch (tw_image_t *image);

/* tw_idump.c */
void tw_idump (tw_image_t *image);

/* tw_iinsert_ch.c */
void tw_iinsert_ch (tw_image_t *image, int ch);

/* tw_imove_down.c */
int tw_imove_down (tw_image_t *image);

/* tw_imove_left.c */
int tw_imove_left (tw_image_t *image);

/* tw_imove_right.c */
int tw_imove_right (tw_image_t *image);

/* tw_imove_to.c */
int tw_imove_to (tw_image_t *image, int line, int col);

/* tw_imove_up.c */
int tw_imove_up (tw_image_t *image);

/* tw_inext_line.c */
void tw_inext_line (tw_image_t *image);

/* tw_init_image.c */
void tw_init_image (tw_image_t *image, int lines, int cols, int traits);

/* tw_iputc.c */
void tw_iputc (tw_image_t *image, int ch);

/* tw_iputs.c */
void tw_iputs (tw_image_t *image, char *str);

/* iscroll_for.c */
void tw_iscroll_forward (tw_image_t *image, int topline, int bottomline);

/* iscroll_rev.c */
void tw_iscroll_reverse (tw_image_t *image, int topline, int bottomline);

/* tw_new_image.c */
void tw_new_image (tw_image_t *image, int lines, int cols, int traits);

/* tw_sub_image.c */
void tw_sub_image (tw_image_t *parent_image, tw_image_t *image, int lines, int cols, int parent_line, int parent_col, int traits);
