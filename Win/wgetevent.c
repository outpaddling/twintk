#include "twintk.h"

int tww_get_event(tww_win_t * win, twt_event_t * event)
{
    twt_event_t temp_event;

    twt_getevent(win->terminal, &temp_event);
    switch (temp_event.value)
    {
    case TWT_KEY_MOUSE:
	temp_event.mouse_line = temp_event.mouse_line - TWW_SCREEN_LINE(win);
	temp_event.mouse_col = temp_event.mouse_col - TWW_SCREEN_COL(win);
	break;
    default:
	break;
    }
    if (event != NULL)
	*event = temp_event;
    return temp_event.value;
}
