
/*
    Copyright (c) 1994-2003, Jason W. Bacon, Acadix Software Systems
    All rights reserved.

    Redistribution and use in source and binary forms, with or without
    modification, are permitted provided that the following conditions are
    met:

    Redistributions of source code must retain the above copyright notice,
    this list of conditions and the following disclaimer. Redistributions
    in binary form must reproduce the above copyright notice, this list of
    conditions and the following disclaimer in the documentation and/or
    other materials provided with the distribution. 

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
    IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
    TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
    PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
    OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
    SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
    LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
    DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
    THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
    (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
    OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. 
*/

#include <stdio.h>
#include <string.h>
#include "twintk_term.h"

void tw_tputc(tw_term_t * terminal, int ch)
{
    static int wrapped = 0;

#if 0
    acs_missing = (ch & TW_ACS_MISSING) && (TW_TCUR_MODES(terminal) & TW_MODE_ACS);
    if (acs_missing)
    {
	modes = TW_TCUR_MODES(terminal);
	tw_tset_modes(terminal, modes & ~TW_MODE_ACS);
	ch &= ~TW_ACS_MISSING;     /* Strip off TW_ACS_MISSING flag */
    }
#endif

    /*
     * Check for insert mode 
     */
    if (TW_TINSERT_MODE_ON(terminal))
    {
	tw_tinsert_ch(terminal, ch);
    } else
    {
	/*
	 * Output to terminal 
	 */
	putc(ch, terminal->fpout);

	/*
	 * Scroll manually if newline glitch 
	 */
	if (terminal->eat_newline_glitch)
	{
	    if (wrapped && (ch == '\n'))
	    {
		if (TW_TCUR_LINE(terminal) == TW_TLINES(terminal) - 1)
		    tw_traw_print(terminal, terminal->scroll_forward);
		else
		    putc('\n', terminal->fpout);
	    }
	    if (TW_ICUR_COL(&terminal->image) == TW_ICOLS(&terminal->image) - 1)
		wrapped = 1;
	    else
		wrapped = 0;
	}

	/*
	 * Update image - must be done AFTER screen update 
	 */
	tw_iputc(&terminal->image, ch);
    }
#if 0
    if (acs_missing)
	tw_tset_modes(terminal, modes);
#endif
}
