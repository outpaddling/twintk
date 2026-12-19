#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <time.h>
#include "twintk_term.h"

int taddseq(term_t * term, char *new_str, int value)
{
    int status;

    if (term->keymap == NULL)
        term->keymap = TW_MALLOC(term->max_keys, sequ_t);
    status = add_seq(term->keymap, new_str, value, term->max_keys);
    if (status == SEQ_TABLE_FULL)
    {
        term->max_keys += TW_MORE_KEYS;
        term->keymap = TW_REALLOC(term->keymap, term->max_keys, sequ_t);
        status = add_seq(term->keymap, new_str, value, term->max_keys);
    }
    return status;
}
