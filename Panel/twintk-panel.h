#ifndef _TWINTK_PANEL_H_
#define _TWINTK_PANEL_H_

#ifdef  __cplusplus
extern "C" {
#endif

#include "twintk-win.h"

typedef enum { TWC_ENUM, TWC_STRING, TWC_CHAR, TWC_UCHAR, TWC_SHORT, TWC_USHORT,
	    TWC_INT, TWC_UINT, TWC_LONG, TWC_ULONG, TWC_LONG_LONG, TWC_ULONG_LONG,
	    TWC_FLOAT, TWC_DOUBLE, TWC_LONG_DOUBLE, TWC_MENU }   tw_data_t;

typedef union
{
    char                *string_ptr;
    short               *short_ptr;
    unsigned short      *ushort_ptr;
    int                 *int_ptr;
    unsigned int        *uint_ptr;
    long                *long_ptr;
    unsigned long       *ulong_ptr;
    long long           *llong_ptr;
    unsigned long long  *ullong_ptr;
    float               *float_ptr;
    double              *double_ptr;
    long double         *ldouble_ptr;
}   tw_datap_t;

/* Structure for input panels */
typedef struct
{
    // FIXME: Can fields of one panel actually be in different windows?
    tw_win_t    *win;           /* For tw_wget_menu() to list items in */
    int         line;
    int         col;
    tw_data_t   data_type;
    tw_wstr_t    string_type;
    char        *prompt;
    char        *help;
    int         string_len;
    int         field_len;
    union
    {
	short           short_min;
	unsigned short  ushort_min;
	int             int_min;
	unsigned int    uint_min;
	long            long_min;
	unsigned long   ulong_min;
	long long       llong_min;
	unsigned long long ullong_min;
	float           float_min;
	double          double_min;
	long double     ldouble_min;
    };
    union
    {
	short           short_max;
	unsigned short  ushort_max;
	int             int_max;
	unsigned int    uint_max;
	long            long_max;
	unsigned long   ulong_max;
	long long       llong_max;
	unsigned long long ullong_max;
	float           float_max;
	double          double_max;
	long double     ldouble_max;
    };
    char        **enum_list;    /* List of strings for enumerated input */
    tw_datap_t  data;           /* Points to actual input variables */
    tw_datap_t  temp_data;      /* Temporary data in case of cancel */
}   tw_field_t;

#define     TWC_PANEL_INIT  { 0, 0, NULL }
#define     TW_NEXT_FIELD(panel)   ((panel)->fields + (panel)->count++)
#define     TW_RESET_PANEL(panel)  ((panel)->count = 0)

#define TW_LAST_FIELD(s)    ((s)&0xff)  /* Index of field when exited */
#define TW_EXIT_KEY(s)      ((s)>>8)    /* Which key exited screen_input() */

/* Constants for tw_get_pathname */
#define TWC_SPEC_LEN        28
#define TWC_MAX_FILENAMES   2000
#define TWC_ST_LEN          54
#define TWC_MAX_SPECS       20

/* Input panel - array of fields */
typedef struct
{
    int         count;
    int         array_size;
    tw_field_t  *fields;
}   tw_panel_t;

#include "twintk-panel-protos.h"

#ifdef  __cplusplus
}
#endif

#endif  // #ifndef __H_
