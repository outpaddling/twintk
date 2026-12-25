#include "twintk.h"

void tw_wdraw_scroll_bar(tw_win_t * bar_win)
{
    int line, col;

    tw_wset_foreground(bar_win, TW_WHITE);
    tw_wset_background(bar_win, TW_BLACK);
    TW_WSET_MODES(bar_win, TW_MODE_ACS);

    if (TW_WLINES(bar_win) == 1) /* Horizontal */
    {
	tw_wmove_to(bar_win, 0, 0);
	tw_wputc(bar_win, TW_ACS_LARROW(bar_win->terminal));
	tw_wdraw_block(bar_win);
	for (col = 2; col < TW_WCOLS(bar_win) - 1; ++col)
	    tw_wputc(bar_win, TW_ACS_CKBOARD(bar_win->terminal));
	tw_wputc(bar_win, TW_ACS_RARROW(bar_win->terminal));
	tw_wmove_to(bar_win, 0, 1);      /* Start block at origin */
    } else                      /* Vertical */
    {
	tw_wmove_to(bar_win, 0, 0);
	tw_wputc(bar_win, TW_ACS_UARROW(bar_win->terminal));
	tw_wmove_to(bar_win, 1, 0);
	tw_wdraw_block(bar_win);
	for (line = 2; line < TW_WLINES(bar_win) - 1; ++line)
	{
	    tw_wmove_to(bar_win, line, 0);
	    tw_wputc(bar_win, TW_ACS_CKBOARD(bar_win->terminal));
	}
	tw_wmove_to(bar_win, line, 0);
	tw_wputc(bar_win, TW_ACS_DARROW(bar_win->terminal));
	tw_wmove_to(bar_win, 1, 0);      /* Start block at origin */
    }
    TW_WFLUSH_OUT(bar_win);
    TW_WRESTORE_WIN(bar_win);    /* Shouldn't be needed! */
}


int tw_wmove_scroll_bar(tw_win_t * bar_win, int numerator, int denominator)
{
    int pos, status;

    if (numerator < denominator)
    {
	TW_WSET_MODES(bar_win, TW_MODE_ACS);
	if (TW_WLINES(bar_win) == 1)     /* Horizontal */
	{
	    pos = TW_WHBAR_POS(bar_win, numerator, denominator);
	    if (pos != TW_WCUR_COL(bar_win))
	    {
		tw_wputc(bar_win, TW_ACS_CKBOARD(bar_win->terminal));
		tw_wmove_to(bar_win, 0, pos);
		tw_wdraw_block(bar_win);
		tw_wmove_to(bar_win, 0, pos);    /* Leave cursor at block */
		TW_WFLUSH_OUT(bar_win);
		TW_WRESTORE_WIN(bar_win);        /* Shouldn't be needed! */
	    }
	} else
	{
	    pos = TW_WVBAR_POS(bar_win, numerator, denominator);
	    if (pos != TW_WCUR_LINE(bar_win))
	    {
		tw_wputc(bar_win, TW_ACS_CKBOARD(bar_win->terminal));
		tw_wmove_to(bar_win, pos, 0);
		tw_wdraw_block(bar_win);
		tw_wmove_to(bar_win, pos, 0);    /* Leave cursor at block */
		TW_WFLUSH_OUT(bar_win);
		TW_WRESTORE_WIN(bar_win);        /* Shouldn't be needed! */
	    }
	}
	status = TW_SUCCESS;
    } else
	status = TW_FAILURE;
    return status;
}


void tw_wdraw_block(tw_win_t * win)
{
    int block_ch = TW_ACS_BLOCK(win->terminal), modes;

    if (block_ch == (TW_ACS_MISSING | ' '))
    {
	modes = TW_WCUR_MODES(win);
	TW_WSET_MODES(win, modes | TW_MODE_REVERSE);
	tw_wputc(win, block_ch);
	TW_WFLUSH_OUT(win);
	TW_WSET_MODES(win, modes);
    } else
	tw_wputc(win, block_ch);
}
