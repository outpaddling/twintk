#include <string.h>
#include "twintk.h"

void tw_wrestore_line(tw_win_t * win, int line, int leftcol, int rightcol)
{
    int save_line, save_col;

    TW_WFIND_CURSOR(win, save_line, save_col);
    tw_wrestore_line_leave_cursor(win, line, leftcol, rightcol);
    tw_wmove_to(win, save_line, save_col);
}


void
tw_wrestore_line_leave_cursor(tw_win_t * win, int line, int leftcol, int rightcol)
{
    unsigned char *char_ptr, *last_char_ptr, *tchar_ptr;
    tw_attr_t *attr_ptr, *last_attr_ptr, *tattr_ptr;
    tw_term_t *terminal;

    terminal = win->terminal;
    //tcur_mode = TW_TCUR_MODES(terminal);

    /*
     * Find first modified character position 
     */
    char_ptr = &TW_WCHAR(win, line, leftcol);
    attr_ptr = &TW_WATTR(win, line, leftcol);
    tchar_ptr = &TW_TCHAR(terminal, TW_WSCREEN_LINE(win) + line,
        TW_WSCREEN_COL(win) + leftcol);
    tattr_ptr = &TW_TATTR(terminal, TW_WSCREEN_LINE(win) + line,
        TW_WSCREEN_COL(win) + leftcol);
    last_char_ptr = &TW_WCHAR(win, line, rightcol);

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
    last_attr_ptr = &TW_WATTR(win, line, rightcol);
    tchar_ptr = &TW_TCHAR(terminal, TW_WSCREEN_LINE(win) + line,
        TW_WSCREEN_COL(win) + rightcol);
    tattr_ptr = &TW_TATTR(terminal, TW_WSCREEN_LINE(win) + line,
        TW_WSCREEN_COL(win) + rightcol);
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
	tw_wredraw_line_leave_cursor(win, line, leftcol, rightcol);
    }
}
