#include <string.h>
#include <ctype.h>
#include <xtend/math.h>
#include "twintk.h"

void twp_init_long(twp_panel_t * panel, int line, int col, long min, long max,
    char *prompt, char *help, long *long_ptr)
{
    twp_field_t *field;

    twp_expand_panel_if_needed(panel);
    field = TWP_NEXT_FIELD(panel);

    field->line = line;
    field->col = col;
    field->data_type = TWP_LONG;
    field->long_min = min;
    field->long_max = max;
    field->prompt = prompt;
    field->help = help;
    field->data.long_ptr = long_ptr;
    field->field_len = TWC_MAX(xt_digits(max, 10), xt_digits(min, 10));
}
