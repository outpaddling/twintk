/* Terminal/addseq.c */
int tw_st_add_seq(tw_sequ_t seq_table[], char new_str[], int value, int max_seq);
/* Terminal/del_term.c */
void tw_del_term(tw_term_t **term);
/* Terminal/getseq.c */
int tw_st_get_seq(tw_sequ_t table[], int first, FILE *stream, char key_seq[], size_t max_len);
/* Terminal/init_keymap.c */
void tw_tinit_keymap(tw_term_t *terminal);
void vtxxx_keys(tw_term_t *term);
/* Terminal/init_names.c */
void tw_tinit_names(tw_term_t *terminal, char booleans[], short numbers[], char *strings[]);
/* Terminal/init_term.c */
tw_term_t *tw_init_term(FILE *fpin, FILE *fpout, FILE *fperr, char *termtype, unsigned flags);
void tw_tinit_acsmap(tw_term_t *terminal);
void resize_terminal(tw_term_t *terminal);
/* Terminal/load_tinfo.c */
int tw_tload_terminfo(char *term_name, tw_term_t *terminal);
/* Terminal/raw_print.c */
void tw_traw_print(tw_term_t *terminal, char *str);
/* Terminal/tadd_kmous.c */
void tw_tadd_key_mouse(tw_term_t *terminal);
/* Terminal/taddc.c */
void tw_taddc(tw_term_t *terminal, int ch);
/* Terminal/taddseq.c */
int tw_taddseq(tw_term_t *term, char *new_str, int value);
/* Terminal/tcbreak_mode.c */
void tw_tcbreak_mode(tw_term_t *terminal);
/* Terminal/tchange_sreg.c */
int tw_tchange_scroll_region(tw_term_t *terminal, int top, int bottom);
/* Terminal/tclear_eol.c */
void tw_tclear_eol(tw_term_t *terminal);
/* Terminal/tclear_eos.c */
void tw_tclear_eos(tw_term_t *terminal);
/* Terminal/tclr_screen.c */
void tw_tclear_screen(tw_term_t *terminal);
/* Terminal/tdelete_ch.c */
void tw_tdelete_ch(tw_term_t *terminal);
/* Terminal/tdelete_line.c */
void tw_tdelete_line(tw_term_t *terminal);
/* Terminal/tdump.c */
int tw_tdump(tw_term_t *term, char *filename);
/* Terminal/tget_resp.c */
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
/* Terminal/tinsert_ch.c */
void tw_tinsert_ch(tw_term_t *terminal, int ch);
/* Terminal/tinsert_line.c */
void tw_tinsert_line(tw_term_t *terminal);
/* Terminal/tinsert_mode.c */
int tw_tinsert_mode(tw_term_t *term);
/* Terminal/tmousesrvr.c */
/* Terminal/tmove_down.c */
int tw_tmove_down(tw_term_t *terminal);
/* Terminal/tmove_left.c */
int tw_tmove_left(tw_term_t *terminal);
/* Terminal/tmove_right.c */
int tw_tmove_right(tw_term_t *terminal);
/* Terminal/tmove_to.c */
int tw_tmove_to(tw_term_t *terminal, int line, int col);
/* Terminal/tmove_up.c */
int tw_tmove_up(tw_term_t *terminal);
/* Terminal/tparm.c */
char *tw_tparm(char *string, ...);
/* Terminal/tpop_tty.c */
int tw_tpop_tty(tw_term_t *terminal);
/* Terminal/tprintf.c */
int tw_tprintf(tw_term_t *terminal, char *format, ...);
/* Terminal/tpush_event.c */
int tw_tpush_event_mask(tw_term_t *terminal);
int tw_tpop_event_mask(tw_term_t *terminal);
/* Terminal/tpush_tty.c */
int tw_tpush_tty(tw_term_t *terminal);
/* Terminal/tputc.c */
void tw_tputc(tw_term_t *terminal, int ch);
/* Terminal/tputs.c */
void tw_tputs(tw_term_t *terminal, char *str);
/* Terminal/traw_mode.c */
void tw_traw_mode(tw_term_t *terminal);
/* Terminal/tredraw.c */
void tw_tredraw_region(tw_term_t *terminal, int topline, int leftcol, int bottomline, int rightcol);
/* Terminal/tredraw_line.c */
void tw_tredraw_line(tw_term_t *terminal, int line, int leftcol, int rightcol);
void tw_tredraw_line_leave_cursor(tw_term_t *terminal, int line, int leftcol, int rightcol);
/* Terminal/tscroll_for.c */
void tw_tscroll_forward(tw_term_t *terminal);
/* Terminal/tscroll_rev.c */
void tw_tscroll_reverse(tw_term_t *terminal);
/* Terminal/tset_bg.c */
int tw_tset_background(tw_term_t *terminal, int color);
/* Terminal/tset_dim.c */
void tw_tset_dimensions(tw_term_t *terminal, int lines, int cols);
/* Terminal/tset_fg.c */
int tw_tset_foreground(tw_term_t *terminal, int color);
/* Terminal/tset_modes.c */
int tw_tset_modes(tw_term_t *terminal, int mode);
/* Terminal/tset_start.c */
int tw_tset_startup_tty(tw_term_t *terminal);
/* Terminal/tset_tty.c */
int tw_tset_tty(tw_term_t *terminal, int flag, int mode);
/* Terminal/tunset_tty.c */
int tw_tunset_tty(tw_term_t *terminal, int flag, int mode);
