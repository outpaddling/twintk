#include <string.h>
#include <ctype.h>
#include <xtend/math.h>
#include "twintk.h"

void tw_pprint_current(tw_win_t * win, tw_pfield_t * fields, int nfields)
{
    int c, d, original_modes = TW_WCUR_MODES(win);

    for (c = 0; c < nfields; ++c)
    {
	if (fields[c].data_type != TW_PMENU)
	{
	    tw_wmove_to(win, fields[c].line, fields[c].col);
	    tw_wputs(win, fields[c].prompt);
	    if (!TW_TNO_COLOR_VIDEO(win->terminal, TW_NCV_BOLD))
		TW_WSET_MODES(win, original_modes | TW_MODE_BOLD);
	}
	switch (fields[c].data_type)
	{
	case TW_PSTRING:
	case TW_PENUM:
	    tw_wblank_field(win, fields[c].field_len);
	    tw_wadd_string(win, fields[c].data.string_ptr, fields[c].field_len);
	    break;
	case TW_PSHORT:
	case TW_PINT:
	    d = TW_MAX(xt_digits(fields[c].int_max, 10),
	        xt_digits(fields[c].int_min, 10));
	    tw_wblank_field(win, d);
	    tw_wprintf(win, "%d", *fields[c].data.int_ptr);
	    break;
	case TW_PUINT:
	    d = TW_MAX(xt_digits(fields[c].uint_max, 10),
	        xt_digits(fields[c].uint_min, 10));
	    tw_wblank_field(win, d);
	    tw_wprintf(win, "%u", *fields[c].data.uint_ptr);
	    break;
	case TW_PLONG:
	    d = TW_MAX(xt_digits(fields[c].long_max, 10),
	        xt_digits(fields[c].long_min, 10));
	    tw_wblank_field(win, d);
	    tw_wprintf(win, "%ld", *fields[c].data.long_ptr);
	    break;
	case TW_PDOUBLE:
	    d = TW_MAX(xt_digits(fields[c].double_max, 10),
	        xt_digits(fields[c].double_min, 10));
	    tw_wblank_field(win, d);
	    tw_wprintf(win, "%f", *fields[c].data.double_ptr);
	    break;
	case TW_PMENU:
	    /*
	     * Display border 
	     */
	    tw_clear_image(&fields[c].win->image);
	    tw_wdraw_border(fields[c].win);
	    if (fields[c].win->bscroll_bar != NULL)
		tw_wdraw_scroll_bar(fields[c].win->bscroll_bar);
	    tw_wdisplay_strings(fields[c].win, fields[c].enum_list, 0);
	    TW_WRESTORE_WIN(fields[c].win);
	    break;
	default:
	    fprintf(stderr, "tw_pprint_current(): Invalid data type.\n");
	    return;
	}
	TW_WSET_MODES(win, original_modes);
    }
}
