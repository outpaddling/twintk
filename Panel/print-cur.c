#include <string.h>
#include <ctype.h>
#include <xtend/math.h>
#include "twintk.h"

void twp_print_current(tww_win_t * win, twp_field_t * fields, int nfields)
{
    int c, d, original_modes = TWW_CUR_MODES(win);

    for (c = 0; c < nfields; ++c)
    {
	if (fields[c].data_type != TWP_MENU)
	{
	    tww_move_to(win, fields[c].line, fields[c].col);
	    tww_puts(win, fields[c].prompt);
	    if (!TWT_NO_COLOR_VIDEO(win->terminal, TWC_NCV_BOLD))
		TWW_SET_MODES(win, original_modes | TWC_MODE_BOLD);
	}
	switch (fields[c].data_type)
	{
	case TWP_STRING:
	case TWP_ENUM:
	    tww_blank_field(win, fields[c].field_len);
	    tww_add_string(win, fields[c].data.string_ptr, fields[c].field_len);
	    break;
	case TWP_SHORT:
	case TWP_INT:
	    d = TWC_MAX(xt_digits(fields[c].int_max, 10),
	        xt_digits(fields[c].int_min, 10));
	    tww_blank_field(win, d);
	    tww_printf(win, "%d", *fields[c].data.int_ptr);
	    break;
	case TWP_UINT:
	    d = TWC_MAX(xt_digits(fields[c].uint_max, 10),
	        xt_digits(fields[c].uint_min, 10));
	    tww_blank_field(win, d);
	    tww_printf(win, "%u", *fields[c].data.uint_ptr);
	    break;
	case TWP_LONG:
	    d = TWC_MAX(xt_digits(fields[c].long_max, 10),
	        xt_digits(fields[c].long_min, 10));
	    tww_blank_field(win, d);
	    tww_printf(win, "%ld", *fields[c].data.long_ptr);
	    break;
	case TWP_DOUBLE:
	    d = TWC_MAX(xt_digits(fields[c].double_max, 10),
	        xt_digits(fields[c].double_min, 10));
	    tww_blank_field(win, d);
	    tww_printf(win, "%f", *fields[c].data.double_ptr);
	    break;
	case TWP_MENU:
	    /*
	     * Display border 
	     */
	    twi_clear_image(&fields[c].win->image);
	    tww_draw_border(fields[c].win);
	    if (fields[c].win->bscroll_bar != NULL)
		tww_draw_scroll_bar(fields[c].win->bscroll_bar);
	    tww_display_strings(fields[c].win, fields[c].enum_list, 0);
	    TWW_RESTORE_WIN(fields[c].win);
	    break;
	default:
	    fprintf(stderr, "twp_print_current(): Invalid data type.\n");
	    return;
	}
	TWW_SET_MODES(win, original_modes);
    }
}
