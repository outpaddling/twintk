#include "twintk.h"

void twp_init_menu(twp_panel_t * panel, tww_win_t * win, int string_len,
    char *list[], char *help, char *string_ptr)
{
    twp_field_t *field;

    twp_expand_panel_if_needed(panel);
    field = TWP_NEXT_FIELD(panel);

    field->win = win;
    field->enum_list = list;
    field->string_len = string_len;
    field->data_type = TWP_MENU;
    field->help = help;
    field->data.string_ptr = string_ptr;
}
