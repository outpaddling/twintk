#include <stdlib.h>
#include "twintk_term.h"

void del_term(term_t ** term)
{
    term_t *t = *term;

    tw_idel_image(&t->image, 0);
    free(t);
    *term = NULL;
}
