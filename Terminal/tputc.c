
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
#include "twintk-term.h"

void twt_putc(twt_term_t * terminal, int ch)
{
    static int wrapped = 0;

#if 0
    acs_missing = (ch & TWT_ACS_MISSING) && (TWT_CUR_MODES(terminal) & TWC_MODE_ACS);
    if (acs_missing)
    {
	modes = TWT_CUR_MODES(terminal);
	twt_set_modes(terminal, modes & ~TWC_MODE_ACS);
	ch &= ~TWT_ACS_MISSING;     /* Strip off TWT_ACS_MISSING flag */
    }
#endif

    /*
     * Check for insert mode 
     */
    if (TWT_INSERT_MODE_ON(terminal))
    {
	twt_insert_ch(terminal, ch);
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
		if (TWT_CUR_LINE(terminal) == TWT_LINES(terminal) - 1)
		    twt_raw_print(terminal, terminal->scroll_forward);
		else
		    putc('\n', terminal->fpout);
	    }
	    if (TWI_CUR_COL(&terminal->image) == TWI_COLS(&terminal->image) - 1)
		wrapped = 1;
	    else
		wrapped = 0;
	}

	/*
	 * Update image - must be done AFTER screen update 
	 */
	twi_putc(&terminal->image, ch);
    }
#if 0
    if (acs_missing)
	twt_set_modes(terminal, modes);
#endif
}
