#include "twintk.h"

void tww_draw_scroll_bar(tww_win_t * bar_win)
{
    int line, col;

    tww_set_foreground(bar_win, TWC_WHITE);
    tww_set_background(bar_win, TWC_BLACK);
    TWW_SET_MODES(bar_win, TWC_MODE_ACS);

    if (TWW_LINES(bar_win) == 1) /* Horizontal */
    {
	tww_move_to(bar_win, 0, 0);
	tww_putc(bar_win, TWT_ACS_LARROW(bar_win->terminal));
	tww_draw_block(bar_win);
	for (col = 2; col < TWW_COLS(bar_win) - 1; ++col)
	    tww_putc(bar_win, TWT_ACS_CKBOARD(bar_win->terminal));
	tww_putc(bar_win, TWT_ACS_RARROW(bar_win->terminal));
	tww_move_to(bar_win, 0, 1);      /* Start block at origin */
    } else                      /* Vertical */
    {
	tww_move_to(bar_win, 0, 0);
	tww_putc(bar_win, TWT_ACS_UARROW(bar_win->terminal));
	tww_move_to(bar_win, 1, 0);
	tww_draw_block(bar_win);
	for (line = 2; line < TWW_LINES(bar_win) - 1; ++line)
	{
	    tww_move_to(bar_win, line, 0);
	    tww_putc(bar_win, TWT_ACS_CKBOARD(bar_win->terminal));
	}
	tww_move_to(bar_win, line, 0);
	tww_putc(bar_win, TWT_ACS_DARROW(bar_win->terminal));
	tww_move_to(bar_win, 1, 0);      /* Start block at origin */
    }
    TWW_FLUSH_OUT(bar_win);
    TWW_RESTORE_WIN(bar_win);    /* Shouldn't be needed! */
}


int tww_move_scroll_bar(tww_win_t * bar_win, int numerator, int denominator)
{
    int pos, status;

    if (numerator < denominator)
    {
	TWW_SET_MODES(bar_win, TWC_MODE_ACS);
	if (TWW_LINES(bar_win) == 1)     /* Horizontal */
	{
	    pos = TWW_HBAR_POS(bar_win, numerator, denominator);
	    if (pos != TWW_CUR_COL(bar_win))
	    {
		tww_putc(bar_win, TWT_ACS_CKBOARD(bar_win->terminal));
		tww_move_to(bar_win, 0, pos);
		tww_draw_block(bar_win);
		tww_move_to(bar_win, 0, pos);    /* Leave cursor at block */
		TWW_FLUSH_OUT(bar_win);
		TWW_RESTORE_WIN(bar_win);        /* Shouldn't be needed! */
	    }
	} else
	{
	    pos = TWW_VBAR_POS(bar_win, numerator, denominator);
	    if (pos != TWW_CUR_LINE(bar_win))
	    {
		tww_putc(bar_win, TWT_ACS_CKBOARD(bar_win->terminal));
		tww_move_to(bar_win, pos, 0);
		tww_draw_block(bar_win);
		tww_move_to(bar_win, pos, 0);    /* Leave cursor at block */
		TWW_FLUSH_OUT(bar_win);
		TWW_RESTORE_WIN(bar_win);        /* Shouldn't be needed! */
	    }
	}
	status = TWC_SUCCESS;
    } else
	status = TWC_FAILURE;
    return status;
}


void tww_draw_block(tww_win_t * win)
{
    int block_ch = TWT_ACS_BLOCK(win->terminal), modes;

    if (block_ch == (TWT_ACS_MISSING | ' '))
    {
	modes = TWW_CUR_MODES(win);
	TWW_SET_MODES(win, modes | TWC_MODE_REVERSE);
	tww_putc(win, block_ch);
	TWW_FLUSH_OUT(win);
	TWW_SET_MODES(win, modes);
    } else
	tww_putc(win, block_ch);
}
