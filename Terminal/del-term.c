#include <stdlib.h>
#include "twintk-term.h"

void tw_del_term(tw_term_t ** term)
{
    tw_term_t *t = *term;

    twi_del_image(&t->image, 0);
    free(t);
    *term = NULL;
}
