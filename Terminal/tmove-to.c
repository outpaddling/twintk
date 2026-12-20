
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
#include <stdlib.h>
#include "twintk-term.h"

int tw_tmove_to(tw_term_t * terminal, int line, int col)
{
    int stat, old_modes;

    /*
     * if ( (TW_TCUR_LINE(terminal) == line) && (TW_TCUR_COL(terminal) == col) )
     * return TW_SUCCESS;
     */

    if (terminal->cursor_address != NULL)
    {
	if ((stat = tw_imove_to(&terminal->image, line, col)) == TW_SUCCESS)
	{
	    if (!terminal->move_standout_mode)
	    {
		old_modes = TW_TCUR_MODES(terminal);
		tw_tset_modes(terminal, TW_MODE_NORMAL);
		tw_traw_print(terminal, tw_tparm(terminal->cursor_address, line,
		        col));
		tw_tset_modes(terminal, old_modes);
	    }
	    /*
	     * else if ( strcmp(terminal->term_type,"xterm-color") == 0 )
	     * {
	     * int     fg,bg;
	     * 
	     * fg = TW_TCUR_FOREGROUND(terminal);
	     * bg = TW_TCUR_BACKGROUND(terminal);
	     * tw_tset_foreground(terminal,TW_TFOREGROUND(terminal,
	     * TW_TCUR_LINE(terminal),TW_TCUR_COL(terminal)));
	     * tw_tset_background(terminal,TW_TBACKGROUND(terminal,
	     * TW_TCUR_LINE(terminal),TW_TCUR_COL(terminal)));
	     * tw_traw_print(terminal,tw_tparm(terminal->cursor_address,line,col));
	     * TW_TFLUSH_OUT(terminal);
	     * tw_tset_foreground(terminal,fg);
	     * tw_tset_background(terminal,bg);
	     * }
	     */
	    else
		tw_traw_print(terminal, tw_tparm(terminal->cursor_address, line,
	                col));

	} else
	    fprintf(stderr, "tw_tmove_to(): Cannot update image.");
    } else
    {
	fprintf(stderr, "tw_tmove_to(): Terminal cannot address cursor.\n");
	exit(TW_FAILURE);
    }
    return stat;
}
