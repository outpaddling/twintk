#include <string.h>
#include <ctype.h>
#include <xtend/math.h>
#include "twintk.h"

void twp_init_int(twp_panel_t * panel, int line, int col, int min, int max,
    char *prompt, char *help, int *int_ptr)
{
    twp_field_t *field;

    twp_expand_panel_if_needed(panel);
    field = TWP_NEXT_FIELD(panel);

    field->line = line;
    field->col = col;
    field->int_min = min;
    field->int_max = max;
    field->prompt = prompt;
    field->help = help;

    field->data_type = TWP_INT;
    field->data.int_ptr = int_ptr;
    field->field_len = TWC_MAX(xt_digits((long)max, 10), xt_digits((long)min, 10));
}


void twp_init_uint(twp_panel_t * panel, int line, int col,
    unsigned int min, unsigned int max,
    char *prompt, char *help, unsigned int *uint_ptr)
{
    twp_field_t *field;

    twp_expand_panel_if_needed(panel);
    field = TWP_NEXT_FIELD(panel);

    field->line = line;
    field->col = col;
    field->uint_min = min;
    field->uint_max = max;
    field->prompt = prompt;
    field->help = help;

    field->data_type = TWP_UINT;
    field->data.uint_ptr = uint_ptr;
    /*
     * FIXME: Need unsigned digits 
     */
    field->field_len = TWC_MAX(xt_digits(max, 10), xt_digits(min, 10));
}
