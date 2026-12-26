#include <stdio.h>
#include "twintk-term.h"

void
twt_init_names(twt_term_t * terminal, char booleans[], short numbers[],
    char *strings[])
{
    int c;
    twc_boolean *bptr;
    int *nptr;
    char **sptr;

    for (c = 0, bptr = &terminal->auto_left_margin; c < TWT_MAX_BOOLEANS;
        ++c, ++bptr)
        *bptr = booleans[c];

    for (c = 0, nptr = &terminal->columns; c < TWT_MAX_NUMBERS; ++c, ++nptr)
        *nptr = numbers[c];

    for (c = 0, sptr = &terminal->back_tab; c < TWT_MAX_STRINGS; ++c, ++sptr)
        *sptr = strings[c];
}
