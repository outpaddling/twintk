#include <stdio.h>
#include "twintk_term.h"

void
tw_tinit_names(tw_term_t * terminal, char booleans[], short numbers[],
    char *strings[])
{
    int c;
    boolean *bptr;
    int *nptr;
    char **sptr;

    for (c = 0, bptr = &terminal->auto_left_margin; c < TW_MAX_BOOLEANS;
        ++c, ++bptr)
        *bptr = booleans[c];

    for (c = 0, nptr = &terminal->columns; c < TW_MAX_NUMBERS; ++c, ++nptr)
        *nptr = numbers[c];

    for (c = 0, sptr = &terminal->back_tab; c < TW_MAX_STRINGS; ++c, ++sptr)
        *sptr = strings[c];
}
