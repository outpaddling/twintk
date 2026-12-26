#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <time.h>
#include "twintk-term.h"

int twt_addseq(twt_term_t * term, char *new_str, int value)
{
    int status;

    if (term->keymap == NULL)
        term->keymap = TWC_MALLOC(term->max_keys, twt_sequ_t);
    status = twt_st_add_seq(term->keymap, new_str, value, term->max_keys);
    if (status == TWT_SEQ_TABLE_FULL)
    {
        term->max_keys += TWT_MORE_KEYS;
        term->keymap = TWC_REALLOC(term->keymap, term->max_keys, twt_sequ_t);
        status = twt_st_add_seq(term->keymap, new_str, value, term->max_keys);
    }
    return status;
}
