#ifndef _TWINTK_WIN_H_
#define _TWINTK_WIN_H_

#define TWC_MAX_VIEW_COLS 256

#include "twintk-term.h"

typedef struct
{
    tw_attr_t      normal;
    tw_attr_t      highlight;
}   tw_win_attr_t;

/* Window stuff */
/* tw_win_t typedefed in direct.h for winlist */
struct tw_win
{                               /* Virtual screen image information */
    int     first_vis_line;     /* Position of view win on virtal win */
    int     first_vis_col;

    /* View window information */
    int     view_lines;         /* Size of view window */
    int     view_cols;
    int     screen_line;        /* Position of view window on screen */
    int     screen_col;

    tw_win_t   *parent_win;        /* Parent window if subwin, NULL otherwise */
    tw_win_t   *bscroll_bar;
    tw_win_t   *rscroll_bar;
    tw_win_t   *tscroll_bar;
    tw_win_t   *lscroll_bar;
    tw_term_t *terminal;           /* Link to parent terminal */
    int traits;            /* Window traits */
    tw_win_attr_t  win_attr;          /* Parameters to use for menus, etc. */
    tw_image_t image;
};

/* tw_get_item stuff */
#define TWC_HLINE           "\001"
#define TWC_OUTSIDE_WIN     -1
#define TWC_HIT_HLINE       -2
#define TWC_MENU_TEXT_LEN   30

/* Screen input stuff */
#define TWC_BUFF_LEN    256
#define TWC_BELL            '\007'
#define TWC_INVALID_DIGIT   -1
#define TWC_CLICK_MENU -2

/* tw_new_win() chooses screen_line and screen_col if given for line or col */
#define TWC_CENTER_WIN    32767

/* screen_input() related definitions */
#define TWC_INPUT_DONE     '\004'
#define TWC_INPUT_CANCEL   '\003'

#define TW_LAST_FIELD(s)    ((s)&0xff)  /* Index of field when exited */
#define TW_EXIT_KEY(s)      ((s)>>8)    /* Which key exited screen_input() */

#define TW_END_INPUT(c,e) ( (c==TW_KEY_ENTER) || (c=='\r') || (c=='\n') || \
			(c==16) || (c==TWC_INPUT_DONE) || \
			(c==TWC_INPUT_CANCEL) || (c == '\033') || \
			(c==TW_KEY_DOWN) || (c == TW_KEY_UP) || (c == '\t') ||\
			(c == TW_KEY_MOUSE) )

/* Column where centered string should begin */
#define TW_CENTER_STRING_COL(w,s)  ((unsigned)(TW_COLS(w) - strlen(s)) >> 1)

typedef enum { TWC_ENUM, TWC_STRING, TWC_CHAR, TWC_UCHAR, TWC_SHORT, TWC_USHORT,
	    TWC_INT, TWC_UINT, TWC_LONG, TWC_ULONG, TWC_LONG_LONG, TWC_ULONG_LONG,
	    TWC_FLOAT, TWC_DOUBLE, TWC_LONG_DOUBLE, TWC_MENU }   tw_data_t;
typedef enum { TWC_VERBATIM, TWC_CAPS, TWC_UPPER_CASE, TWC_LOWER_CASE, TWC_SECURE } tw_str_t;

/* Constants for tw_get_pathname */
#define TWC_SPEC_LEN        28
#define TWC_MAX_FILENAMES   2000
#define TWC_ST_LEN          54
#define TWC_MAX_SPECS       20

extern int TWC_WIN_DEBUG;

#define TW_COLS(win)              TW_ICOLS(&(win)->image)
#define TW_LINES(win)             TW_ILINES(&(win)->image)
#define TW_CUR_COL(win)           TW_ICUR_COL(&(win)->image)
#define TW_CUR_LINE(win)          TW_ICUR_LINE(&(win)->image)
#define TW_CUR_VIEW_COL(win)      ( TW_ICUR_COL(&(win)->image) \
				    - (win)->first_vis_col )
#define TW_CUR_VIEW_LINE(win)     ( TW_ICUR_LINE(&(win)->image) \
				    - (win)->first_vis_line )
#define TW_SCREEN_LINE(win)       (win)->screen_line
#define TW_SCREEN_COL(win)        (win)->screen_col
#define TW_SCREEN_CUR_LINE(win)   (TW_ICUR_LINE(&(win)->image) + (win)->screen_line )
#define TW_SCREEN_CUR_COL(win)    (TW_ICUR_COL(&(win)->image) + (win)->screen_col )
#define TW_VIEW_LINES(win)        (win)->view_lines
#define TW_VIEW_COLS(win)         (win)->view_cols
#define TW_FIND_CURSOR(win,l,c)   TW_IFIND_CURSOR(&(win)->image,l,c)

#define TW_SET_MODES(win,mode)    TW_ISET_MODES(&(win)->image,mode)
#define TW_CUR_MODES(win)         TW_ICUR_MODES(&(win)->image)
#define TW_CUR_FOREGROUND(win)    TW_ICUR_FOREGROUND(&(win)->image)
#define TW_CUR_BACKGROUND(win)    TW_ICUR_BACKGROUND(&(win)->image)
#define TW_CUR_ATTR(win)          TW_ICUR_ATTR(&(win)->image)

#define TW_CHAR(win,l,c)          TW_ICHAR(&(win)->image,l,c)
#define TW_ATTR(win,l,c)          TW_IATTR(&(win)->image,l,c)
#define TW_MODES(win,l,c)         TW_IMODES(&(win)->image,l,c)
#define TW_FOREGROUND(win,l,c)    IFOREGROUND(&(win)->image,l,c)
#define TW_BACKGROUND(win,l,c)    IBACKGROUND(&(win)->image,l,c)

#define TW_INSERT_MODE_ON(win)    TW_IINSERT_MODE_ON(&(win)->image)
#define TW_TTY_MODE_ON(win)       ITTY_MODE_ON(&(win)->image)

#define TW_SCROLL_TOP(win)        TW_ISCROLL_TOP(&(win)->image)
#define TW_SCROLL_BOTTOM(win)     TW_ISCROLL_BOTTOM(&(win)->image)
#define TW_SET_AUTO_SCROLL(win)   TW_ISET_AUTO_SCROLL(&(win)->image)
#define TW_UNSET_AUTO_SCROLL(win) TW_IUNSET_AUTO_SCROLL(&(win)->image)
#define TW_AUTO_SCROLL(win)       TW_IAUTO_SCROLL(&(win)->image)

#define TW_REDRAW_WIN(win)        if ( TW_HAS_SHADOW((win)) || TW_HAS_OUTBORDER((win)) )\
				    tw_redraw((win)->parent_win,0,0,TW_LINES((win)->parent_win)-1,TW_COLS((win)->parent_win)-1);\
				else\
				    tw_redraw((win),0,0,TW_LINES((win))-1,TW_COLS((win))-1)

#define TW_RESTORE_WIN(win)       if ( TW_HAS_SHADOW((win)) || TW_HAS_OUTBORDER((win)) )\
				    tw_restore((win)->parent_win,0,0,TW_LINES((win)->parent_win)-1,TW_COLS((win)->parent_win)-1);\
				else\
				    tw_restore((win),0,0,TW_LINES((win))-1,TW_COLS((win))-1)

#define TW_FLUSH_OUT(win)         TW_TFLUSH_OUT((win)->terminal)

/* Scroll bar stuff */
#define TW_HBAR_POS(win,num,den)   (1 + (TW_COLS(win)-2) * (num) / (den))
#define TW_VBAR_POS(win,num,den)   (1 + (TW_LINES(win)-2) * (num) / (den))


/* Window (and image) traits */
#define TW_SET_TRAIT(win,t)       ((win)->traits |= (t))
#define TW_UNSET_TRAIT(win,t)     ((win)->traits &= ~(t))

#define TW_HAS_SHADOW(win)        ((win)->traits & TW_IMAGE_SHADOW)
#define TW_HAS_OUTBORDER(win)     ((win)->traits & TW_IMAGE_OUT_BORDER)
#define TW_NO_COLOR(win)          ((win)->traits & TW_IMAGE_NO_COLOR)
#define TW_NO_ACS(win)            ((win)->traits & TW_IMAGE_NO_ACS)

#define TW_IS_SUBWIN(win)         ((win)->parent_win != NULL)

#define TW_SET_HIGHLIGHT(win)\
	if ( !TW_NO_COLOR(win) && TW_TCOLOR_TERM((win)->terminal) )\
	{\
	    tw_set_foreground(win,(win)->win_attr.highlight.foreground);\
	    tw_set_background(win,(win)->win_attr.highlight.background);\
	}\
	else\
	    TW_SET_MODES(win,(win)->win_attr.highlight.mode)

#define TW_SET_NORMAL(win)\
	if ( !TW_NO_COLOR(win) && TW_TCOLOR_TERM((win)->terminal) )\
	{\
	    tw_set_foreground((win),(win)->win_attr.normal.foreground);\
	    tw_set_background((win),(win)->win_attr.normal.background);\
	}\
	else\
	    TW_SET_MODES((win),(win)->win_attr.normal.mode)

#define TW_NORMAL_MODE(win) ((win)->win_attr.normal.mode)
#define TW_HIGHLIGHT_MODE(win) ((win)->win_attr.highlight.mode)
#define TW_NORMAL_FG(win) ((win)->win_attr.normal.foreground)
#define TW_NORMAL_BG(win) ((win)->win_attr.normal.background)
#define TW_HIGHLIGHT_FG(win) ((win)->win_attr.highlight.foreground)
#define TW_HIGHLIGHT_BG(win) ((win)->win_attr.highlight.background)

#define TW_FULL_WIDTH_VIEW(win) \
	((win)->view_cols == TW_TCOLS((win)->terminal))
	
#define TW_FULL_SCREEN_VIEW(win) \
	( ((win)->view_cols == TW_TCOLS((win)->terminal)) && \
	  ((win)->view_lines == TW_TLINES((win)->terminal)) )
	  
#define TW_BOTTOM_OF_SCREEN(win) \
	( (win)->screen_line + TW_LINES(win) == TW_TLINES((win)->terminal) )
	
#define TW_CURSOR_IN_VIEW(win) \
	( ( TW_CUR_LINE(win) <= (win)->first_vis_line + (win)->view_lines ) && \
	  ( TW_CUR_COL(win) <= (win)->first_vis_col + (win)->view_cols ) )
	  
#define TW_SYNC_CURSOR(win) \
	if ( (TW_SCREEN_CUR_LINE((win)) != TW_TCUR_LINE((win)->terminal)) || \
	     (TW_SCREEN_CUR_COL((win)) != TW_TCUR_COL((win)->terminal)) ) \
	    tw_tmove_to((win)->terminal,TW_SCREEN_CUR_LINE((win)),\
		    TW_SCREEN_CUR_COL((win)))
		    
#define TW_SYNC_COLORS(win)\
    if (TW_CUR_FOREGROUND((win)) != TW_TCUR_FOREGROUND((win)->terminal))\
	tw_tset_foreground(((win))->terminal,TW_CUR_FOREGROUND((win)));\
    if (TW_CUR_BACKGROUND((win)) != TW_TCUR_BACKGROUND((win)->terminal))\
	tw_tset_background((win)->terminal,TW_CUR_BACKGROUND((win)))
    
#define TW_SET_BORDER(win,b)  ((win)->image.border = (b))
#define TW_BORDER(win)        ((win)->image.border)

#define TW_CLEAR_IMAGE(win)   iclr_image(&(win)->image)

/* Replace tw_tset_modes with individual macros */
#define TW_CURSOR_INVISIBLE(w)    TW_TCURSOR_INVISIBLE((w)->terminal)
		
#define TW_CURSOR_NORMAL(w)\
	if ( (w)->terminal->cursor_normal != NULL )\
	    tw_traw_print((w)->terminal,(w)->terminal->cursor_normal);\
	else\
	    TW_SYNC_CURSOR(w)

/* Quick scroll bars for windows with an inner border */
#define TW_NEW_RIGHT_SCROLL_BAR(win)\
	    ((win)->rscroll_bar = tw_sub_win(win, TW_LINES(win) - 2, 1, 1, TW_COLS(win)-1, TW_IMAGE_NO_AUTO_SCROLL))
#define TW_NEW_BOTTOM_SCROLL_BAR(win)\
	    ((win)->bscroll_bar = tw_sub_win(win, 1, TW_COLS(win)-2, TW_LINES(win)-1, 1, TW_IMAGE_NO_AUTO_SCROLL))

#define TW_NEW_LEFT_SCROLL_BAR(win)\
	    ((win)->lscroll_bar = tw_sub_win(win, TW_LINES(win) - 2, 1, 1, 0, TW_IMAGE_NO_AUTO_SCROLL))
#define TW_NEW_TOP_SCROLL_BAR(win)\
	    ((win)->tscroll_bar = tw_sub_win(win, 1, TW_COLS(win)-2, 0, 1, TW_IMAGE_NO_AUTO_SCROLL))

#include "twintk-win-protos.h"

#endif  // _TWINTK_WIN_H_
