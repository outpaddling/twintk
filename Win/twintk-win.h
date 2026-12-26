#ifndef _TWINTK_WIN_H_
#define _TWINTK_WIN_H_

#ifdef  __cplusplus
extern "C" {
#endif

#include "twintk-term.h"

/* Window stuff */
/* tww_win_t typedefed in twintk-term.h for tww_winlist */
struct tww_win
{   /* Virtual screen image information */
    int     first_vis_line;     /* Position of view win on virtal win */
    int     first_vis_col;

    /* View window information */
    int     view_lines;         /* Size of view window */
    int     view_cols;
    int     screen_line;        /* Position of view window on screen */
    int     screen_col;

    tww_win_t   *parent_win;        /* Parent window if subwin, NULL otherwise */
    tww_win_t   *bscroll_bar;
    tww_win_t   *rscroll_bar;
    tww_win_t   *tscroll_bar;
    tww_win_t   *lscroll_bar;
    twt_term_t *terminal;           /* Link to parent terminal */
    int traits;            /* Window traits */

    /* Parameters to use for menus, etc., formerly bundled in win_attr_t */
    twc_attr_t      normal;
    twc_attr_t      highlight;
    twi_image_t image;
};

/* tww_get_item() stuff */
#define TWW_HLINE           "\001"
#define TWW_OUTSIDE_WIN     -1
#define TWW_HIT_HLINE       -2
#define TWW_MENU_TEXT_LEN   30

/* Screen input stuff */
// #define TWC_BUFF_LEN    256
// #define TWC_BELL            '\007'
#define TWW_INVALID_DIGIT   -1
#define TWW_CLICK_MENU -2

/*
 *  Pass this to screen_line and/or screen_col args of tww_new_win() to
 *  automatically center the new window.
 */
#define TWW_CENTER_WIN    32767

// FIXME: Move these to another header?
/* screen_input() related definitions */
#define TWW_INPUT_DONE     '\004'
#define TWW_INPUT_CANCEL   '\003'

#define TWW_END_INPUT(c,e) ( (c==TWT_KEY_ENTER) || (c=='\r') || (c=='\n') || \
			(c==16) || (c==TWW_INPUT_DONE) || \
			(c==TWW_INPUT_CANCEL) || (c == '\033') || \
			(c==TWT_KEY_DOWN) || (c == TWT_KEY_UP) || (c == '\t') ||\
			(c == TWT_KEY_MOUSE) )

/* Column where centered string should begin */
#define TWW_CENTER_STRING_COL(win,s)  ((unsigned)(TWW_COLS(win) - strlen(s)) >> 1)

// extern int TWC_WIN_DEBUG;

#define TWW_COLS(win)              TWI_COLS(&(win)->image)
#define TWW_LINES(win)             TWI_LINES(&(win)->image)
#define TWW_CUR_COL(win)           TWI_CUR_COL(&(win)->image)
#define TWW_CUR_LINE(win)          TWI_CUR_LINE(&(win)->image)
#define TWW_CUR_VIEW_COL(win)      ( TWI_CUR_COL(&(win)->image) \
				    - (win)->first_vis_col )
#define TWW_CUR_VIEW_LINE(win)     ( TWI_CUR_LINE(&(win)->image) \
				    - (win)->first_vis_line )
#define TWW_SCREEN_LINE(win)       (win)->screen_line
#define TWW_SCREEN_COL(win)        (win)->screen_col
#define TWW_SCREEN_CUR_LINE(win)   (TWI_CUR_LINE(&(win)->image) + (win)->screen_line )
#define TWW_SCREEN_CUR_COL(win)    (TWI_CUR_COL(&(win)->image) + (win)->screen_col )
#define TWW_VIEW_LINES(win)        (win)->view_lines
#define TWW_VIEW_COLS(win)         (win)->view_cols
#define TWW_FIND_CURSOR(win,l,c)   TWI_FIND_CURSOR(&(win)->image,l,c)

#define TWW_SET_MODES(win,mode)    TWI_SET_MODES(&(win)->image,mode)
#define TWW_CUR_MODES(win)         TWI_CUR_MODES(&(win)->image)
#define TWW_CUR_FOREGROUND(win)    TWI_CUR_FOREGROUND(&(win)->image)
#define TWW_CUR_BACKGROUND(win)    TWI_CUR_BACKGROUND(&(win)->image)
#define TWW_CUR_ATTR(win)          TWI_CUR_ATTR(&(win)->image)

#define TWW_CHAR(win,l,c)          TWI_CHAR(&(win)->image,l,c)
#define TWW_ATTR(win,l,c)          TWI_ATTR(&(win)->image,l,c)
#define TWW_MODES(win,l,c)         TWI_MODES(&(win)->image,l,c)
#define TWW_FOREGROUND(win,l,c)    TWI_FOREGROUND(&(win)->image,l,c)
#define TWW_BACKGROUND(win,l,c)    TWI_BACKGROUND(&(win)->image,l,c)

#define TWW_INSERT_MODE_ON(win)    TWI_INSERT_MODE_ON(&(win)->image)
// #define TWW_TTY_MODE_ON(win)       TWI_TTY_MODE_ON(&(win)->image)

#define TWW_SCROLL_TOP(win)        TWI_SCROLL_TOP(&(win)->image)
#define TWW_SCROLL_BOTTOM(win)     TWI_SCROLL_BOTTOM(&(win)->image)
#define TWW_SET_AUTO_SCROLL(win)   TWI_SET_AUTO_SCROLL(&(win)->image)
#define TWW_UNSET_AUTO_SCROLL(win) TWI_UNSET_AUTO_SCROLL(&(win)->image)
#define TWW_AUTO_SCROLL(win)       TWI_AUTO_SCROLL(&(win)->image)

#define TWW_REDRAW_WIN(win)        if ( TWW_HAS_SHADOW((win)) || TWW_HAS_OUTBORDER((win)) )\
				    tww_redraw((win)->parent_win,0,0,TWW_LINES((win)->parent_win)-1,TWW_COLS((win)->parent_win)-1);\
				else\
				    tww_redraw((win),0,0,TWW_LINES((win))-1,TWW_COLS((win))-1)

#define TWW_RESTORE_WIN(win)       if ( TWW_HAS_SHADOW((win)) || TWW_HAS_OUTBORDER((win)) )\
				    tww_restore((win)->parent_win,0,0,TWW_LINES((win)->parent_win)-1,TWW_COLS((win)->parent_win)-1);\
				else\
				    tww_restore((win),0,0,TWW_LINES((win))-1,TWW_COLS((win))-1)

#define TWW_FLUSH_OUT(win)         TWT_FLUSH_OUT((win)->terminal)

/* Scroll bar stuff */
#define TWW_HBAR_POS(win,num,den)   (1 + (TWW_COLS(win)-2) * (num) / (den))
#define TWW_VBAR_POS(win,num,den)   (1 + (TWW_LINES(win)-2) * (num) / (den))


/* Window (and image) traits */
#define TWW_SET_TRAIT(win,t)       ((win)->traits |= (t))
#define TWW_UNSET_TRAIT(win,t)     ((win)->traits &= ~(t))

#define TWW_HAS_SHADOW(win)        ((win)->traits & TWI_SHADOW)
#define TWW_HAS_OUTBORDER(win)     ((win)->traits & TWI_OUT_BORDER)
#define TWW_NO_COLOR(win)          ((win)->traits & TWI_NO_COLOR)
#define TWW_NO_ACS(win)            ((win)->traits & TWI_NO_ACS)

#define TWW_IS_SUBWIN(win)         ((win)->parent_win != NULL)

#define TWW_SET_HIGHLIGHT(win)\
	if ( !TWW_NO_COLOR(win) && TWT_COLOR_TERM((win)->terminal) )\
	{\
	    tww_set_foreground(win,(win)->highlight.foreground);\
	    tww_set_background(win,(win)->highlight.background);\
	}\
	else\
	    TWW_SET_MODES(win,(win)->highlight.mode)

#define TWW_SET_NORMAL(win)\
	if ( !TWW_NO_COLOR(win) && TWT_COLOR_TERM((win)->terminal) )\
	{\
	    tww_set_foreground((win),(win)->normal.foreground);\
	    tww_set_background((win),(win)->normal.background);\
	}\
	else\
	    TWW_SET_MODES((win),(win)->normal.mode)

#define TWW_NORMAL_MODE(win) ((win)->normal.mode)
#define TWW_HIGHLIGHT_MODE(win) ((win)->highlight.mode)
#define TWW_NORMAL_FG(win) ((win)->normal.foreground)
#define TWW_NORMAL_BG(win) ((win)->normal.background)
#define TWW_HIGHLIGHT_FG(win) ((win)->highlight.foreground)
#define TWW_HIGHLIGHT_BG(win) ((win)->highlight.background)

#define TWW_FULL_WIDTH_VIEW(win) \
	((win)->view_cols == TWT_COLS((win)->terminal))

#define TWW_FULL_SCREEN_VIEW(win) \
	( ((win)->view_cols == TWT_COLS((win)->terminal)) && \
	  ((win)->view_lines == TWT_LINES((win)->terminal)) )

#define TWW_BOTTOM_OF_SCREEN(win) \
	( (win)->screen_line + TWW_LINES(win) == TWT_LINES((win)->terminal) )

#define TWW_CURSOR_IN_VIEW(win) \
	( ( TWW_CUR_LINE(win) <= (win)->first_vis_line + (win)->view_lines ) && \
	  ( TWW_CUR_COL(win) <= (win)->first_vis_col + (win)->view_cols ) )

#define TWW_SYNC_CURSOR(win) \
	if ( (TWW_SCREEN_CUR_LINE((win)) != TWT_CUR_LINE((win)->terminal)) || \
	     (TWW_SCREEN_CUR_COL((win)) != TWT_CUR_COL((win)->terminal)) ) \
	    twt_move_to((win)->terminal,TWW_SCREEN_CUR_LINE((win)),\
		    TWW_SCREEN_CUR_COL((win)))

#define TWW_SYNC_COLORS(win)\
    if (TWW_CUR_FOREGROUND((win)) != TWT_CUR_FOREGROUND((win)->terminal))\
	twt_set_foreground(((win))->terminal,TWW_CUR_FOREGROUND((win)));\
    if (TWW_CUR_BACKGROUND((win)) != TWT_CUR_BACKGROUND((win)->terminal))\
	twt_set_background((win)->terminal,TWW_CUR_BACKGROUND((win)))

#define TWW_SET_BORDER(win,b)  ((win)->image.border = (b))
#define TWW_BORDER(win)        ((win)->image.border)

#define TWW_CLEAR_IMAGE(win)   iclr_image(&(win)->image)

/* Replace twt_set_modes with individual macros */
#define TWW_CURSOR_INVISIBLE(w)    TWT_CURSOR_INVISIBLE((w)->terminal)

#define TWW_CURSOR_NORMAL(w)\
	if ( (w)->terminal->cursor_normal != NULL )\
	    twt_raw_print((w)->terminal,(w)->terminal->cursor_normal);\
	else\
	    TWW_SYNC_CURSOR(w)

/* Quick scroll bars for windows with an inner border */
#define TWW_NEW_RIGHT_SCROLL_BAR(win)\
	    ((win)->rscroll_bar = tww_sub_win(win, TWW_LINES(win) - 2, 1, 1, TWW_COLS(win)-1, TWI_NO_AUTO_SCROLL))
#define TWW_NEW_BOTTOM_SCROLL_BAR(win)\
	    ((win)->bscroll_bar = tww_sub_win(win, 1, TWW_COLS(win)-2, TWW_LINES(win)-1, 1, TWI_NO_AUTO_SCROLL))

#define TWW_NEW_LEFT_SCROLL_BAR(win)\
	    ((win)->lscroll_bar = tww_sub_win(win, TWW_LINES(win) - 2, 1, 1, 0, TWI_NO_AUTO_SCROLL))
#define TWW_NEW_TOP_SCROLL_BAR(win)\
	    ((win)->tscroll_bar = tww_sub_win(win, 1, TWW_COLS(win)-2, 0, 1, TWI_NO_AUTO_SCROLL))

#include "twintk-win-protos.h"

#ifdef  __cplusplus
}
#endif

#endif  // _TWINTK_WIN_H_
