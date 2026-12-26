#include "twintk-term.h"

void twt_addc(twt_term_t * terminal, int ch)
{
    int line, col;

#if 0
    int modes = 0;

    acs_missing = (ch & TWT_ACS_MISSING) && (TWT_CUR_MODES(terminal) & TWC_MODE_ACS);
    if (acs_missing)
    {
        modes = TWT_CUR_MODES(terminal);
        twt_set_modes(terminal, modes & ~TWC_MODE_ACS);
        ch &= ~TWT_ACS_MISSING;     /* Strip off TWT_ACS_MISSING flag */
    }
#endif

    TWT_FIND_CURSOR(terminal, line, col);
    putc(ch, terminal->fpout);
    twi_addc(&terminal->image, line, col, ch);
    ++TWI_CUR_COL(&terminal->image);
#if 0
    if (acs_missing)
        twt_set_modes(terminal, modes);
#endif
}
