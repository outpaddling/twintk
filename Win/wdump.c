#include "twintk.h"

int tw_wdump_win(tw_win_t * win, char *filename)
{
    FILE *fp;
    int line, col;

    fp = fopen(filename, "w");
    if (fp == NULL)
	return TW_FAILURE;
    for (line = 0; line < TW_WLINES(win); ++line)
    {
	for (col = 0; col < TW_WCOLS(win); ++col)
	    putc(TW_WCHAR(win, line, col), fp);
	putc('\n', fp);
    }
    fclose(fp);
    return TW_SUCCESS;
}
