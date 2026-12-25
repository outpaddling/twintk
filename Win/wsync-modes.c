#include "twintk.h"

void tw_wsync_modes(tw_win_t * win)
{
    if (TW_WCUR_MODES(win) != TW_TCUR_MODES((win)->terminal))
    {
	/*
	 * Some terminals can't change modes in color 
	 */
	tw_tset_modes((win)->terminal, TW_WCUR_MODES(win));
    }
}
