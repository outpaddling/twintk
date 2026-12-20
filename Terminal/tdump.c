#include "twintk-term.h"

int tw_tdump(tw_term_t * term, char *filename)
{
    FILE *fp;
    int line, col;

    fp = fopen(filename, "w");
    if (fp == NULL)
        return TW_FAILURE;
    for (line = 0; line < TW_TLINES(term); ++line)
    {
        for (col = 0; col < TW_TCOLS(term); ++col)
            putc(TW_TCHAR(term, line, col), fp);
        putc('\n', fp);
    }
    fclose(fp);
    return TW_SUCCESS;
}
