#include "twintk.h"

void tww_redraw_line(tww_win_t * win, int line, int leftcol, int rightcol)
{
    int save_line, save_col;

    TWW_FIND_CURSOR(win, save_line, save_col);
    tww_redraw_line_leave_cursor(win, line, leftcol, rightcol);
    tww_move_to(win, save_line, save_col);
}


void
tww_redraw_line_leave_cursor(tww_win_t * win, int line, int leftcol, int rightcol)
{
    unsigned char *char_ptr, *last_char_ptr;
    int tcur_mode, tcur_fg, tcur_bg, color;
    twc_attr_t *attr_ptr;
    twt_term_t *terminal;

    terminal = win->terminal;
    color = TWT_COLOR_TERM(terminal);
    tcur_mode = TWT_CUR_MODES(terminal);
    tcur_fg = TWT_CUR_FOREGROUND(terminal);
    tcur_bg = TWT_CUR_BACKGROUND(terminal);

    attr_ptr = &TWW_ATTR(win, line, leftcol);
    char_ptr = &TWW_CHAR(win, line, leftcol);
    last_char_ptr = &TWW_CHAR(win, line, rightcol);
    //col = leftcol;

    tww_move_to(win, line, leftcol);
    while (char_ptr <= last_char_ptr)
    {
	/*
	 * Sync colors 
	 */
	if (color && (attr_ptr->foreground != tcur_fg))
	{
	    tcur_fg = attr_ptr->foreground;
	    twt_set_foreground(win->terminal, tcur_fg);
	}

	if (color && (attr_ptr->background != tcur_bg))
	{
	    tcur_bg = attr_ptr->background;
	    twt_set_background(win->terminal, tcur_bg);
	}

	/*
	 * Sync attributes - must sync colors FIRST for Coherent! 
	 */
	if (attr_ptr->mode != tcur_mode)
	{
	    tcur_mode = attr_ptr->mode;
	    twt_set_modes(terminal, tcur_mode);
	}

	/*
	 * Draw character 
	 */
	twt_addc(terminal, *char_ptr++);
	++attr_ptr;
    }
}
