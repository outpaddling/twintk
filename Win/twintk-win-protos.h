/* Win/del_win.c */
void tw_del_win(tw_win_t **win);
/* Win/new_win.c */
tw_win_t *tw_new_win(tw_term_t *terminal, int lines, int cols, int screen_line, int screen_col, int traits);
tw_win_t *simple_win(tw_term_t *terminal, int lines, int cols, int screen_line, int screen_col, int traits);
void check_position(int *line_ptr, int *col_ptr, int lines, int cols, int parent_lines, int parent_cols);
void default_win_attr(tw_win_t *win);
void init_win(tw_win_t *win, int lines, int cols);
/* Win/sub_win.c */
tw_win_t *tw_sub_win(tw_win_t *parent_win, int wlines, int wcols, int parent_line, int parent_col, int traits);
/* Win/waddstr.c */
void tw_add_string(tw_win_t *win, char *string, int maxlen);
/* Win/wblank.c */
void tw_blank_field(tw_win_t *win, int len);
/* Win/wbut_resp.c */
void tw_draw_button(tw_win_t *win, int line, int col, char *button);
int tw_button_response(tw_win_t *win, int button_line, char *buttons[]);
int tw_button_action_key(char *str);
/* Win/wclear.c */
void tw_clear_win(tw_win_t *win);
/* Win/wclear_eol.c */
void tw_clear_to_eol(tw_win_t *win);
/* Win/wclear_eow.c */
void tw_clear_to_eow(tw_win_t *win);
/* Win/wdelete_ch.c */
void tw_del_ch(tw_win_t *win);
/* Win/wdelete_line.c */
void tw_del_line(tw_win_t *win);
/* Win/wdump.c */
int tw_dump_win(tw_win_t *win, char *filename);
/* Win/wget_item.c */
int tw_get_item(tw_win_t *win, char *menu_text[], tw_event_t *event, int *start_line, int reverse_menu, char selected_text[]);
int mouse_action(tw_win_t *win, char *menu_text[], tw_event_t *event);
/* Win/wget_resp.c */
int tw_get_response(tw_win_t *win, char valid[]);
/* Win/wgetc.c */
int tw_getc(tw_win_t *win);
/* Win/wgetenum.c */
int tw_get_enum(tw_win_t *win, char *string, char *list[], int str_max, tw_event_t *event);
/* Win/wgetevent.c */
int tw_get_event(tw_win_t *win, tw_event_t *event);
/* Win/wgetfloat.c */
float tw_get_float(tw_win_t *win, double incoming, double min, double max, tw_event_t *event);
double tw_get_double(tw_win_t *win, double incoming, double min, double max, tw_event_t *event);
int tw_insert_float_digit(tw_win_t *win, char *temp, int ch, int *pos, int maxlen, int line, int col, int *len, int touched);
/* Win/wgetint.c */
short tw_get_short(tw_win_t *win, int incoming, int min, int max, int base, tw_event_t *event);
int tw_get_int(tw_win_t *win, int incoming, int min, int max, int base, tw_event_t *event);
unsigned short tw_get_ushort(tw_win_t *win, unsigned short incoming, unsigned short min, unsigned short max, int base, tw_event_t *event);
unsigned int tw_get_uint(tw_win_t *win, unsigned int incoming, unsigned int min, unsigned int max, int base, tw_event_t *event);
long tw_get_long(tw_win_t *win, long incoming, long min, long max, int base, tw_event_t *event);
unsigned long tw_get_ulong(tw_win_t *win, unsigned long incoming, unsigned long min, unsigned long max, int base, tw_event_t *event);
void tw_get_int_string(tw_win_t *win, int maxlen, int base, tw_event_t *event, char *temp);
int digit(int ch, int base);
/* Win/wgetmenu.c */
int tw_get_menu(tw_win_t *win, char *string, char *list[], int str_max, tw_event_t *event);
void display_strings(tw_win_t *win, char *list[], int first_str);
/* Win/wgetseq.c */
int tw_get_seq(tw_win_t *win, char *sequence, size_t max_len);
/* Win/wgetstring.c */
void tw_get_string_putc(tw_win_t *win, int ch, tw_str_t string_type);
char *tw_get_string(tw_win_t *win, char *string, int maxlen, int field_width, tw_str_t string_type, tw_event_t *event);
char *tw_get_string_hist(tw_win_t *win, char *string, int maxlen, int field_width, tw_str_t string_type, tw_event_t *event, char *history[]);
/* Win/whigh_print.c */
void tw_high_print(tw_win_t *win, int fg, int bg, int hlfg, int hlbg, char *text);
/* Win/whl_menu.c */
void highlight_last_char(tw_win_t *win, int submenu);
void tw_highlight_menu_item(tw_win_t *win, char *text, int row, int no_color, int reverse_menu, int fg, int bg, int hl_fg, int hl_bg, int main_mode, int highlight_mode, int lc, int rc);
/* Win/whome.c */
void tw_home_win(tw_win_t *win);
/* Win/winn_border.c */
void tw_draw_border(tw_win_t *win);
/* Win/winsert_ch.c */
void tw_insertc(tw_win_t *win, int ch);
/* Win/winsert_line.c */
void tw_insert_line(tw_win_t *win);
/* Win/wlist_win.c */
void tw_list_win(tw_win_t *win, int parent_line, int parent_col);
/* Win/wmenu.c */
tw_win_t *tw_menu(tw_term_t *terminal, int row, int col, char *text[], tw_border_t *border, int no_acs, int no_color, int foreground, int background, int hl_foreground, int hl_background);
/* Win/wmouseinwin.c */
int tw_mouse_in_win(tw_win_t *win, tw_win_t *event_win, tw_event_t *event);
/* Win/wmove_down.c */
int tw_move_down(tw_win_t *win);
/* Win/wmove_left.c */
int tw_move_left(tw_win_t *win);
/* Win/wmove_right.c */
int tw_move_right(tw_win_t *win);
/* Win/wmove_to.c */
int tw_move_to(tw_win_t *win, int line, int col);
/* Win/wmove_up.c */
int tw_move_up(tw_win_t *win);
/* Win/wmsg_win.c */
tw_win_t *tw_message_win(tw_term_t *term, char *message[], int fg, int bg, int attr);
/* Win/wout_border.c */
void tw_outer_border(tw_win_t *win);
/* Win/wprint_cen.c */
void tw_print_center(tw_win_t *win, int line, char *format, ...);
/* Win/wprintat.c */
int tw_print_at(tw_win_t *win, int line, int col, char *format, ...);
/* Win/wprintf.c */
int tw_printf(tw_win_t *win, const char *format, ...);
/* Win/wputc.c */
void tw_putc(tw_win_t *win, int ch);
/* Win/wputs.c */
void tw_puts(tw_win_t *win, char *string);
void tw_nputs(tw_win_t *win, char *string, int maxlen);
/* Win/wredraw.c */
void tw_redraw(tw_win_t *win, int topline, int leftcol, int bottomline, int rightcol);
/* Win/wredraw_all.c */
void tw_redraw_all(tw_term_t *terminal);
/* Win/wredraw_line.c */
void tw_redraw_line(tw_win_t *win, int line, int leftcol, int rightcol);
void tw_redraw_line_leave_cursor(tw_win_t *win, int line, int leftcol, int rightcol);
/* Win/wresp_win.c */
int tw_response_win(tw_term_t *term, int line, int col, char *message[], char *buttons[], int extra_flags, tw_border_t *border);
/* Win/wrestore.c */
void tw_restore(tw_win_t *win, int topline, int leftcol, int bottomline, int rightcol);
/* Win/wrestore_lin.c */
void tw_restore_line(tw_win_t *win, int line, int leftcol, int rightcol);
void tw_restore_line_leave_cursor(tw_win_t *win, int line, int leftcol, int rightcol);
/* Win/wscroll_bar.c */
void tw_draw_scroll_bar(tw_win_t *bar_win);
int tw_move_scroll_bar(tw_win_t *bar_win, int numerator, int denominator);
void tw_draw_block(tw_win_t *win);
/* Win/wscroll_for.c */
void tw_scroll_forward(tw_win_t *win);
void ptw_scroll_forward(tw_win_t *win);
/* Win/wscroll_rev.c */
void tw_scroll_reverse(tw_win_t *win);
void ptw_scroll_reverse(tw_win_t *win);
/* Win/wset_bg.c */
int tw_set_background(tw_win_t *win, int color);
/* Win/wset_fg.c */
int tw_set_foreground(tw_win_t *win, int color);
/* Win/wset_wattr.c */
void tw_set_win_attr(tw_win_t *win, int normal_mode, int normal_fg, int normal_bg, int highlight_mode, int highlight_fg, int highlight_bg);
/* Win/wshadow.c */
void tw_shadow(tw_win_t *win);
void tw_checker_shadow(tw_win_t *win);
void tw_blank_shadow(tw_win_t *win);
void tw_dim_shadow(tw_win_t *win);
void tw_match_term_ch(tw_win_t *win, int line, int col);
/* Win/wsync_modes.c */
void tw_sync_modes(tw_win_t *win);
/* Win/wunlist_win.c */
void tw_unlist_win(tw_win_t *win);
int tw_show_list(tw_term_t *terminal);
