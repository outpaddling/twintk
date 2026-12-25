#include "twintk.h"

void tw_wredraw_line(tw_win_t * win, int line, int leftcol, int rightcol)
{
    int save_line, save_col;

    TW_WFIND_CURSOR(win, save_line, save_col);
    tw_wredraw_line_leave_cursor(win, line, leftcol, rightcol);
    tw_wmove_to(win, save_line, save_col);
}


void
tw_wredraw_line_leave_cursor(tw_win_t * win, int line, int leftcol, int rightcol)
{
    unsigned char *char_ptr, *last_char_ptr;
    int tcur_mode, tcur_fg, tcur_bg, color;
    tw_attr_t *attr_ptr;
    tw_term_t *terminal;

    terminal = win->terminal;
    color = TW_TCOLOR_TERM(terminal);
    tcur_mode = TW_TCUR_MODES(terminal);
    tcur_fg = TW_TCUR_FOREGROUND(terminal);
    tcur_bg = TW_TCUR_BACKGROUND(terminal);

    attr_ptr = &TW_WATTR(win, line, leftcol);
    char_ptr = &TW_WCHAR(win, line, leftcol);
    last_char_ptr = &TW_WCHAR(win, line, rightcol);
    //col = leftcol;

    tw_wmove_to(win, line, leftcol);
    while (char_ptr <= last_char_ptr)
    {
	/*
	 * Sync colors 
	 */
	if (color && (attr_ptr->foreground != tcur_fg))
	{
	    tcur_fg = attr_ptr->foreground;
	    tw_tset_foreground(win->terminal, tcur_fg);
	}

	if (color && (attr_ptr->background != tcur_bg))
	{
	    tcur_bg = attr_ptr->background;
	    tw_tset_background(win->terminal, tcur_bg);
	}

	/*
	 * Sync attributes - must sync colors FIRST for Coherent! 
	 */
	if (attr_ptr->mode != tcur_mode)
	{
	    tcur_mode = attr_ptr->mode;
	    tw_tset_modes(terminal, tcur_mode);
	}

	/*
	 * Draw character 
	 */
	tw_taddc(terminal, *char_ptr++);
	++attr_ptr;
    }
}
