#include "twintk.h"

void tww_sync_modes(tww_win_t * win)
{
    if (TWW_CUR_MODES(win) != TWT_CUR_MODES((win)->terminal))
    {
	/*
	 * Some terminals can't change modes in color 
	 */
	twt_set_modes((win)->terminal, TWW_CUR_MODES(win));
    }
}
