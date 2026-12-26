#include "twintk.h"

int tww_dump_win(tww_win_t * win, char *filename)
{
    FILE *fp;
    int line, col;

    fp = fopen(filename, "w");
    if (fp == NULL)
	return TWC_FAILURE;
    for (line = 0; line < TWW_LINES(win); ++line)
    {
	for (col = 0; col < TWW_COLS(win); ++col)
	    putc(TWW_CHAR(win, line, col), fp);
	putc('\n', fp);
    }
    fclose(fp);
    return TWC_SUCCESS;
}
