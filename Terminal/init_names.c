#include <stdio.h>
#include "twintk_term.h"

void
init_names(term_t * terminal, char booleans[], short numbers[],
    char *strings[])
{
    int c;
    boolean *bptr;
    int *nptr;
    char **sptr;

    for (c = 0, bptr = &terminal->auto_left_margin; c < MAX_BOOLEANS;
        ++c, ++bptr)
        *bptr = booleans[c];

    for (c = 0, nptr = &terminal->columns; c < MAX_NUMBERS; ++c, ++nptr)
        *nptr = numbers[c];

    for (c = 0, sptr = &terminal->back_tab; c < MAX_STRINGS; ++c, ++sptr)
        *sptr = strings[c];
}
