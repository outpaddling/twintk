#include <stdio.h>
#include "twintk-term.h"

char *tw_tgets(tw_term_t * terminal, char string[], int maxlen)
{
    char *p;
    int ch;

    for (p = string; (--maxlen) && ((ch = tw_tgetc(terminal)) != '\n'); ++p)
        *p = ch;
    *p = '\0';
    return (string);
}
