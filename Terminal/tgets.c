#include <stdio.h>
#include "twintk-term.h"

char *twt_gets(twt_term_t * terminal, char string[], int maxlen)
{
    char *p;
    int ch;

    for (p = string; (--maxlen) && ((ch = twt_getc(terminal)) != '\n'); ++p)
        *p = ch;
    *p = '\0';
    return (string);
}
