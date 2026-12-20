/* Terminal/addseq.c */
int tw_st_add_seq(tw_sequ_t seq_table[], char new_str[], int value, int max_seq);
/* Terminal/del-term.c */
void tw_del_term(tw_term_t **term);
/* Terminal/getseq.c */
int tw_st_get_seq(tw_sequ_t table[], int first, FILE *stream, char key_seq[], size_t max_len);
/* Terminal/init-keymap.c */
void tw_tinit_keymap(tw_term_t *terminal);
void vtxxx_keys(tw_term_t *term);
/* Terminal/init-names.c */
void tw_tinit_names(tw_term_t *terminal, char booleans[], short numbers[], char *strings[]);
/* Terminal/init-term.c */
tw_term_t *tw_init_term(FILE *fpin, FILE *fpout, FILE *fperr, char *termtype, unsigned flags);
void tw_tinit_acsmap(tw_term_t *terminal);
void resize_terminal(tw_term_t *terminal);
/* Terminal/load-tinfo.c */
int tw_tload_terminfo(char *term_name, tw_term_t *terminal);
/* Terminal/raw-print.c */
void tw_traw_print(tw_term_t *terminal, char *str);
/* Terminal/tadd-kmous.c */
void tw_tadd_key_mouse(tw_term_t *terminal);
/* Terminal/taddc.c */
void tw_taddc(tw_term_t *terminal, int ch);
/* Terminal/taddseq.c */
int tw_taddseq(tw_term_t *term, char *new_str, int value);
/* Terminal/tcbreak-mode.c */
void tw_tcbreak_mode(tw_term_t *terminal);
/* Terminal/tchange-sreg.c */
int tw_tchange_scroll_region(tw_term_t *terminal, int top, int bottom);
/* Terminal/tclear-eol.c */
void tw_tclear_eol(tw_term_t *terminal);
/* Terminal/tclear-eos.c */
void tw_tclear_eos(tw_term_t *terminal);
/* Terminal/tclr-screen.c */
void tw_tclear_screen(tw_term_t *terminal);
/* Terminal/tdelete-ch.c */
void tw_tdelete_ch(tw_term_t *terminal);
/* Terminal/tdelete-line.c */
void tw_tdelete_line(tw_term_t *terminal);
/* Terminal/tdump.c */
int tw_tdump(tw_term_t *term, char *filename);
/* Terminal/tget-resp.c */
int tw_tget_resp(tw_term_t *term, char *valid);
/* Terminal/tgetc.c */
int tw_tgetc(tw_term_t *terminal);
/* Terminal/tgetevent.c */
int tw_tgetevent(tw_term_t *terminal, tw_event_t *event);
int tw_tget_key_event(tw_term_t *terminal, tw_event_t *event);
int tw_tget_mouse_event(tw_term_t *terminal, tw_event_t *event);
void tw_tdisplay_mouse_pointer(tw_term_t *terminal);
void tw_terase_mouse_pointer(tw_term_t *terminal, int mouse_line, int mouse_col);
void tw_update_pos(int d, int *pos, int max);
/* Terminal/tgetmouse.c */
int tw_tget_mouse_packet(tw_term_t *terminal, packet_t *packet);
/* Terminal/tgets.c */
char *tw_tgets(tw_term_t *terminal, char string[], int maxlen);
/* Terminal/tgetseq.c */
int tw_tgetseq(tw_term_t *terminal, char seq[], size_t max_len);
/* Terminal/thome.c */
void tw_thome(tw_term_t *terminal);
/* Terminal/tinsert-ch.c */
void tw_tinsert_ch(tw_term_t *terminal, int ch);
/* Terminal/tinsert-line.c */
void tw_tinsert_line(tw_term_t *terminal);
/* Terminal/tinsert-mode.c */
int tw_tinsert_mode(tw_term_t *term);
/* Terminal/tmousesrvr.c */
/* Terminal/tmove-down.c */
int tw_tmove_down(tw_term_t *terminal);
/* Terminal/tmove-left.c */
int tw_tmove_left(tw_term_t *terminal);
/* Terminal/tmove-right.c */
int tw_tmove_right(tw_term_t *terminal);
/* Terminal/tmove-to.c */
int tw_tmove_to(tw_term_t *terminal, int line, int col);
/* Terminal/tmove-up.c */
int tw_tmove_up(tw_term_t *terminal);
/* Terminal/tparm.c */
char *tw_tparm(char *string, ...);
/* Terminal/tpop-tty.c */
int tw_tpop_tty(tw_term_t *terminal);
/* Terminal/tprintf.c */
int tw_tprintf(tw_term_t *terminal, char *format, ...);
/* Terminal/tpush-event.c */
int tw_tpush_event_mask(tw_term_t *terminal);
int tw_tpop_event_mask(tw_term_t *terminal);
/* Terminal/tpush-tty.c */
int tw_tpush_tty(tw_term_t *terminal);
/* Terminal/tputc.c */
void tw_tputc(tw_term_t *terminal, int ch);
/* Terminal/tputs.c */
void tw_tputs(tw_term_t *terminal, char *str);
/* Terminal/traw-mode.c */
void tw_traw_mode(tw_term_t *terminal);
/* Terminal/tredraw.c */
void tw_tredraw_region(tw_term_t *terminal, int topline, int leftcol, int bottomline, int rightcol);
/* Terminal/tredraw-line.c */
void tw_tredraw_line(tw_term_t *terminal, int line, int leftcol, int rightcol);
void tw_tredraw_line_leave_cursor(tw_term_t *terminal, int line, int leftcol, int rightcol);
/* Terminal/tscroll-for.c */
void tw_tscroll_forward(tw_term_t *terminal);
/* Terminal/tscroll-rev.c */
void tw_tscroll_reverse(tw_term_t *terminal);
/* Terminal/tset-bg.c */
int tw_tset_background(tw_term_t *terminal, int color);
/* Terminal/tset-dim.c */
void tw_tset_dimensions(tw_term_t *terminal, int lines, int cols);
/* Terminal/tset-fg.c */
int tw_tset_foreground(tw_term_t *terminal, int color);
/* Terminal/tset-modes.c */
int tw_tset_modes(tw_term_t *terminal, int mode);
/* Terminal/tset-start.c */
int tw_tset_startup_tty(tw_term_t *terminal);
/* Terminal/tset-tty.c */
int tw_tset_tty(tw_term_t *terminal, int flag, int mode);
/* Terminal/tunset-tty.c */
int tw_tunset_tty(tw_term_t *terminal, int flag, int mode);
