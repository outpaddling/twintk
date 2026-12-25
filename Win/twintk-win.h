#ifndef _TWINTK_WIN_H_
#define _TWINTK_WIN_H_

#ifdef  __cplusplus
extern "C" {
#endif

// #define TWC_MAX_VIEW_COLS 256

#include "twintk-term.h"

typedef struct
{
    tw_attr_t      normal;
    tw_attr_t      highlight;
}   tw_wattr_t;

/* Window stuff */
/* tw_win_t typedefed in twintk-term.h for winlist */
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
    tw_wattr_t  win_attr;          /* Parameters to use for menus, etc. */
    tw_image_t image;
};

typedef enum { TW_WVERBATIM, TW_WCAPS, TW_WUPPER_CASE, TW_WLOWER_CASE,
    TW_WSECURE } tw_wstr_t;

/* tw_wget_item stuff */
#define TW_WHLINE           "\001"
#define TW_WOUTSIDE_WIN     -1
#define TW_WHIT_HLINE       -2
#define TW_WMENU_TEXT_LEN   30

/* Screen input stuff */
// #define TWC_BUFF_LEN    256
// #define TWC_BELL            '\007'
#define TW_WINVALID_DIGIT   -1
#define TW_WCLICK_MENU -2

/* tw_wnew_win() chooses screen_line and screen_col if given for line or col */
#define TW_WCENTER_WIN    32767

/* screen_input() related definitions */
#define TW_WINPUT_DONE     '\004'
#define TW_WINPUT_CANCEL   '\003'

#define TW_WEND_INPUT(c,e) ( (c==TW_KEY_ENTER) || (c=='\r') || (c=='\n') || \
			(c==16) || (c==TW_WINPUT_DONE) || \
			(c==TW_WINPUT_CANCEL) || (c == '\033') || \
			(c==TW_KEY_DOWN) || (c == TW_KEY_UP) || (c == '\t') ||\
			(c == TW_KEY_MOUSE) )

/* Column where centered string should begin */
#define TW_WCENTER_STRING_COL(w,s)  ((unsigned)(TW_WCOLS(w) - strlen(s)) >> 1)

// extern int TWC_WIN_DEBUG;

#define TW_WCOLS(win)              TW_ICOLS(&(win)->image)
#define TW_WLINES(win)             TW_ILINES(&(win)->image)
#define TW_WCUR_COL(win)           TW_ICUR_COL(&(win)->image)
#define TW_WCUR_LINE(win)          TW_ICUR_LINE(&(win)->image)
#define TW_WCUR_VIEW_COL(win)      ( TW_ICUR_COL(&(win)->image) \
				    - (win)->first_vis_col )
#define TW_WCUR_VIEW_LINE(win)     ( TW_ICUR_LINE(&(win)->image) \
				    - (win)->first_vis_line )
#define TW_WSCREEN_LINE(win)       (win)->screen_line
#define TW_WSCREEN_COL(win)        (win)->screen_col
#define TW_WSCREEN_CUR_LINE(win)   (TW_ICUR_LINE(&(win)->image) + (win)->screen_line )
#define TW_WSCREEN_CUR_COL(win)    (TW_ICUR_COL(&(win)->image) + (win)->screen_col )
#define TW_WVIEW_LINES(win)        (win)->view_lines
#define TW_WVIEW_COLS(win)         (win)->view_cols
#define TW_WFIND_CURSOR(win,l,c)   TW_IFIND_CURSOR(&(win)->image,l,c)

#define TW_WSET_MODES(win,mode)    TW_ISET_MODES(&(win)->image,mode)
#define TW_WCUR_MODES(win)         TW_ICUR_MODES(&(win)->image)
#define TW_WCUR_FOREGROUND(win)    TW_ICUR_FOREGROUND(&(win)->image)
#define TW_WCUR_BACKGROUND(win)    TW_ICUR_BACKGROUND(&(win)->image)
#define TW_WCUR_ATTR(win)          TW_ICUR_ATTR(&(win)->image)

#define TW_WCHAR(win,l,c)          TW_ICHAR(&(win)->image,l,c)
#define TW_WATTR(win,l,c)          TW_IATTR(&(win)->image,l,c)
#define TW_WMODES(win,l,c)         TW_IMODES(&(win)->image,l,c)
#define TW_WFOREGROUND(win,l,c)    TW_IFOREGROUND(&(win)->image,l,c)
#define TW_WBACKGROUND(win,l,c)    TW_IBACKGROUND(&(win)->image,l,c)

#define TW_WINSERT_MODE_ON(win)    TW_IINSERT_MODE_ON(&(win)->image)
// #define TW_WTTY_MODE_ON(win)       TW_ITTY_MODE_ON(&(win)->image)

#define TW_WSCROLL_TOP(win)        TW_ISCROLL_TOP(&(win)->image)
#define TW_WSCROLL_BOTTOM(win)     TW_ISCROLL_BOTTOM(&(win)->image)
#define TW_WSET_AUTO_SCROLL(win)   TW_ISET_AUTO_SCROLL(&(win)->image)
#define TW_WUNSET_AUTO_SCROLL(win) TW_IUNSET_AUTO_SCROLL(&(win)->image)
#define TW_WAUTO_SCROLL(win)       TW_IAUTO_SCROLL(&(win)->image)

#define TW_WREDRAW_WIN(win)        if ( TW_WHAS_SHADOW((win)) || TW_WHAS_OUTBORDER((win)) )\
				    tw_wredraw((win)->parent_win,0,0,TW_WLINES((win)->parent_win)-1,TW_WCOLS((win)->parent_win)-1);\
				else\
				    tw_wredraw((win),0,0,TW_WLINES((win))-1,TW_WCOLS((win))-1)

#define TW_WRESTORE_WIN(win)       if ( TW_WHAS_SHADOW((win)) || TW_WHAS_OUTBORDER((win)) )\
				    tw_wrestore((win)->parent_win,0,0,TW_WLINES((win)->parent_win)-1,TW_WCOLS((win)->parent_win)-1);\
				else\
				    tw_wrestore((win),0,0,TW_WLINES((win))-1,TW_WCOLS((win))-1)

#define TW_WFLUSH_OUT(win)         TW_TFLUSH_OUT((win)->terminal)

/* Scroll bar stuff */
#define TW_WHBAR_POS(win,num,den)   (1 + (TW_WCOLS(win)-2) * (num) / (den))
#define TW_WVBAR_POS(win,num,den)   (1 + (TW_WLINES(win)-2) * (num) / (den))


/* Window (and image) traits */
#define TW_WSET_TRAIT(win,t)       ((win)->traits |= (t))
#define TW_WUNSET_TRAIT(win,t)     ((win)->traits &= ~(t))

#define TW_WHAS_SHADOW(win)        ((win)->traits & TW_IMAGE_SHADOW)
#define TW_WHAS_OUTBORDER(win)     ((win)->traits & TW_IMAGE_OUT_BORDER)
#define TW_WNO_COLOR(win)          ((win)->traits & TW_IMAGE_NO_COLOR)
#define TW_WNO_ACS(win)            ((win)->traits & TW_IMAGE_NO_ACS)

#define TW_WIS_SUBWIN(win)         ((win)->parent_win != NULL)

#define TW_SET_HIGHLIGHT(win)\
	if ( !TW_WNO_COLOR(win) && TW_TCOLOR_TERM((win)->terminal) )\
	{\
	    tw_wset_foreground(win,(win)->win_attr.highlight.foreground);\
	    tw_wset_background(win,(win)->win_attr.highlight.background);\
	}\
	else\
	    TW_WSET_MODES(win,(win)->win_attr.highlight.mode)

#define TW_WSET_NORMAL(win)\
	if ( !TW_WNO_COLOR(win) && TW_TCOLOR_TERM((win)->terminal) )\
	{\
	    tw_wset_foreground((win),(win)->win_attr.normal.foreground);\
	    tw_wset_background((win),(win)->win_attr.normal.background);\
	}\
	else\
	    TW_WSET_MODES((win),(win)->win_attr.normal.mode)

#define TW_WNORMAL_MODE(win) ((win)->win_attr.normal.mode)
#define TW_WHIGHLIGHT_MODE(win) ((win)->win_attr.highlight.mode)
#define TW_WNORMAL_FG(win) ((win)->win_attr.normal.foreground)
#define TW_WNORMAL_BG(win) ((win)->win_attr.normal.background)
#define TW_WHIGHLIGHT_FG(win) ((win)->win_attr.highlight.foreground)
#define TW_WHIGHLIGHT_BG(win) ((win)->win_attr.highlight.background)

#define TW_WFULL_WIDTH_VIEW(win) \
	((win)->view_cols == TW_TCOLS((win)->terminal))
	
#define TW_WFULL_SCREEN_VIEW(win) \
	( ((win)->view_cols == TW_TCOLS((win)->terminal)) && \
	  ((win)->view_lines == TW_TLINES((win)->terminal)) )
	  
#define TW_WBOTTOM_OF_SCREEN(win) \
	( (win)->screen_line + TW_WLINES(win) == TW_TLINES((win)->terminal) )
	
#define TW_WCURSOR_IN_VIEW(win) \
	( ( TW_WCUR_LINE(win) <= (win)->first_vis_line + (win)->view_lines ) && \
	  ( TW_WCUR_COL(win) <= (win)->first_vis_col + (win)->view_cols ) )
	  
#define TW_WSYNC_CURSOR(win) \
	if ( (TW_WSCREEN_CUR_LINE((win)) != TW_TCUR_LINE((win)->terminal)) || \
	     (TW_WSCREEN_CUR_COL((win)) != TW_TCUR_COL((win)->terminal)) ) \
	    tw_tmove_to((win)->terminal,TW_WSCREEN_CUR_LINE((win)),\
		    TW_WSCREEN_CUR_COL((win)))
		    
#define TW_WSYNC_COLORS(win)\
    if (TW_WCUR_FOREGROUND((win)) != TW_TCUR_FOREGROUND((win)->terminal))\
	tw_tset_foreground(((win))->terminal,TW_WCUR_FOREGROUND((win)));\
    if (TW_WCUR_BACKGROUND((win)) != TW_TCUR_BACKGROUND((win)->terminal))\
	tw_tset_background((win)->terminal,TW_WCUR_BACKGROUND((win)))
    
#define TW_WSET_BORDER(win,b)  ((win)->image.border = (b))
#define TW_WBORDER(win)        ((win)->image.border)

#define TW_WCLEAR_IMAGE(win)   iclr_image(&(win)->image)

/* Replace tw_tset_modes with individual macros */
#define TW_WCURSOR_INVISIBLE(w)    TW_TCURSOR_INVISIBLE((w)->terminal)
		
#define TW_WCURSOR_NORMAL(w)\
	if ( (w)->terminal->cursor_normal != NULL )\
	    tw_traw_print((w)->terminal,(w)->terminal->cursor_normal);\
	else\
	    TW_WSYNC_CURSOR(w)

/* Quick scroll bars for windows with an inner border */
#define TW_WNEW_RIGHT_SCROLL_BAR(win)\
	    ((win)->rscroll_bar = tw_wsub_win(win, TW_WLINES(win) - 2, 1, 1, TW_WCOLS(win)-1, TW_IMAGE_NO_AUTO_SCROLL))
#define TW_WNEW_BOTTOM_SCROLL_BAR(win)\
	    ((win)->bscroll_bar = tw_wsub_win(win, 1, TW_WCOLS(win)-2, TW_WLINES(win)-1, 1, TW_IMAGE_NO_AUTO_SCROLL))

#define TW_WNEW_LEFT_SCROLL_BAR(win)\
	    ((win)->lscroll_bar = tw_wsub_win(win, TW_WLINES(win) - 2, 1, 1, 0, TW_IMAGE_NO_AUTO_SCROLL))
#define TW_WNEW_TOP_SCROLL_BAR(win)\
	    ((win)->tscroll_bar = tw_wsub_win(win, 1, TW_WCOLS(win)-2, 0, 1, TW_IMAGE_NO_AUTO_SCROLL))

#include "twintk-win-protos.h"

#ifdef  __cplusplus
}
#endif

#endif  // _TWINTK_WIN_H_
