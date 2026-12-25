#ifndef _TWINTK_PANEL_H_
#define _TWINTK_PANEL_H_

#ifdef  __cplusplus
extern "C" {
#endif

#include "twintk-win.h"

typedef enum { TW_PENUM, TW_PSTRING, TW_PCHAR, TW_PUCHAR, TW_PSHORT, TW_PUSHORT,
	    TW_PINT, TW_PUINT, TW_PLONG, TW_PULONG, TW_PLONG_LONG, TW_PULONG_LONG,
	    TW_PFLOAT, TW_PDOUBLE, TW_PLONG_DOUBLE, TW_PMENU }   tw_pdata_t;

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
}   tw_pdatap_t;

/* Structure for input panels */
typedef struct
{
    // FIXME: Can fields of one panel actually be in different windows?
    tw_win_t    *win;           /* For tw_wget_menu() to list items in */
    int         line;
    int         col;
    tw_pdata_t   data_type;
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
    tw_pdatap_t  data;           /* Points to actual input variables */
    tw_pdatap_t  temp_data;      /* Temporary data in case of cancel */
}   tw_pfield_t;

#define     TW_PPANEL_INIT  { 0, 0, NULL }
#define     TW_PNEXT_FIELD(panel)   ((panel)->fields + (panel)->count++)
#define     TW_PRESET_PANEL(panel)  ((panel)->count = 0)

#define TW_PLAST_FIELD(s)    ((s)&0xff)  /* Index of field when exited */
#define TW_PEXIT_KEY(s)      ((s)>>8)    /* Which key exited screen_input() */

/* Constants for tw_pget_pathname */
#define TW_PSPEC_LEN        28
#define TW_PMAX_FILENAMES   2000
#define TW_PST_LEN          54
#define TW_PMAX_SPECS       20

/* Input panel - array of fields */
typedef struct
{
    int         count;
    int         array_size;
    tw_pfield_t  *fields;
}   tw_panel_t;

#include "twintk-panel-protos.h"

#ifdef  __cplusplus
}
#endif

#endif  // #ifndef __H_
