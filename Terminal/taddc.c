#include "twintk_term.h"

void tw_taddc(tw_term_t * terminal, int ch)
{
    int line, col;

#if 0
    int modes = 0;

    acs_missing = (ch & TW_ACS_MISSING) && (TW_TCUR_MODES(terminal) & TW_MODE_ACS);
    if (acs_missing)
    {
        modes = TW_TCUR_MODES(terminal);
        tw_tset_modes(terminal, modes & ~TW_MODE_ACS);
        ch &= ~TW_ACS_MISSING;     /* Strip off TW_ACS_MISSING flag */
    }
#endif

    TW_TFIND_CURSOR(terminal, line, col);
    putc(ch, terminal->fpout);
    tw_iaddc(&terminal->image, line, col, ch);
    ++TW_ICUR_COL(&terminal->image);
#if 0
    if (acs_missing)
        tw_tset_modes(terminal, modes);
#endif
}
