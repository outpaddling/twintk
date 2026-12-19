#include "twintk_term.h"

int tdump(term_t * term, char *filename)
{
    FILE *fp;
    int line, col;

    fp = fopen(filename, "w");
    if (fp == NULL)
        return TW_FAILURE;
    for (line = 0; line < TLINES(term); ++line)
    {
        for (col = 0; col < TCOLS(term); ++col)
            putc(TCHAR(term, line, col), fp);
        putc('\n', fp);
    }
    fclose(fp);
    return TW_SUCCESS;
}
