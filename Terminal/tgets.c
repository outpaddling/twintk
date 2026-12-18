#include <stdio.h>
#include "twintk_term.h"

char *tgets(term_t * terminal, char string[], int maxlen)
{
    char *p;
    int ch;

    for (p = string; (--maxlen) && ((ch = tgetc(terminal)) != '\n'); ++p)
        *p = ch;
    *p = '\0';
    return (string);
}
