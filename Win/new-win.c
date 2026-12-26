#include <stdio.h>
#include <stdlib.h>
#include "twintk.h"

/*
 *  Create a new window on the specified terminal screen.
 */

tww_win_t *tww_new_win(twt_term_t * terminal,    /* The terminal in which the window should be created */
    int lines,                  /* Height of the new window */
    int cols,                   /* Width of the new window */
    int screen_line,            /* Location of top line of window on terminal */
    int screen_col,             /* Location of left column of window on terminal */
    int traits                  /* Bitmask of features, such as shadow, border */
    )
{
    tww_win_t *win, *temp_win;
    int border_line, border_col;

    /*
     * Shut off shadow and outborder for shadow or border win
     * to avoid problems with TWW_REDRAW_WIN() 
     */
    int shadow_traits = (traits & ~(TWI_SHADOW | TWI_OUT_BORDER)) | TWI_NO_AUTO_SCROLL;

    /*
     * Check for special position specifiers 
     */
    border_line =
        screen_line == TWW_CENTER_WIN ? TWW_CENTER_WIN : screen_line - 1;
    border_col =
        screen_col == TWW_CENTER_WIN ? TWW_CENTER_WIN : screen_col - 1;

    switch (traits & (TWI_SHADOW | TWI_OUT_BORDER))
    {
    case TWI_SHADOW | TWI_OUT_BORDER:
        temp_win = tww_simple_win(terminal, lines + 3, cols + 3,
            border_line, border_col, shadow_traits);
        win = tww_sub_win(temp_win, lines, cols, 1, 1, traits);
        break;
    case TWI_OUT_BORDER:
        temp_win = tww_simple_win(terminal, lines + 2, cols + 2,
            border_line, border_col, shadow_traits);
        win = tww_sub_win(temp_win, lines, cols, 1, 1, traits);
        break;
    case TWI_SHADOW:
        temp_win = tww_simple_win(terminal, lines + 1, cols + 1,
            screen_line, screen_col, shadow_traits);
        win = tww_sub_win(temp_win, lines, cols, 0, 0, traits);
        break;
    default:
        win =
            tww_simple_win(terminal, lines, cols, screen_line, screen_col, traits);
    }

    /*
     * Store traits 
     */
    win->traits = traits;

    return win;
}


tww_win_t *tww_simple_win(twt_term_t * terminal, int lines, int cols, int screen_line,
    int screen_col, int traits)
{
    tww_win_t *win;
    int save_line = screen_line, save_col = screen_col;

    /*
     * Check for special position specifiers 
     */
    tww_check_position(&screen_line, &screen_col, lines, cols,
        TWT_LINES(terminal), TWT_COLS(terminal));

    win = (tww_win_t *) malloc(sizeof(tww_win_t));
    if (win == NULL)
    {
        fprintf(stderr, "tww_new_win(): out of memory.\n");
        return (NULL);
    }

    /*
     * Link to a terminal 
     */
    win->terminal = terminal;

    /*
     * Put window in terminal list for twt_redraw_all_wins 
     */
    tww_list(win, save_line, save_col);

    /*
     * Set up window image 
     */
    twi_new_image(&win->image, lines, cols, traits);

    /*
     * Check for special position specifiers 
     */
    tww_check_position(&screen_line, &screen_col, lines, cols,
        TWT_LINES(terminal), TWT_COLS(terminal));

    /*
     * Set view size 
     */
    tww_init_win(win, lines, cols);

    /*
     * Set screen position 
     */
    if (screen_line >= TWT_LINES(terminal))
    {
        fprintf(stderr, "tww_new_win(): screen_line (%d) is off the screen.\n",
            screen_line);
        return (NULL);
    } else
        win->screen_line = screen_line;

    if (screen_col >= TWT_COLS(terminal))
    {
        fprintf(stderr, "tww_new_win(): screen_col (%d) is off the screen.\n",
            screen_col);
        return (NULL);
    } else
        win->screen_col = screen_col;

    /*
     * Set window position on buffer 
     */
    win->first_vis_line = win->first_vis_col = 0;
    win->parent_win = NULL;
    win->traits = traits;       /* OK? Was missing and causeing crash in
                                 * resize */
    tww_default_attr(win);
    twi_clear_image(&win->image);
    return (win);
}


void
tww_check_position(int *line_ptr, int *col_ptr, int lines, int cols,
    int parent_lines, int parent_cols)
{
    int screen_line = *line_ptr, screen_col = *col_ptr;

    /*
     * Check for CENTER option 
     */
    if (screen_line == TWW_CENTER_WIN)
        screen_line = (parent_lines - lines) >> 1;
    if (screen_col == TWW_CENTER_WIN)
        screen_col = (parent_cols - cols) >> 1;

    /*
     * Check for offset from right or bottom or parent win or term 
     */
    if (screen_line < 0)
        screen_line = parent_lines + screen_line;
    if (screen_col < 0)
        screen_col = parent_cols + screen_col;

    *line_ptr = screen_line;
    *col_ptr = screen_col;
}


void tww_default_attr(tww_win_t * win)
{
    win->normal.foreground = TWC_WHITE;
    win->normal.background = TWC_BLACK;
    win->highlight.foreground = TWC_BLUE;
    win->highlight.background = TWC_BLACK;

    if (TWT_HAS_BOLD_MODE(win->terminal))
        win->normal.mode = TWC_MODE_BOLD;
    else
        win->normal.mode = TWC_MODE_NORMAL;
    if (TWT_HAS_REVERSE_MODE(win->terminal))
        win->highlight.mode = TWC_MODE_REVERSE;
    else
        win->highlight.mode = TWC_MODE_HIGHLIGHT;
}


void tww_init_win(tww_win_t * win, int lines, int cols)
{
    win->view_lines = lines;
    win->view_cols = cols;
    win->bscroll_bar = win->rscroll_bar = win->tscroll_bar = win->lscroll_bar =
        NULL;
}
