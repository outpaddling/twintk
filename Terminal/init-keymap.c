#include <string.h>
#include "twintk-term.h"

/*
 * Set up key map from terminfo database.
 * Place desired function first in case of collisions between sequences
 * so that the preferred function overrides the other(s).
 * e.g. down arrow key sends same code as enter on some terminals,
 * so put return earlier in code below.
 */

void twt_init_keymap(twt_term_t * terminal)
{
    /*
     * Add Terminfo-defined keys or common defaults for things
     * like BS and DEL if not defined 
     */

    if (terminal->key_enter != NULL)
        twt_addseq(terminal, terminal->key_enter, TWT_KEY_ENTER);

    /*
     * Return and Enter keys differ on some terminals (e.g. vt220), so
     * * add \r in any case.  Also override \r as key_refresh for vtxxx
     * * below (DEC Unix bug).  Check for backspace collision first (dg200) 
     */
    if (((terminal->key_enter == NULL)
            || (strcmp(terminal->key_enter, "\r") != 0))
        && ((terminal->key_backspace != NULL)
            && (strcmp(terminal->key_backspace, "\r") != 0)))
        twt_addseq(terminal, "\r", TWT_KEY_ENTER);

    /*
     * Arrow keys - these come first so they override colliding keys 
     */
    if (terminal->key_left != NULL)
        twt_addseq(terminal, terminal->key_left, TWT_KEY_LEFT);
    if (terminal->key_right != NULL)
        twt_addseq(terminal, terminal->key_right, TWT_KEY_RIGHT);
    if (terminal->key_down != NULL)
        twt_addseq(terminal, terminal->key_down, TWT_KEY_DOWN);
    if (terminal->key_up != NULL)
        twt_addseq(terminal, terminal->key_up, TWT_KEY_UP);

    /*
     * Motion keys.  Put here before BS for dg200 HOME=\b 
     */
    if (terminal->key_home != NULL)
        twt_addseq(terminal, terminal->key_home, TWT_KEY_HOME);
    if (terminal->key_npage != NULL)
        twt_addseq(terminal, terminal->key_npage, TWT_KEY_NPAGE);
    if (terminal->key_ppage != NULL)
        twt_addseq(terminal, terminal->key_ppage, TWT_KEY_PPAGE);
    if (terminal->key_end != NULL)
        twt_addseq(terminal, terminal->key_end, TWT_KEY_END);

    /*
     * Should come after down arrow so arrows works on collision 
     */
    /*
     * e.g. tvi and adm series use \b for both backspace and down arrow 
     */
    if (terminal->key_backspace != NULL)
    {
        twt_addseq(terminal, terminal->key_backspace, TWT_KEY_BACKSPACE);
        if (*terminal->key_backspace != '\b')
            twt_addseq(terminal, "\b", TWT_KEY_BACKSPACE);
    } else
        twt_addseq(terminal, "\b", TWT_KEY_BACKSPACE);

    /*
     * Delete key 
     */
    if (terminal->key_dc != NULL)
    {
        /*
         * fprintf(stderr,"Adding %d as key_dc...\n",*terminal->key_dc); 
         */
        twt_addseq(terminal, terminal->key_dc, TWT_KEY_DC);
    }

    /*
     * Mouse 
     */
    if (terminal->key_mouse != NULL)
        twt_addseq(terminal, terminal->key_mouse, TWT_KEY_MOUSE);

    /*
     * Function keys 
     */
    if (terminal->key_f0 != NULL)
        twt_addseq(terminal, terminal->key_f0, TWT_KEY_F0);
    if (terminal->key_f1 != NULL)
        twt_addseq(terminal, terminal->key_f1, TWT_KEY_F1);
    if (terminal->key_f2 != NULL)
        twt_addseq(terminal, terminal->key_f2, TWT_KEY_F2);
    if (terminal->key_f3 != NULL)
        twt_addseq(terminal, terminal->key_f3, TWT_KEY_F3);
    if (terminal->key_f4 != NULL)
        twt_addseq(terminal, terminal->key_f4, TWT_KEY_F4);
    if (terminal->key_f5 != NULL)
        twt_addseq(terminal, terminal->key_f5, TWT_KEY_F5);
    if (terminal->key_f6 != NULL)
        twt_addseq(terminal, terminal->key_f6, TWT_KEY_F6);
    if (terminal->key_f7 != NULL)
        twt_addseq(terminal, terminal->key_f7, TWT_KEY_F7);
    if (terminal->key_f8 != NULL)
        twt_addseq(terminal, terminal->key_f8, TWT_KEY_F8);
    if (terminal->key_f9 != NULL)
        twt_addseq(terminal, terminal->key_f9, TWT_KEY_F9);
    if (terminal->key_f10 != NULL)
        twt_addseq(terminal, terminal->key_f10, TWT_KEY_F10);
    if (terminal->key_f11 != NULL)
        twt_addseq(terminal, terminal->key_f11, TWT_KEY_F11);
    if (terminal->key_f12 != NULL)
        twt_addseq(terminal, terminal->key_f12, TWT_KEY_F12);

    /*
     * Insert character/insert mode 
     */
    if (terminal->key_ic != NULL)
        twt_addseq(terminal, terminal->key_ic, TWT_KEY_IC);

    /*
     * Delete line 
     */
    if (terminal->key_dl != NULL)
        twt_addseq(terminal, terminal->key_dl, TWT_KEY_DL);

    /*
     * Clear to end of line 
     */
    if (terminal->key_eol != NULL)
        twt_addseq(terminal, terminal->key_eol, TWT_KEY_EOL);

    /*
     * Insert line 
     */
    if (terminal->key_il != NULL)
        twt_addseq(terminal, terminal->key_il, TWT_KEY_IL);

    if (terminal->key_help != NULL)
        twt_addseq(terminal, terminal->key_help, TWT_KEY_HELP);
    if (terminal->key_undo != NULL)
        twt_addseq(terminal, terminal->key_undo, TWT_KEY_UNDO);
    if (terminal->key_btab != NULL)
        twt_addseq(terminal, terminal->key_btab, TWT_KEY_BTAB);
    if (terminal->key_find != NULL)
        twt_addseq(terminal, terminal->key_find, TWT_KEY_FIND);
    if (terminal->key_mark != NULL)
        twt_addseq(terminal, terminal->key_mark, TWT_KEY_MARK);
    if (terminal->key_copy != NULL)
        twt_addseq(terminal, terminal->key_copy, TWT_KEY_COPY);

    /*
     * Workaround DEC Unix bug with \r for refresh key 
     */
    if (terminal->key_refresh != NULL)
        twt_addseq(terminal, terminal->key_refresh, TWT_KEY_REFRESH);

    if (terminal->key_replace != NULL)
        twt_addseq(terminal, terminal->key_replace, TWT_KEY_REPLACE);
    if (terminal->key_save != NULL)
        twt_addseq(terminal, terminal->key_save, TWT_KEY_SAVE);

#if 0
    /*
     * Stuff that doesn't appear to be useful at the moment 
     */
    /*
     * Includes key_f13 and beyond 
     */
    if (terminal->key_catab != NULL)
        twt_addseq(terminal, terminal->key_catab, TWT_KEY_CATAB);
    if (terminal->key_clear != NULL)
        twt_addseq(terminal, terminal->key_clear, TWT_KEY_CLEAR);
    if (terminal->key_ctab != NULL)
        twt_addseq(terminal, terminal->key_ctab, TWT_KEY_CTAB);
    if (terminal->key_eic != NULL)
        twt_addseq(terminal, terminal->key_eic, TWT_KEY_EIC);
    if (terminal->key_eos != NULL)
        twt_addseq(terminal, terminal->key_eos, TWT_KEY_EOS);
    if (terminal->key_ll != NULL)
        twt_addseq(terminal, terminal->key_ll, TWT_KEY_LL);
    if (terminal->key_sf != NULL)
        twt_addseq(terminal, terminal->key_sf, TWT_KEY_SF);
    if (terminal->key_sr != NULL)
        twt_addseq(terminal, terminal->key_sr, TWT_KEY_SR);
    if (terminal->key_stab != NULL)
        twt_addseq(terminal, terminal->key_stab, TWT_KEY_STAB);
    if (terminal->pkey_key != NULL)
        twt_addseq(terminal, terminal->pkey_key, TWT_PKEY_KEY);
    if (terminal->pkey_local != NULL)
        twt_addseq(terminal, terminal->pkey_local, TWT_PKEY_LOCAL);
    if (terminal->pkey_xmit != NULL)
        twt_addseq(terminal, terminal->pkey_xmit, TWT_PKEY_XMIT);
    if (terminal->key_a1 != NULL)
        twt_addseq(terminal, terminal->key_a1, TWT_KEY_A1);
    if (terminal->key_a3 != NULL)
        twt_addseq(terminal, terminal->key_a3, TWT_KEY_A3);
    if (terminal->key_b2 != NULL)
        twt_addseq(terminal, terminal->key_b2, TWT_KEY_B2);
    if (terminal->key_c1 != NULL)
        twt_addseq(terminal, terminal->key_c1, TWT_KEY_C1);
    if (terminal->key_c3 != NULL)
        twt_addseq(terminal, terminal->key_c3, TWT_KEY_C3);
    if (terminal->key_beg != NULL)
        twt_addseq(terminal, terminal->key_beg, TWT_KEY_BEG);
    if (terminal->key_cancel != NULL)
        twt_addseq(terminal, terminal->key_cancel, TWT_KEY_CANCEL);
    if (terminal->key_close != NULL)
        twt_addseq(terminal, terminal->key_close, TWT_KEY_CLOSE);
    if (terminal->key_command != NULL)
        twt_addseq(terminal, terminal->key_command, TWT_KEY_COMMAND);
    if (terminal->key_create != NULL)
        twt_addseq(terminal, terminal->key_create, TWT_KEY_CREATE);
    if (terminal->key_exit != NULL)
        twt_addseq(terminal, terminal->key_exit, TWT_KEY_EXIT);
    if (terminal->key_message != NULL)
        twt_addseq(terminal, terminal->key_message, TWT_KEY_MESSAGE);
    if (terminal->key_move != NULL)
        twt_addseq(terminal, terminal->key_move, TWT_KEY_MOVE);
    if (terminal->key_next != NULL)
        twt_addseq(terminal, terminal->key_next, TWT_KEY_NEXT);
    if (terminal->key_open != NULL)
        twt_addseq(terminal, terminal->key_open, TWT_KEY_OPEN);
    if (terminal->key_options != NULL)
        twt_addseq(terminal, terminal->key_options, TWT_KEY_OPTIONS);
    if (terminal->key_previous != NULL)
        twt_addseq(terminal, terminal->key_previous, TWT_KEY_PREVIOUS);
    if (terminal->key_print != NULL)
        twt_addseq(terminal, terminal->key_print, TWT_KEY_PRINT);
    if (terminal->key_redo != NULL)
        twt_addseq(terminal, terminal->key_redo, TWT_KEY_REDO);
    if (terminal->key_reference != NULL)
        twt_addseq(terminal, terminal->key_reference, TWT_KEY_REFERENCE);
    if (terminal->key_restart != NULL)
        twt_addseq(terminal, terminal->key_restart, TWT_KEY_RESTART);
    if (terminal->key_resume != NULL)
        twt_addseq(terminal, terminal->key_resume, TWT_KEY_RESUME);
    if (terminal->key_suspend != NULL)
        twt_addseq(terminal, terminal->key_suspend, TWT_KEY_SUSPEND);
    if (terminal->key_sbeg != NULL)
        twt_addseq(terminal, terminal->key_sbeg, TWT_KEY_SBEG);
    if (terminal->key_scancel != NULL)
        twt_addseq(terminal, terminal->key_scancel, TWT_KEY_SCANCEL);
    if (terminal->key_scommand != NULL)
        twt_addseq(terminal, terminal->key_scommand, TWT_KEY_SCOMMAND);
    if (terminal->key_scopy != NULL)
        twt_addseq(terminal, terminal->key_scopy, TWT_KEY_SCOPY);
    if (terminal->key_screate != NULL)
        twt_addseq(terminal, terminal->key_screate, TWT_KEY_SCREATE);
    if (terminal->key_sdc != NULL)
        twt_addseq(terminal, terminal->key_sdc, TWT_KEY_SDC);
    if (terminal->key_sdl != NULL)
        twt_addseq(terminal, terminal->key_sdl, TWT_KEY_SDL);
    if (terminal->key_select != NULL)
        twt_addseq(terminal, terminal->key_select, TWT_KEY_SELECT);
    if (terminal->key_send != NULL)
        twt_addseq(terminal, terminal->key_send, TWT_KEY_SEND);
    if (terminal->key_seol != NULL)
        twt_addseq(terminal, terminal->key_seol, TWT_KEY_SEOL);
    if (terminal->key_sexit != NULL)
        twt_addseq(terminal, terminal->key_sexit, TWT_KEY_SEXIT);
    if (terminal->key_sfind != NULL)
        twt_addseq(terminal, terminal->key_sfind, TWT_KEY_SFIND);
    if (terminal->key_shelp != NULL)
        twt_addseq(terminal, terminal->key_shelp, TWT_KEY_SHELP);
    if (terminal->key_shome != NULL)
        twt_addseq(terminal, terminal->key_shome, TWT_KEY_SHOME);
    if (terminal->key_sic != NULL)
        twt_addseq(terminal, terminal->key_sic, TWT_KEY_SIC);
    if (terminal->key_sleft != NULL)
        twt_addseq(terminal, terminal->key_sleft, TWT_KEY_SLEFT);
    if (terminal->key_smessage != NULL)
        twt_addseq(terminal, terminal->key_smessage, TWT_KEY_SMESSAGE);
    if (terminal->key_smove != NULL)
        twt_addseq(terminal, terminal->key_smove, TWT_KEY_SMOVE);
    if (terminal->key_snext != NULL)
        twt_addseq(terminal, terminal->key_snext, TWT_KEY_SNEXT);
    if (terminal->key_soptions != NULL)
        twt_addseq(terminal, terminal->key_soptions, TWT_KEY_SOPTIONS);
    if (terminal->key_sprevious != NULL)
        twt_addseq(terminal, terminal->key_sprevious, TWT_KEY_SPREVIOUS);
    if (terminal->key_sprint != NULL)
        twt_addseq(terminal, terminal->key_sprint, TWT_KEY_SPRINT);
    if (terminal->key_sredo != NULL)
        twt_addseq(terminal, terminal->key_sredo, TWT_KEY_SREDO);
    if (terminal->key_sreplace != NULL)
        twt_addseq(terminal, terminal->key_sreplace, TWT_KEY_SREPLACE);
    if (terminal->key_sright != NULL)
        twt_addseq(terminal, terminal->key_sright, TWT_KEY_SRIGHT);
    if (terminal->key_srsume != NULL)
        twt_addseq(terminal, terminal->key_srsume, TWT_KEY_SRSUME);
    if (terminal->key_ssave != NULL)
        twt_addseq(terminal, terminal->key_ssave, TWT_KEY_SSAVE);
    if (terminal->key_ssuspend != NULL)
        twt_addseq(terminal, terminal->key_ssuspend, TWT_KEY_SSUSPEND);
    if (terminal->key_sundo != NULL)
        twt_addseq(terminal, terminal->key_sundo, TWT_KEY_SUNDO);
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
        twt_vtxxx_keys(terminal);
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
 *  twintk application will work since both are mapped to TWT_KEY_F1
 *  after running twt_vtxxx_keys().
 ***************************************************************************/

void twt_vtxxx_keys(twt_term_t * term)
{
    /*
     * If DEL is not defined as the delete char, use it for backspace.
     * (vtXXX standard) 
     */
    /*
     * The DEL key should be defined as an escape sequence. 
     */
    if ((term->key_dc == NULL) || (strcmp(term->key_dc, "\177") != 0))
        twt_addseq(term, "\177", TWT_KEY_BACKSPACE);

    /*
     * Alternative arrow key sequences 
     */
    if ((term->key_up == NULL) || strcmp(term->key_up, "\033[A"))
        twt_addseq(term, "\033[A", TWT_KEY_UP);
    if ((term->key_down == NULL) || strcmp(term->key_down, "\033[B"))
        twt_addseq(term, "\033[B", TWT_KEY_DOWN);
    if ((term->key_right == NULL) || strcmp(term->key_right, "\033[C"))
        twt_addseq(term, "\033[C", TWT_KEY_RIGHT);
    if ((term->key_left == NULL) || strcmp(term->key_left, "\033[D"))
        twt_addseq(term, "\033[D", TWT_KEY_LEFT);

    if ((term->key_up == NULL) || strcmp(term->key_up, "\033OA"))
        twt_addseq(term, "\033OA", TWT_KEY_UP);
    if ((term->key_down == NULL) || strcmp(term->key_down, "\033OB"))
        twt_addseq(term, "\033OB", TWT_KEY_DOWN);
    if ((term->key_right == NULL) || strcmp(term->key_right, "\033OC"))
        twt_addseq(term, "\033OC", TWT_KEY_RIGHT);
    if ((term->key_left == NULL) || strcmp(term->key_left, "\033OD"))
        twt_addseq(term, "\033OD", TWT_KEY_LEFT);

    if ((term->key_ppage == NULL) || strcmp(term->key_ppage, "\033[I"))
        twt_addseq(term, "\033[I", TWT_KEY_PPAGE);
    if ((term->key_npage == NULL) || strcmp(term->key_npage, "\033[G"))
        twt_addseq(term, "\033[G", TWT_KEY_NPAGE);
    if ((term->key_ppage == NULL) || strcmp(term->key_ppage, "\033[5~"))
        twt_addseq(term, "\033[5~", TWT_KEY_PPAGE);
    if ((term->key_npage == NULL) || strcmp(term->key_npage, "\033[6~"))
        twt_addseq(term, "\033[6~", TWT_KEY_NPAGE);

    if ((term->key_end == NULL) || strcmp(term->key_end, "\033[F"))
        twt_addseq(term, "\033[F", TWT_KEY_END);
    if ((term->key_home == NULL) || strcmp(term->key_home, "\033[H"))
        twt_addseq(term, "\033[H", TWT_KEY_HOME);
    if ((term->key_end == NULL) || strcmp(term->key_end, "\033[K"))
        twt_addseq(term, "\033[K", TWT_KEY_END);
    if ((term->key_home == NULL) || strcmp(term->key_home, "\033[1~"))
        twt_addseq(term, "\033[1~", TWT_KEY_HOME);
    if ((term->key_end == NULL) || strcmp(term->key_end, "\033[4~"))
        twt_addseq(term, "\033[4~", TWT_KEY_END);
    if ((term->key_dc == NULL) || strcmp(term->key_dc, "\033[3~"))
        twt_addseq(term, "\033[3~", TWT_KEY_DC);

    if ((term->key_f1 == NULL) || strcmp(term->key_f1, "\033OP"))
        twt_addseq(term, "\033OP", TWT_KEY_F1);
    if ((term->key_f2 == NULL) || strcmp(term->key_f2, "\033OQ"))
        twt_addseq(term, "\033OQ", TWT_KEY_F2);
    if ((term->key_f3 == NULL) || strcmp(term->key_f3, "\033OR"))
        twt_addseq(term, "\033OR", TWT_KEY_F3);
    if ((term->key_f4 == NULL) || strcmp(term->key_f4, "\033OS"))
        twt_addseq(term, "\033OS", TWT_KEY_F4);
    if ((term->key_f5 == NULL) || strcmp(term->key_f4, "\033OS"))
        twt_addseq(term, "\033OT", TWT_KEY_F5);
    if ((term->key_f6 == NULL) || strcmp(term->key_f4, "\033OS"))
        twt_addseq(term, "\033OU", TWT_KEY_F6);
    if ((term->key_f7 == NULL) || strcmp(term->key_f4, "\033OS"))
        twt_addseq(term, "\033OV", TWT_KEY_F7);
    if ((term->key_f8 == NULL) || strcmp(term->key_f4, "\033OS"))
        twt_addseq(term, "\033OW", TWT_KEY_F8);
    if ((term->key_f9 == NULL) || strcmp(term->key_f4, "\033OS"))
        twt_addseq(term, "\033OX", TWT_KEY_F9);

    /*
     * FreeBSD xterm fix 
     */
    if ((term->key_home == NULL) || strcmp(term->key_home, "\033OH"))
        twt_addseq(term, "\033OH", TWT_KEY_HOME);
    if ((term->key_end == NULL) || strcmp(term->key_end, "\033OF"))
        twt_addseq(term, "\033OF", TWT_KEY_END);       /* ctwm */

    /*
     * Coherent and MIPS xterm 
     */
    if ((term->key_end == NULL) || strcmp(term->key_end, "\033[\310"))
        twt_addseq(term, "\033[\310", TWT_KEY_END);
    if ((term->key_ic == NULL) || strcmp(term->key_ic, "\033[2~"))
        twt_addseq(term, "\033[2~", TWT_KEY_IC);
    if ((term->key_f1 == NULL) || strcmp(term->key_f1, "\033[11~"))
        twt_addseq(term, "\033[11~", TWT_KEY_F1);
    if ((term->key_f2 == NULL) || strcmp(term->key_f2, "\033[12~"))
        twt_addseq(term, "\033[12~", TWT_KEY_F2);
    if ((term->key_f3 == NULL) || strcmp(term->key_f3, "\033[13~"))
        twt_addseq(term, "\033[13~", TWT_KEY_F3);
    if ((term->key_f4 == NULL) || strcmp(term->key_f4, "\033[14~"))
        twt_addseq(term, "\033[14~", TWT_KEY_F4);
    if ((term->key_f5 == NULL) || strcmp(term->key_f5, "\033[15~"))
        twt_addseq(term, "\033[15~", TWT_KEY_F5);
    if ((term->key_f6 == NULL) || strcmp(term->key_f6, "\033[17~"))
        twt_addseq(term, "\033[17~", TWT_KEY_F6);
    if ((term->key_f7 == NULL) || strcmp(term->key_f7, "\033[18~"))
        twt_addseq(term, "\033[18~", TWT_KEY_F7);
    if ((term->key_f8 == NULL) || strcmp(term->key_f8, "\033[19~"))
        twt_addseq(term, "\033[19~", TWT_KEY_F8);
    if ((term->key_f9 == NULL) || strcmp(term->key_f9, "\033[20~"))
        twt_addseq(term, "\033[20~", TWT_KEY_F9);
    if ((term->key_f10 == NULL) || strcmp(term->key_f10, "\033[21~"))
        twt_addseq(term, "\033[21~", TWT_KEY_F10);
    if ((term->key_f11 == NULL) || strcmp(term->key_f11, "\033[23~"))
        twt_addseq(term, "\033[23~", TWT_KEY_F11);
    if ((term->key_f12 == NULL) || strcmp(term->key_f12, "\033[24~"))
        twt_addseq(term, "\033[24~", TWT_KEY_F12);
}
