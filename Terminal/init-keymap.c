#include <string.h>
#include "twintk-term.h"

/*
 * Set up key map from terminfo database.
 * Place desired function first in case of collisions between sequences
 * so that the preferred function overrides the other(s).
 * e.g. down arrow key sends same code as enter on some terminals,
 * so put return earlier in code below.
 */

void tw_tinit_keymap(tw_term_t * terminal)
{
    /*
     * Add Terminfo-defined keys or common defaults for things
     * like BS and DEL if not defined 
     */

    if (terminal->key_enter != NULL)
        tw_taddseq(terminal, terminal->key_enter, TW_KEY_ENTER);

    /*
     * Return and Enter keys differ on some terminals (e.g. vt220), so
     * * add \r in any case.  Also override \r as key_refresh for vtxxx
     * * below (DEC Unix bug).  Check for backspace collision first (dg200) 
     */
    if (((terminal->key_enter == NULL)
            || (strcmp(terminal->key_enter, "\r") != 0))
        && ((terminal->key_backspace != NULL)
            && (strcmp(terminal->key_backspace, "\r") != 0)))
        tw_taddseq(terminal, "\r", TW_KEY_ENTER);

    /*
     * Arrow keys - these come first so they override colliding keys 
     */
    if (terminal->key_left != NULL)
        tw_taddseq(terminal, terminal->key_left, TW_KEY_LEFT);
    if (terminal->key_right != NULL)
        tw_taddseq(terminal, terminal->key_right, TW_KEY_RIGHT);
    if (terminal->key_down != NULL)
        tw_taddseq(terminal, terminal->key_down, TW_KEY_DOWN);
    if (terminal->key_up != NULL)
        tw_taddseq(terminal, terminal->key_up, TW_KEY_UP);

    /*
     * Motion keys.  Put here before BS for dg200 HOME=\b 
     */
    if (terminal->key_home != NULL)
        tw_taddseq(terminal, terminal->key_home, TW_KEY_HOME);
    if (terminal->key_npage != NULL)
        tw_taddseq(terminal, terminal->key_npage, TW_KEY_NPAGE);
    if (terminal->key_ppage != NULL)
        tw_taddseq(terminal, terminal->key_ppage, TW_KEY_PPAGE);
    if (terminal->key_end != NULL)
        tw_taddseq(terminal, terminal->key_end, TW_KEY_END);

    /*
     * Should come after down arrow so arrows works on collision 
     */
    /*
     * e.g. tvi and adm series use \b for both backspace and down arrow 
     */
    if (terminal->key_backspace != NULL)
    {
        tw_taddseq(terminal, terminal->key_backspace, TW_KEY_BACKSPACE);
        if (*terminal->key_backspace != '\b')
            tw_taddseq(terminal, "\b", TW_KEY_BACKSPACE);
    } else
        tw_taddseq(terminal, "\b", TW_KEY_BACKSPACE);

    /*
     * Delete key 
     */
    if (terminal->key_dc != NULL)
    {
        /*
         * fprintf(stderr,"Adding %d as key_dc...\n",*terminal->key_dc); 
         */
        tw_taddseq(terminal, terminal->key_dc, TW_KEY_DC);
    }

    /*
     * Mouse 
     */
    if (terminal->key_mouse != NULL)
        tw_taddseq(terminal, terminal->key_mouse, TW_KEY_MOUSE);

    /*
     * Function keys 
     */
    if (terminal->key_f0 != NULL)
        tw_taddseq(terminal, terminal->key_f0, TW_KEY_F0);
    if (terminal->key_f1 != NULL)
        tw_taddseq(terminal, terminal->key_f1, TW_KEY_F1);
    if (terminal->key_f2 != NULL)
        tw_taddseq(terminal, terminal->key_f2, TW_KEY_F2);
    if (terminal->key_f3 != NULL)
        tw_taddseq(terminal, terminal->key_f3, TW_KEY_F3);
    if (terminal->key_f4 != NULL)
        tw_taddseq(terminal, terminal->key_f4, TW_KEY_F4);
    if (terminal->key_f5 != NULL)
        tw_taddseq(terminal, terminal->key_f5, TW_KEY_F5);
    if (terminal->key_f6 != NULL)
        tw_taddseq(terminal, terminal->key_f6, TW_KEY_F6);
    if (terminal->key_f7 != NULL)
        tw_taddseq(terminal, terminal->key_f7, TW_KEY_F7);
    if (terminal->key_f8 != NULL)
        tw_taddseq(terminal, terminal->key_f8, TW_KEY_F8);
    if (terminal->key_f9 != NULL)
        tw_taddseq(terminal, terminal->key_f9, TW_KEY_F9);
    if (terminal->key_f10 != NULL)
        tw_taddseq(terminal, terminal->key_f10, TW_KEY_F10);
    if (terminal->key_f11 != NULL)
        tw_taddseq(terminal, terminal->key_f11, TW_KEY_F11);
    if (terminal->key_f12 != NULL)
        tw_taddseq(terminal, terminal->key_f12, TW_KEY_F12);

    /*
     * Insert character/insert mode 
     */
    if (terminal->key_ic != NULL)
        tw_taddseq(terminal, terminal->key_ic, TW_KEY_IC);

    /*
     * Delete line 
     */
    if (terminal->key_dl != NULL)
        tw_taddseq(terminal, terminal->key_dl, TW_KEY_DL);

    /*
     * Clear to end of line 
     */
    if (terminal->key_eol != NULL)
        tw_taddseq(terminal, terminal->key_eol, TW_KEY_EOL);

    /*
     * Insert line 
     */
    if (terminal->key_il != NULL)
        tw_taddseq(terminal, terminal->key_il, TW_KEY_IL);

    if (terminal->key_help != NULL)
        tw_taddseq(terminal, terminal->key_help, TW_KEY_HELP);
    if (terminal->key_undo != NULL)
        tw_taddseq(terminal, terminal->key_undo, TW_KEY_UNDO);
    if (terminal->key_btab != NULL)
        tw_taddseq(terminal, terminal->key_btab, TW_KEY_BTAB);
    if (terminal->key_find != NULL)
        tw_taddseq(terminal, terminal->key_find, TW_KEY_FIND);
    if (terminal->key_mark != NULL)
        tw_taddseq(terminal, terminal->key_mark, TW_KEY_MARK);
    if (terminal->key_copy != NULL)
        tw_taddseq(terminal, terminal->key_copy, TW_KEY_COPY);

    /*
     * Workaround DEC Unix bug with \r for refresh key 
     */
    if (terminal->key_refresh != NULL)
        tw_taddseq(terminal, terminal->key_refresh, TW_KEY_REFRESH);

    if (terminal->key_replace != NULL)
        tw_taddseq(terminal, terminal->key_replace, TW_KEY_REPLACE);
    if (terminal->key_save != NULL)
        tw_taddseq(terminal, terminal->key_save, TW_KEY_SAVE);

#if 0
    /*
     * Stuff that doesn't appear to be useful at the moment 
     */
    /*
     * Includes key_f13 and beyond 
     */
    if (terminal->key_catab != NULL)
        tw_taddseq(terminal, terminal->key_catab, TW_KEY_CATAB);
    if (terminal->key_clear != NULL)
        tw_taddseq(terminal, terminal->key_clear, TW_KEY_CLEAR);
    if (terminal->key_ctab != NULL)
        tw_taddseq(terminal, terminal->key_ctab, TW_KEY_CTAB);
    if (terminal->key_eic != NULL)
        tw_taddseq(terminal, terminal->key_eic, TW_KEY_EIC);
    if (terminal->key_eos != NULL)
        tw_taddseq(terminal, terminal->key_eos, TW_KEY_EOS);
    if (terminal->key_ll != NULL)
        tw_taddseq(terminal, terminal->key_ll, TW_KEY_LL);
    if (terminal->key_sf != NULL)
        tw_taddseq(terminal, terminal->key_sf, TW_KEY_SF);
    if (terminal->key_sr != NULL)
        tw_taddseq(terminal, terminal->key_sr, TW_KEY_SR);
    if (terminal->key_stab != NULL)
        tw_taddseq(terminal, terminal->key_stab, TW_KEY_STAB);
    if (terminal->pkey_key != NULL)
        tw_taddseq(terminal, terminal->pkey_key, TW_PKEY_KEY);
    if (terminal->pkey_local != NULL)
        tw_taddseq(terminal, terminal->pkey_local, TW_PKEY_LOCAL);
    if (terminal->pkey_xmit != NULL)
        tw_taddseq(terminal, terminal->pkey_xmit, TW_PKEY_XMIT);
    if (terminal->key_a1 != NULL)
        tw_taddseq(terminal, terminal->key_a1, TW_KEY_A1);
    if (terminal->key_a3 != NULL)
        tw_taddseq(terminal, terminal->key_a3, TW_KEY_A3);
    if (terminal->key_b2 != NULL)
        tw_taddseq(terminal, terminal->key_b2, TW_KEY_B2);
    if (terminal->key_c1 != NULL)
        tw_taddseq(terminal, terminal->key_c1, TW_KEY_C1);
    if (terminal->key_c3 != NULL)
        tw_taddseq(terminal, terminal->key_c3, TW_KEY_C3);
    if (terminal->key_beg != NULL)
        tw_taddseq(terminal, terminal->key_beg, TW_KEY_BEG);
    if (terminal->key_cancel != NULL)
        tw_taddseq(terminal, terminal->key_cancel, TW_KEY_CANCEL);
    if (terminal->key_close != NULL)
        tw_taddseq(terminal, terminal->key_close, TW_KEY_CLOSE);
    if (terminal->key_command != NULL)
        tw_taddseq(terminal, terminal->key_command, TW_KEY_COMMAND);
    if (terminal->key_create != NULL)
        tw_taddseq(terminal, terminal->key_create, TW_KEY_CREATE);
    if (terminal->key_exit != NULL)
        tw_taddseq(terminal, terminal->key_exit, TW_KEY_EXIT);
    if (terminal->key_message != NULL)
        tw_taddseq(terminal, terminal->key_message, TW_KEY_MESSAGE);
    if (terminal->key_move != NULL)
        tw_taddseq(terminal, terminal->key_move, TW_KEY_MOVE);
    if (terminal->key_next != NULL)
        tw_taddseq(terminal, terminal->key_next, TW_KEY_NEXT);
    if (terminal->key_open != NULL)
        tw_taddseq(terminal, terminal->key_open, TW_KEY_OPEN);
    if (terminal->key_options != NULL)
        tw_taddseq(terminal, terminal->key_options, TW_KEY_OPTIONS);
    if (terminal->key_previous != NULL)
        tw_taddseq(terminal, terminal->key_previous, TW_KEY_PREVIOUS);
    if (terminal->key_print != NULL)
        tw_taddseq(terminal, terminal->key_print, TW_KEY_PRINT);
    if (terminal->key_redo != NULL)
        tw_taddseq(terminal, terminal->key_redo, TW_KEY_REDO);
    if (terminal->key_reference != NULL)
        tw_taddseq(terminal, terminal->key_reference, TW_KEY_REFERENCE);
    if (terminal->key_restart != NULL)
        tw_taddseq(terminal, terminal->key_restart, TW_KEY_RESTART);
    if (terminal->key_resume != NULL)
        tw_taddseq(terminal, terminal->key_resume, TW_KEY_RESUME);
    if (terminal->key_suspend != NULL)
        tw_taddseq(terminal, terminal->key_suspend, TW_KEY_SUSPEND);
    if (terminal->key_sbeg != NULL)
        tw_taddseq(terminal, terminal->key_sbeg, TW_KEY_SBEG);
    if (terminal->key_scancel != NULL)
        tw_taddseq(terminal, terminal->key_scancel, TW_KEY_SCANCEL);
    if (terminal->key_scommand != NULL)
        tw_taddseq(terminal, terminal->key_scommand, TW_KEY_SCOMMAND);
    if (terminal->key_scopy != NULL)
        tw_taddseq(terminal, terminal->key_scopy, TW_KEY_SCOPY);
    if (terminal->key_screate != NULL)
        tw_taddseq(terminal, terminal->key_screate, TW_KEY_SCREATE);
    if (terminal->key_sdc != NULL)
        tw_taddseq(terminal, terminal->key_sdc, TW_KEY_SDC);
    if (terminal->key_sdl != NULL)
        tw_taddseq(terminal, terminal->key_sdl, TW_KEY_SDL);
    if (terminal->key_select != NULL)
        tw_taddseq(terminal, terminal->key_select, TW_KEY_SELECT);
    if (terminal->key_send != NULL)
        tw_taddseq(terminal, terminal->key_send, TW_KEY_SEND);
    if (terminal->key_seol != NULL)
        tw_taddseq(terminal, terminal->key_seol, TW_KEY_SEOL);
    if (terminal->key_sexit != NULL)
        tw_taddseq(terminal, terminal->key_sexit, TW_KEY_SEXIT);
    if (terminal->key_sfind != NULL)
        tw_taddseq(terminal, terminal->key_sfind, TW_KEY_SFIND);
    if (terminal->key_shelp != NULL)
        tw_taddseq(terminal, terminal->key_shelp, TW_KEY_SHELP);
    if (terminal->key_shome != NULL)
        tw_taddseq(terminal, terminal->key_shome, TW_KEY_SHOME);
    if (terminal->key_sic != NULL)
        tw_taddseq(terminal, terminal->key_sic, TW_KEY_SIC);
    if (terminal->key_sleft != NULL)
        tw_taddseq(terminal, terminal->key_sleft, TW_KEY_SLEFT);
    if (terminal->key_smessage != NULL)
        tw_taddseq(terminal, terminal->key_smessage, TW_KEY_SMESSAGE);
    if (terminal->key_smove != NULL)
        tw_taddseq(terminal, terminal->key_smove, TW_KEY_SMOVE);
    if (terminal->key_snext != NULL)
        tw_taddseq(terminal, terminal->key_snext, TW_KEY_SNEXT);
    if (terminal->key_soptions != NULL)
        tw_taddseq(terminal, terminal->key_soptions, TW_KEY_SOPTIONS);
    if (terminal->key_sprevious != NULL)
        tw_taddseq(terminal, terminal->key_sprevious, TW_KEY_SPREVIOUS);
    if (terminal->key_sprint != NULL)
        tw_taddseq(terminal, terminal->key_sprint, TW_KEY_SPRINT);
    if (terminal->key_sredo != NULL)
        tw_taddseq(terminal, terminal->key_sredo, TW_KEY_SREDO);
    if (terminal->key_sreplace != NULL)
        tw_taddseq(terminal, terminal->key_sreplace, TW_KEY_SREPLACE);
    if (terminal->key_sright != NULL)
        tw_taddseq(terminal, terminal->key_sright, TW_KEY_SRIGHT);
    if (terminal->key_srsume != NULL)
        tw_taddseq(terminal, terminal->key_srsume, TW_KEY_SRSUME);
    if (terminal->key_ssave != NULL)
        tw_taddseq(terminal, terminal->key_ssave, TW_KEY_SSAVE);
    if (terminal->key_ssuspend != NULL)
        tw_taddseq(terminal, terminal->key_ssuspend, TW_KEY_SSUSPEND);
    if (terminal->key_sundo != NULL)
        tw_taddseq(terminal, terminal->key_sundo, TW_KEY_SUNDO);
#endif

    /*
     * Fixes 
     */
    if ((memcmp(terminal->term_type, "vt", 2) == 0) ||
        (strstr(terminal->term_type, "xterm") != NULL) ||
        (strstr(terminal->term_type, "rxvt") != NULL) ||
        (memcmp(terminal->term_type, "gnome", 5) == 0) ||
        (memcmp(terminal->term_type, "xfce", 4) == 0) ||
        (memcmp(terminal->term_type, "ansi", 4) == 0) ||
        /*
         * xfce4 Terminal has wrong magic sequences for arrow keys
         * Database says, e.g. \EOC, Terminal sends \E-[C
         */
        (strcmp(terminal->term_type, "Terminal") == 0))
        vtxxx_keys(terminal);
}


/***************************************************************************
 * Description:
 *  The DEC vtXXX based descriptions are hopelessly hosed. 
 *  There's a wide variety of xterm-* terminal emulators that
 *  send vastly different key sequences for Del, Backspace, F*, etc.
 *  Choosing the right entry from among xterm, xtermc, xterm-color, etc.
 *  is next to impossible, since it can't be known whether the
 *  user is actually using an xterm, rxvt, konsole, gnome-terminal,
 *  yada yada.  This function masks some of the differences by
 *  enabling common vtxxx/xterm* key sequences if they're not in
 *  the chosen entry.  E.g., if the terminfo entry says F1 is \033OP
 *  and the user's terminal emulator actually sends \033[11~, the
 *  twintk application will work since both are mapped to TW_KEY_F1
 *  after running vtxxx_keys().
 ***************************************************************************/

void vtxxx_keys(tw_term_t * term)
{
    /*
     * If DEL is not defined as the delete char, use it for backspace.
     * (vtXXX standard) 
     */
    /*
     * The DEL key should be defined as an escape sequence. 
     */
    if ((term->key_dc == NULL) || (strcmp(term->key_dc, "\177") != 0))
        tw_taddseq(term, "\177", TW_KEY_BACKSPACE);

    /*
     * Alternative arrow key sequences 
     */
    if ((term->key_up == NULL) || strcmp(term->key_up, "\033[A"))
        tw_taddseq(term, "\033[A", TW_KEY_UP);
    if ((term->key_down == NULL) || strcmp(term->key_down, "\033[B"))
        tw_taddseq(term, "\033[B", TW_KEY_DOWN);
    if ((term->key_right == NULL) || strcmp(term->key_right, "\033[C"))
        tw_taddseq(term, "\033[C", TW_KEY_RIGHT);
    if ((term->key_left == NULL) || strcmp(term->key_left, "\033[D"))
        tw_taddseq(term, "\033[D", TW_KEY_LEFT);

    if ((term->key_up == NULL) || strcmp(term->key_up, "\033OA"))
        tw_taddseq(term, "\033OA", TW_KEY_UP);
    if ((term->key_down == NULL) || strcmp(term->key_down, "\033OB"))
        tw_taddseq(term, "\033OB", TW_KEY_DOWN);
    if ((term->key_right == NULL) || strcmp(term->key_right, "\033OC"))
        tw_taddseq(term, "\033OC", TW_KEY_RIGHT);
    if ((term->key_left == NULL) || strcmp(term->key_left, "\033OD"))
        tw_taddseq(term, "\033OD", TW_KEY_LEFT);

    if ((term->key_ppage == NULL) || strcmp(term->key_ppage, "\033[I"))
        tw_taddseq(term, "\033[I", TW_KEY_PPAGE);
    if ((term->key_npage == NULL) || strcmp(term->key_npage, "\033[G"))
        tw_taddseq(term, "\033[G", TW_KEY_NPAGE);
    if ((term->key_ppage == NULL) || strcmp(term->key_ppage, "\033[5~"))
        tw_taddseq(term, "\033[5~", TW_KEY_PPAGE);
    if ((term->key_npage == NULL) || strcmp(term->key_npage, "\033[6~"))
        tw_taddseq(term, "\033[6~", TW_KEY_NPAGE);

    if ((term->key_end == NULL) || strcmp(term->key_end, "\033[F"))
        tw_taddseq(term, "\033[F", TW_KEY_END);
    if ((term->key_home == NULL) || strcmp(term->key_home, "\033[H"))
        tw_taddseq(term, "\033[H", TW_KEY_HOME);
    if ((term->key_end == NULL) || strcmp(term->key_end, "\033[K"))
        tw_taddseq(term, "\033[K", TW_KEY_END);
    if ((term->key_home == NULL) || strcmp(term->key_home, "\033[1~"))
        tw_taddseq(term, "\033[1~", TW_KEY_HOME);
    if ((term->key_end == NULL) || strcmp(term->key_end, "\033[4~"))
        tw_taddseq(term, "\033[4~", TW_KEY_END);
    if ((term->key_dc == NULL) || strcmp(term->key_dc, "\033[3~"))
        tw_taddseq(term, "\033[3~", TW_KEY_DC);

    if ((term->key_f1 == NULL) || strcmp(term->key_f1, "\033OP"))
        tw_taddseq(term, "\033OP", TW_KEY_F1);
    if ((term->key_f2 == NULL) || strcmp(term->key_f2, "\033OQ"))
        tw_taddseq(term, "\033OQ", TW_KEY_F2);
    if ((term->key_f3 == NULL) || strcmp(term->key_f3, "\033OR"))
        tw_taddseq(term, "\033OR", TW_KEY_F3);
    if ((term->key_f4 == NULL) || strcmp(term->key_f4, "\033OS"))
        tw_taddseq(term, "\033OS", TW_KEY_F4);
    if ((term->key_f5 == NULL) || strcmp(term->key_f4, "\033OS"))
        tw_taddseq(term, "\033OT", TW_KEY_F5);
    if ((term->key_f6 == NULL) || strcmp(term->key_f4, "\033OS"))
        tw_taddseq(term, "\033OU", TW_KEY_F6);
    if ((term->key_f7 == NULL) || strcmp(term->key_f4, "\033OS"))
        tw_taddseq(term, "\033OV", TW_KEY_F7);
    if ((term->key_f8 == NULL) || strcmp(term->key_f4, "\033OS"))
        tw_taddseq(term, "\033OW", TW_KEY_F8);
    if ((term->key_f9 == NULL) || strcmp(term->key_f4, "\033OS"))
        tw_taddseq(term, "\033OX", TW_KEY_F9);

    /*
     * FreeBSD xterm fix 
     */
    if ((term->key_home == NULL) || strcmp(term->key_home, "\033OH"))
        tw_taddseq(term, "\033OH", TW_KEY_HOME);
    if ((term->key_end == NULL) || strcmp(term->key_end, "\033OF"))
        tw_taddseq(term, "\033OF", TW_KEY_END);       /* ctwm */

    /*
     * Coherent and MIPS xterm 
     */
    if ((term->key_end == NULL) || strcmp(term->key_end, "\033[\310"))
        tw_taddseq(term, "\033[\310", TW_KEY_END);
    if ((term->key_ic == NULL) || strcmp(term->key_ic, "\033[2~"))
        tw_taddseq(term, "\033[2~", TW_KEY_IC);
    if ((term->key_f1 == NULL) || strcmp(term->key_f1, "\033[11~"))
        tw_taddseq(term, "\033[11~", TW_KEY_F1);
    if ((term->key_f2 == NULL) || strcmp(term->key_f2, "\033[12~"))
        tw_taddseq(term, "\033[12~", TW_KEY_F2);
    if ((term->key_f3 == NULL) || strcmp(term->key_f3, "\033[13~"))
        tw_taddseq(term, "\033[13~", TW_KEY_F3);
    if ((term->key_f4 == NULL) || strcmp(term->key_f4, "\033[14~"))
        tw_taddseq(term, "\033[14~", TW_KEY_F4);
    if ((term->key_f5 == NULL) || strcmp(term->key_f5, "\033[15~"))
        tw_taddseq(term, "\033[15~", TW_KEY_F5);
    if ((term->key_f6 == NULL) || strcmp(term->key_f6, "\033[17~"))
        tw_taddseq(term, "\033[17~", TW_KEY_F6);
    if ((term->key_f7 == NULL) || strcmp(term->key_f7, "\033[18~"))
        tw_taddseq(term, "\033[18~", TW_KEY_F7);
    if ((term->key_f8 == NULL) || strcmp(term->key_f8, "\033[19~"))
        tw_taddseq(term, "\033[19~", TW_KEY_F8);
    if ((term->key_f9 == NULL) || strcmp(term->key_f9, "\033[20~"))
        tw_taddseq(term, "\033[20~", TW_KEY_F9);
    if ((term->key_f10 == NULL) || strcmp(term->key_f10, "\033[21~"))
        tw_taddseq(term, "\033[21~", TW_KEY_F10);
    if ((term->key_f11 == NULL) || strcmp(term->key_f11, "\033[23~"))
        tw_taddseq(term, "\033[23~", TW_KEY_F11);
    if ((term->key_f12 == NULL) || strcmp(term->key_f12, "\033[24~"))
        tw_taddseq(term, "\033[24~", TW_KEY_F12);
}
