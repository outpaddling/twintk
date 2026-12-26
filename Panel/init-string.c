#include <string.h>
#include <ctype.h>
#include "twintk.h"

void twp_init_string(twp_panel_t * panel, int line, int col, int string_len,
    int field_len, twc_str_t tw_str_type, char *prompt, char *help,
    char *string_ptr)
{
    twp_field_t *field;

    twp_expand_panel_if_needed(panel);
    field = TWP_NEXT_FIELD(panel);

    field->line = line;
    field->col = col;
    field->string_len = string_len;
    field->field_len = field_len;
    field->data_type = TWP_STRING;
    field->string_type = tw_str_type;
    field->prompt = prompt;
    field->help = help;
    field->data.string_ptr = string_ptr;
}
