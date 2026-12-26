#include <string.h>
#include "twintk.h"

void tww_restore_line(tww_win_t * win, int line, int leftcol, int rightcol)
{
    int save_line, save_col;

    TWW_FIND_CURSOR(win, save_line, save_col);
    tww_restore_line_leave_cursor(win, line, leftcol, rightcol);
    tww_move_to(win, save_line, save_col);
}


void
tww_restore_line_leave_cursor(tww_win_t * win, int line, int leftcol, int rightcol)
{
    unsigned char *char_ptr, *last_char_ptr, *tchar_ptr;
    twc_attr_t *attr_ptr, *last_attr_ptr, *tattr_ptr;
    twt_term_t *terminal;

    terminal = win->terminal;
    //tcur_mode = TWT_CUR_MODES(terminal);

    /*
     * Find first modified character position 
     */
    char_ptr = &TWW_CHAR(win, line, leftcol);
    attr_ptr = &TWW_ATTR(win, line, leftcol);
    tchar_ptr = &TWT_CHAR(terminal, TWW_SCREEN_LINE(win) + line,
        TWW_SCREEN_COL(win) + leftcol);
    tattr_ptr = &TWT_ATTR(terminal, TWW_SCREEN_LINE(win) + line,
        TWW_SCREEN_COL(win) + leftcol);
    last_char_ptr = &TWW_CHAR(win, line, rightcol);

    while ((*char_ptr == *tchar_ptr) &&
        (memcmp(attr_ptr, tattr_ptr, sizeof(*attr_ptr)) == 0) &&
        (char_ptr != last_char_ptr))
	++leftcol, ++char_ptr, ++tchar_ptr, ++attr_ptr, ++tattr_ptr;

    /*
     * sprintw(2,50,"%d %d %d %d %d %d",
     * attr_ptr->mode,tattr_ptr->mode,
     * attr_ptr->foreground,tattr_ptr->foreground,
     * attr_ptr->background,tattr_ptr->background);
     */

    /*
     * Find last modified char position 
     */
    last_attr_ptr = &TWW_ATTR(win, line, rightcol);
    tchar_ptr = &TWT_CHAR(terminal, TWW_SCREEN_LINE(win) + line,
        TWW_SCREEN_COL(win) + rightcol);
    tattr_ptr = &TWT_ATTR(terminal, TWW_SCREEN_LINE(win) + line,
        TWW_SCREEN_COL(win) + rightcol);
    while ((*last_char_ptr == *tchar_ptr) &&
        (memcmp(last_attr_ptr, tattr_ptr, sizeof(*tattr_ptr)) == 0) &&
        (last_char_ptr >= char_ptr))
	--rightcol, --last_char_ptr, --tchar_ptr, --last_attr_ptr, --tattr_ptr;

    /*
     * Redraw modified portion of line 
     */
    if (char_ptr <= last_char_ptr)
    {
	/*
	 * sprintw(2,50,"Redrawing %d chars, line %d",last_char_ptr-char_ptr,line);
	 */
	tww_redraw_line_leave_cursor(win, line, leftcol, rightcol);
    }
}
