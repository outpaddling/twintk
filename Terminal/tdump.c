#include "twintk-term.h"

int twt_dump(twt_term_t * term, char *filename)
{
    FILE *fp;
    int line, col;

    fp = fopen(filename, "w");
    if (fp == NULL)
        return TWC_FAILURE;
    for (line = 0; line < TWT_LINES(term); ++line)
    {
        for (col = 0; col < TWT_COLS(term); ++col)
            putc(TWT_CHAR(term, line, col), fp);
        putc('\n', fp);
    }
    fclose(fp);
    return TWC_SUCCESS;
}
