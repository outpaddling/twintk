#include <string.h>
#include <ctype.h>
#include <xtend/math.h>
#include "twintk.h"

void tw_pinit_llong(tw_panel_t * panel, int line, int col, long long min,
    long long max, char *prompt, char *help, long long *llong_ptr)
{
    tw_pfield_t *field;

    tw_pexpand_panel_if_needed(panel);
    field = TW_PNEXT_FIELD(panel);

    field->line = line;
    field->col = col;
    field->data_type = TW_PLONG_LONG;
    field->llong_min = min;
    field->llong_max = max;
    field->prompt = prompt;
    field->help = help;
    field->data.llong_ptr = llong_ptr;
    /*
     * FIXME: need digits that takes long long 
     */
    field->field_len = TW_MAX(xt_digits(max, 10), xt_digits(min, 10));
}
