#include <string.h>
#include <ctype.h>
//#include <xtend.h>
#include "twintk.h"

void twp_init_double(twp_panel_t * panel, int line, int col, double min,
    double max, char *prompt, char *help, double *double_ptr)
{
    twp_field_t *field;

    twp_expand_panel_if_needed(panel);
    field = TWP_NEXT_FIELD(panel);

    field->line = line;
    field->col = col;
    field->data_type = TWP_DOUBLE;
    field->double_min = min;
    field->double_max = max;
    field->prompt = prompt;
    field->help = help;
    field->data.double_ptr = double_ptr;
    field->field_len = 10;
}
