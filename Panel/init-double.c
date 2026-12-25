#include <string.h>
#include <ctype.h>
//#include <xtend.h>
#include "twintk.h"

void tw_pinit_double(tw_panel_t * panel, int line, int col, double min,
    double max, char *prompt, char *help, double *double_ptr)
{
    tw_pfield_t *field;

    tw_pexpand_panel_if_needed(panel);
    field = TW_PNEXT_FIELD(panel);

    field->line = line;
    field->col = col;
    field->data_type = TW_PDOUBLE;
    field->double_min = min;
    field->double_max = max;
    field->prompt = prompt;
    field->help = help;
    field->data.double_ptr = double_ptr;
    field->field_len = 10;
}
