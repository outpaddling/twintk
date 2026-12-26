#include <string.h>
#include <ctype.h>
#include "twintk.h"

void
twp_init_enum(twp_panel_t * panel, int line, int col, int len, char *list[],
    char *prompt, char *help, char *string_ptr)
{
    twp_field_t *field;

    twp_expand_panel_if_needed(panel);
    field = TWP_NEXT_FIELD(panel);

    field->line = line;
    field->col = col;
    field->string_len = field->field_len = len;
    field->data_type = TWP_ENUM;
    field->prompt = prompt;
    field->enum_list = list;
    field->help = help;
    field->data.string_ptr = string_ptr;
}
