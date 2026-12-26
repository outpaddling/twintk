#ifndef _TWINTK_COMMON_H_
#define _TWINTK_COMMON_H_

#ifdef  __cplusplus
extern "C" {
#endif

#define TWC_MIN(a,b)    ((a) < (b) ? (a) : (b))
#define TWC_MAX(a,b)    ((a) > (b) ? (a) : (b))
#define TWC_ABS(a)      ((a) > 0 ? (a) : -(a))
#define TWC_CEIL(x) (int)((x)+1.0)
#define TWC_SWAP(x)     ( (x<<8) | ((unsigned short)x >> 8 ))
#define TWC_ODD(x)      ( (x) % 2 )

#define TWC_MALLOC(nelem,type)   (type *)malloc(nelem*sizeof(type))
#define TWC_REALLOC(ptr,nelem,type) ((type *)realloc((ptr),(nelem)*sizeof(type)))

#define TWC_FALSE 0
#define TWC_TRUE -1              /* All bits 1 */

#define TWC_SUCCESS 0
#define TWC_FAILURE -1

typedef int twc_boolean;

// FIXME:
//  Bundle with the character to something like tw_char_t.
//  Currently using parallel arrays of char and twc_attr_t.
//  Move to a separate header with opaque structure and treat as a class.
typedef struct
{
    short mode;                 /* Underline, bright, etc. */
    char foreground;            /* Foreground color */
    char background;            /* Background color */
} twc_attr_t;

typedef struct twc_mode_list twc_mode_list_t;

// FIXME:
//  Move to a separate header with opaque structure and treat as a class.
struct twc_mode_list
{
    struct termios mode;
    twc_mode_list_t *next;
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
} twc_border_t;

#define TWC_BORDER_UPPER_LEFT(b)   ((b)->upper_left)
#define TWC_BORDER_UPPER(b)        ((b)->upper)
#define TWC_BORDER_UPPER_RIGHT(b)  ((b)->upper_right)
#define TWC_BORDER_RIGHT(b)        ((b)->right)
#define TWC_BORDER_LOWER_RIGHT(b)  ((b)->lower_right)
#define TWC_BORDER_LOWER(b)        ((b)->lower)
#define TWC_BORDER_LOWER_LEFT(b)   ((b)->lower_left)
#define TWC_BORDER_LEFT(b)         ((b)->left)
#define TWC_BORDER_DIVIDER(b)      ((b)->divider)
#define TWC_BORDER_LEFT_TEE(b)     ((b)->left_tee)
#define TWC_BORDER_RIGHT_TEE(b)    ((b)->right_tee)

/* Color */
#define TWC_BLACK   0
#define TWC_RED     1
#define TWC_GREEN   2
#define TWC_YELLOW  3
#define TWC_BLUE    4
#define TWC_MAGENTA 5
#define TWC_CYAN    6
#define TWC_WHITE   7

/* Attributes.  draw_modes_bar() depends on TWC_MODE_NORMAL being first and
   TWC_MODE_HIGHLIGHT last */
#define TWC_MODE_NORMAL      0x001
#define TWC_MODE_BLINK       0x002
#define TWC_MODE_REVERSE     0x004
#define TWC_MODE_BRIGHT      0x008
#define TWC_MODE_HALF_BRIGHT 0x010
#define TWC_MODE_UNDERLINE   0x020
#define TWC_MODE_STANDOUT    0x040
#define TWC_MODE_HIGHLIGHT   0x080
#define TWC_MODE_ACS         0x100

/*
 *  Bit masks for terminfo ncv (no color video capability).
 *  I.e. which attributes cannot be used with color.
 */
#define TWC_NCV_STANDOUT      0x001
#define TWC_NCV_UNDERLINE     0x002
#define TWC_NCV_REVERSE       0x004
#define TWC_NCV_BLINK         0x008
#define TWC_NCV_DIM           0x010
#define TWC_NCV_BOLD          0x020
#define TWC_NCV_INVIS         0x040
#define TWC_NCV_PROTECT       0x080
#define TWC_NCV_ACS           0x100

/* Synonyms */
#define TWC_MODE_BOLD        TWC_MODE_BRIGHT
#define TWC_MODE_DIM         TWC_MODE_HALF_BRIGHT
#define TWC_MODE_FLASH       TWC_MODE_BLINK

typedef enum { TWC_VERBATIM, TWC_CAPITALIZE, TWC_UPPER_CASE, TWC_LOWER_CASE,
	       TWC_SECURE
	     } twc_str_t;

#ifdef  __cplusplus
}
#endif

#endif  // #ifndef __H_
