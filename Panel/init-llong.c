#include <string.h>
#include <ctype.h>
#include <xtend/math.h>
#include "twintk.h"

void twp_init_llong(twp_panel_t * panel, int line, int col, long long min,
    long long max, char *prompt, char *help, long long *llong_ptr)
{
    twp_field_t *field;

    twp_expand_panel_if_needed(panel);
    field = TWP_NEXT_FIELD(panel);

    field->line = line;
    field->col = col;
    field->data_type = TWP_LONG_LONG;
    field->llong_min = min;
    field->llong_max = max;
    field->prompt = prompt;
    field->help = help;
    field->data.llong_ptr = llong_ptr;
    /*
     * FIXME: need digits that takes long long 
     */
    field->field_len = TWC_MAX(xt_digits(max, 10), xt_digits(min, 10));
}
