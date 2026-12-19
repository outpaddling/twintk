#include "twintk_term.h"

void taddc(term_t * terminal, int ch)
{
    int line, col;

#if 0
    int modes = 0;

    acs_missing = (ch & TW_ACS_MISSING) && (TCUR_MODES(terminal) & TW_MODE_ACS);
    if (acs_missing)
    {
        modes = TCUR_MODES(terminal);
        tset_modes(terminal, modes & ~TW_MODE_ACS);
        ch &= ~TW_ACS_MISSING;     /* Strip off TW_ACS_MISSING flag */
    }
#endif

    TFIND_CURSOR(terminal, line, col);
    putc(ch, terminal->fpout);
    tw_iaddc(&terminal->image, line, col, ch);
    ++TW_ICUR_COL(&terminal->image);
#if 0
    if (acs_missing)
        tset_modes(terminal, modes);
#endif
}
