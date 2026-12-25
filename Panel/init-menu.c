#include "twintk.h"

void tw_pinit_menu(tw_panel_t * panel, tw_win_t * win, int string_len,
    char *list[], char *help, char *string_ptr)
{
    tw_pfield_t *field;

    tw_pexpand_panel_if_needed(panel);
    field = TW_PNEXT_FIELD(panel);

    field->win = win;
    field->enum_list = list;
    field->string_len = string_len;
    field->data_type = TW_PMENU;
    field->help = help;
    field->data.string_ptr = string_ptr;
}
