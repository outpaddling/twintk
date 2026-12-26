#include <stdlib.h>
#include "twintk-term.h"

void twt_del_term(twt_term_t ** term)
{
    twt_term_t *t = *term;

    twi_del_image(&t->image, 0);
    free(t);
    *term = NULL;
}
