/* Terminal/addseq.c */
int tw_st_add_seq(twt_sequ_t seq_table[], char new_str[], int value, int max_seq);
/* Terminal/del-term.c */
void tw_del_term(tw_term_t **term);
/* Terminal/getseq.c */
int tw_st_get_seq(twt_sequ_t table[], int first, FILE *stream, char key_seq[], size_t max_len);
/* Terminal/init-keymap.c */
void twt_init_keymap(tw_term_t *terminal);
void vtxxx_keys(tw_term_t *term);
/* Terminal/init-names.c */
void twt_init_names(tw_term_t *terminal, char booleans[], short numbers[], char *strings[]);
/* Terminal/init-term.c */
tw_term_t *twt_init_term(FILE *fpin, FILE *fpout, FILE *fperr, char *termtype, unsigned flags);
void twt_init_acsmap(tw_term_t *terminal);
void resize_terminal(tw_term_t *terminal);
/* Terminal/load-tinfo.c */
int twt_load_terminfo(char *term_name, tw_term_t *terminal);
/* Terminal/raw-print.c */
void twt_raw_print(tw_term_t *terminal, char *str);
/* Terminal/redraw-all.c */
void twt_redraw_all_wins(tw_term_t *terminal);
/* Terminal/response-win.c */
int twt_response_win(tw_term_t *term, int line, int col, char *message[], char *buttons[], int extra_flags, twc_border_t *border);
/* Terminal/tadd-kmous.c */
void twt_add_key_mouse(tw_term_t *terminal);
/* Terminal/taddc.c */
void twt_addc(tw_term_t *terminal, int ch);
/* Terminal/taddseq.c */
int twt_addseq(tw_term_t *term, char *new_str, int value);
/* Terminal/tcbreak-mode.c */
void twt_cbreak_mode(tw_term_t *terminal);
/* Terminal/tchange-sreg.c */
int twt_change_scroll_region(tw_term_t *terminal, int top, int bottom);
/* Terminal/tclear-eol.c */
void twt_clear_eol(tw_term_t *terminal);
/* Terminal/tclear-eos.c */
void twt_clear_eos(tw_term_t *terminal);
/* Terminal/tclr-screen.c */
void twt_clear_screen(tw_term_t *terminal);
/* Terminal/tdelete-ch.c */
void twt_delete_ch(tw_term_t *terminal);
/* Terminal/tdelete-line.c */
void twt_delete_line(tw_term_t *terminal);
/* Terminal/tdump.c */
int twt_dump(tw_term_t *term, char *filename);
/* Terminal/tget-resp.c */
int twt_get_resp(tw_term_t *term, char *valid);
/* Terminal/tgetc.c */
int twt_getc(tw_term_t *terminal);
/* Terminal/tgetevent.c */
int twt_getevent(tw_term_t *terminal, twt_event_t *event);
int twt_get_key_event(tw_term_t *terminal, twt_event_t *event);
int twt_get_mouse_event(tw_term_t *terminal, twt_event_t *event);
void twt_display_mouse_pointer(tw_term_t *terminal);
void twt_erase_mouse_pointer(tw_term_t *terminal, int mouse_line, int mouse_col);
void tw_update_pos(int d, int *pos, int max);
/* Terminal/tgetmouse.c */
int twt_get_mouse_packet(tw_term_t *terminal, packet_t *packet);
/* Terminal/tgets.c */
char *twt_gets(tw_term_t *terminal, char string[], int maxlen);
/* Terminal/tgetseq.c */
int twt_getseq(tw_term_t *terminal, char seq[], size_t max_len);
/* Terminal/thome.c */
void twt_home(tw_term_t *terminal);
/* Terminal/tinsert-ch.c */
void twt_insert_ch(tw_term_t *terminal, int ch);
/* Terminal/tinsert-line.c */
void twt_insert_line(tw_term_t *terminal);
/* Terminal/tinsert-mode.c */
int twt_insert_mode(tw_term_t *term);
/* Terminal/tmousesrvr.c */
/* Terminal/tmove-down.c */
int twt_move_down(tw_term_t *terminal);
/* Terminal/tmove-left.c */
int twt_move_left(tw_term_t *terminal);
/* Terminal/tmove-right.c */
int twt_move_right(tw_term_t *terminal);
/* Terminal/tmove-to.c */
int twt_move_to(tw_term_t *terminal, int line, int col);
/* Terminal/tmove-up.c */
int twt_move_up(tw_term_t *terminal);
/* Terminal/tparm.c */
char *twt_parm(char *string, ...);
/* Terminal/tpop-tty.c */
int twt_pop_tty(tw_term_t *terminal);
/* Terminal/tprintf.c */
int twt_printf(tw_term_t *terminal, char *format, ...);
/* Terminal/tpush-event.c */
int twt_push_event_mask(tw_term_t *terminal);
int twt_pop_event_mask(tw_term_t *terminal);
/* Terminal/tpush-tty.c */
int twt_push_tty(tw_term_t *terminal);
/* Terminal/tputc.c */
void twt_putc(tw_term_t *terminal, int ch);
/* Terminal/tputs.c */
void twt_puts(tw_term_t *terminal, char *str);
/* Terminal/traw-mode.c */
void twt_raw_mode(tw_term_t *terminal);
/* Terminal/tredraw-line.c */
void twt_redraw_line(tw_term_t *terminal, int line, int leftcol, int rightcol);
void twt_redraw_line_leave_cursor(tw_term_t *terminal, int line, int leftcol, int rightcol);
/* Terminal/tredraw.c */
void twt_redraw_region(tw_term_t *terminal, int topline, int leftcol, int bottomline, int rightcol);
/* Terminal/tscroll-for.c */
void twt_scroll_forward(tw_term_t *terminal);
/* Terminal/tscroll-rev.c */
void twt_scroll_reverse(tw_term_t *terminal);
/* Terminal/tset-bg.c */
int twt_set_background(tw_term_t *terminal, int color);
/* Terminal/tset-dim.c */
void twt_set_dimensions(tw_term_t *terminal, int lines, int cols);
/* Terminal/tset-fg.c */
int twt_set_foreground(tw_term_t *terminal, int color);
/* Terminal/tset-modes.c */
int twt_set_modes(tw_term_t *terminal, int mode);
/* Terminal/tset-start.c */
int twt_set_startup_tty(tw_term_t *terminal);
/* Terminal/tset-tty.c */
int twt_set_tty(tw_term_t *terminal, int flag, int mode);
/* Terminal/tunset-tty.c */
int twt_unset_tty(tw_term_t *terminal, int flag, int mode);
