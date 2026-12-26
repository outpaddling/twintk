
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
#include "twintk-term.h"

int twt_set_modes(twt_term_t * terminal, int mode)
{
    int count = 0, fg, bg, save_mode = mode, color;

    /*
     * Don't bother with cookie glitch terminals - screen flashes, etc. 
     */
    if ((terminal->magic_cookie_glitch > 0))
    {
	TWI_SET_MODES(&terminal->image, save_mode);
	return 0;
    }

    /*
     * Some terminals can't change modes in color 
     */
    fg = TWT_CUR_FOREGROUND(terminal);
    bg = TWT_CUR_BACKGROUND(terminal);
    color = TWT_COLOR_TERM(terminal) && ((fg != TWC_WHITE) || (bg != TWC_BLACK));

    /*
     * Should be able to eliminate this 
     */
    /*
     * Needed for BSD console 
     */
    if (TWT_COLOR_TERM(terminal))
    {
	twt_set_foreground(terminal, TWC_WHITE);
	twt_set_background(terminal, TWC_BLACK);
    }

    if (mode & TWC_MODE_HIGHLIGHT)
    {
	if (terminal->enter_standout_mode != NULL)
	    mode |= TWC_MODE_STANDOUT;
	else if (terminal->enter_reverse_mode != NULL)
	    mode |= TWC_MODE_REVERSE;
	else if (terminal->enter_underline_mode != NULL)
	    mode |= TWC_MODE_UNDERLINE;
	else if (terminal->enter_blink_mode != NULL)
	    mode |= TWC_MODE_BLINK;
	else if (terminal->enter_bold_mode != NULL)
	    mode |= TWC_MODE_BOLD;
	else if (terminal->enter_dim_mode != NULL)
	    mode |= TWC_MODE_DIM;
    }

    /*
     * Shut off all current attribute modes: return to normal mode 
     */
    if (terminal->exit_attribute_mode != NULL)
    {
	++count;
	twt_raw_print(terminal, terminal->exit_attribute_mode);
    } else                      /* Works around missing exit_attr code in some cases */
    {
	/*
	 * adm5 uses same sequence to enter and exit standout 
	 */
	if ((terminal->exit_standout_mode != NULL) &&
	    (TWT_CUR_MODES(terminal) != TWC_MODE_NORMAL))
	{
	    twt_raw_print(terminal, terminal->exit_standout_mode);
	}
	if ((terminal->exit_underline_mode != NULL) &&
	    (TWT_CUR_MODES(terminal) & TWC_MODE_UNDERLINE))
	{
	    twt_raw_print(terminal, terminal->exit_underline_mode);
	}
    }
    if (terminal->exit_alt_charset_mode != NULL)
	twt_raw_print(terminal, terminal->exit_alt_charset_mode);

    /*
     * SCO OS5 - ACS mode must come before TWC_MODE_REVERSE 
     */
    if ((mode & TWC_MODE_ACS) && (terminal->enter_alt_charset_mode != NULL))
    {
	++count;
	twt_raw_print(terminal, terminal->enter_alt_charset_mode);
    }

    /*
     * Exit standout resets colors.  This is bad on xterm or rxvt
     * with a white on black scheme, since we want black on white
     * as a default 
     */
    if (TWT_COLOR_TERM(terminal))
    {
	twt_set_foreground(terminal, fg);
	twt_set_background(terminal, bg);
    }

    if ((mode & TWC_MODE_REVERSE) && (terminal->enter_reverse_mode != NULL) &&
        !(color && TWT_NCV(terminal, TWC_NCV_REVERSE)))
    {
	++count;
	twt_raw_print(terminal, terminal->enter_reverse_mode);
    }

    if ((mode & TWC_MODE_BLINK) && (terminal->enter_blink_mode != NULL) &&
        !(color && TWT_NCV(terminal, TWC_NCV_BLINK)))
    {
	++count;
	twt_raw_print(terminal, terminal->enter_blink_mode);
    }

    if ((mode & TWC_MODE_BOLD) && (terminal->enter_bold_mode != NULL)
        && !(color && TWT_NCV(terminal, TWC_NCV_BOLD)))
    {
	++count;
	/*
	 * if ( memcmp(terminal->term_type,"xterm",5) != 0 )
	 */
	twt_raw_print(terminal, terminal->enter_bold_mode);
    }

    if ((mode & TWC_MODE_DIM) && (terminal->enter_dim_mode != NULL) &&
        !(color && TWT_NCV(terminal, TWC_NCV_DIM)))
    {
	++count;
	twt_raw_print(terminal, terminal->enter_dim_mode);
    }

    if ((mode & TWC_MODE_UNDERLINE) && (terminal->enter_underline_mode != NULL) &&
        !(color && TWT_NCV(terminal, TWC_NCV_UNDERLINE)))
    {
	++count;
	twt_raw_print(terminal, terminal->enter_underline_mode);
    }

    if ((mode & TWC_MODE_STANDOUT) && (terminal->enter_standout_mode != NULL) &&
        !(color && TWT_NCV(terminal, TWC_NCV_STANDOUT)))
    {
	++count;
	twt_raw_print(terminal, terminal->enter_standout_mode);
    }

    TWI_SET_MODES(&terminal->image, save_mode);
    return (count);
}
