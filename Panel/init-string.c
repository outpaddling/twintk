#include <string.h>
#include <ctype.h>
#include "twintk.h"

void tw_pinit_string(tw_panel_t * panel, int line, int col, int string_len,
    int field_len, tw_wstr_t tw_str_type, char *prompt, char *help,
    char *string_ptr)
{
    tw_pfield_t *field;

    tw_pexpand_panel_if_needed(panel);
    field = TW_PNEXT_FIELD(panel);

    field->line = line;
    field->col = col;
    field->string_len = string_len;
    field->field_len = field_len;
    field->data_type = TW_PSTRING;
    field->string_type = tw_str_type;
    field->prompt = prompt;
    field->help = help;
    field->data.string_ptr = string_ptr;
}
