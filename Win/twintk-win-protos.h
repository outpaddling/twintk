/* Win/del-win.c */
void tww_del_win(tw_win_t **win);
/* Win/new-win.c */
tw_win_t *tww_new_win(twt_term_t *terminal, int lines, int cols, int screen_line, int screen_col, int traits);
tw_win_t *tww_simple_win(twt_term_t *terminal, int lines, int cols, int screen_line, int screen_col, int traits);
void tww_check_position(int *line_ptr, int *col_ptr, int lines, int cols, int parent_lines, int parent_cols);
void tww_default_attr(tw_win_t *win);
void tww_init_win(tw_win_t *win, int lines, int cols);
/* Win/sub-win.c */
tw_win_t *tww_sub_win(tw_win_t *parent_win, int wlines, int wcols, int parent_line, int parent_col, int traits);
/* Win/waddstr.c */
void tww_add_string(tw_win_t *win, char *string, int maxlen);
/* Win/wblank.c */
void tww_blank_field(tw_win_t *win, int len);
/* Win/wbut-resp.c */
void tww_draw_button(tw_win_t *win, int line, int col, char *button);
int tww_button_response(tw_win_t *win, int button_line, char *buttons[]);
int tww_button_action_key(char *str);
/* Win/wclear-eol.c */
void tww_clear_eol(tw_win_t *win);
/* Win/wclear-eow.c */
void tww_clear_to_eow(tw_win_t *win);
/* Win/wclear.c */
void tww_clear_win(tw_win_t *win);
/* Win/wdelete-ch.c */
void tww_del_ch(tw_win_t *win);
/* Win/wdelete-line.c */
void tww_del_line(tw_win_t *win);
/* Win/wdump.c */
int tww_dump_win(tw_win_t *win, char *filename);
/* Win/wget-item.c */
int tww_get_item(tw_win_t *win, char *menu_text[], twt_event_t *event, int *start_line, int reverse_menu, char selected_text[]);
int tww_mouse_action(tw_win_t *win, char *menu_text[], twt_event_t *event);
/* Win/wget-resp.c */
int tww_get_response(tw_win_t *win, char valid[]);
/* Win/wgetc.c */
int tww_getc(tw_win_t *win);
/* Win/wgetenum.c */
int tww_get_enum(tw_win_t *win, char *string, char *list[], int str_max, twt_event_t *event);
/* Win/wgetevent.c */
int tww_get_event(tw_win_t *win, twt_event_t *event);
/* Win/wgetfloat.c */
float tww_get_float(tw_win_t *win, double incoming, double min, double max, twt_event_t *event);
double tww_get_double(tw_win_t *win, double incoming, double min, double max, twt_event_t *event);
int tww_insert_float_digit(tw_win_t *win, char *temp, int ch, int *pos, int maxlen, int line, int col, int *len, int touched);
/* Win/wgetint.c */
short tww_get_short(tw_win_t *win, int incoming, int min, int max, int base, twt_event_t *event);
int tww_get_int(tw_win_t *win, int incoming, int min, int max, int base, twt_event_t *event);
unsigned short tww_get_ushort(tw_win_t *win, unsigned short incoming, unsigned short min, unsigned short max, int base, twt_event_t *event);
unsigned int tww_get_uint(tw_win_t *win, unsigned int incoming, unsigned int min, unsigned int max, int base, twt_event_t *event);
long tww_get_long(tw_win_t *win, long incoming, long min, long max, int base, twt_event_t *event);
unsigned long tww_get_ulong(tw_win_t *win, unsigned long incoming, unsigned long min, unsigned long max, int base, twt_event_t *event);
void tww_get_int_string(tw_win_t *win, int maxlen, int base, twt_event_t *event, char *temp);
int tww_digit(int ch, int base);
/* Win/wgetmenu.c */
int tww_get_menu(tw_win_t *win, char *string, char *list[], int str_max, twt_event_t *event);
void tww_display_strings(tw_win_t *win, char *list[], int first_str);
/* Win/wgetseq.c */
int tww_get_seq(tw_win_t *win, char *sequence, size_t max_len);
/* Win/wgetstring.c */
void tww_get_string_putc(tw_win_t *win, int ch, twc_str_t string_type);
char *tww_get_string(tw_win_t *win, char *string, int maxlen, int field_width, twc_str_t string_type, twt_event_t *event);
char *tww_get_string_hist(tw_win_t *win, char *string, int maxlen, int field_width, twc_str_t string_type, twt_event_t *event, char *history[]);
/* Win/whigh-print.c */
void tww_high_print(tw_win_t *win, int fg, int bg, int hlfg, int hlbg, char *text);
/* Win/whl-menu.c */
void tww_highlight_last_char(tw_win_t *win, int submenu);
void tww_highlight_menu_item(tw_win_t *win, char *text, int row, int no_color, int reverse_menu, int fg, int bg, int hl_fg, int hl_bg, int main_mode, int highlight_mode, int lc, int rc);
/* Win/whome.c */
void tww_home_win(tw_win_t *win);
/* Win/winn-border.c */
void tww_draw_border(tw_win_t *win);
/* Win/winsert-ch.c */
void tww_insertc(tw_win_t *win, int ch);
/* Win/winsert-line.c */
void tww_insert_line(tw_win_t *win);
/* Win/wlist-win.c */
void tww_list(tw_win_t *win, int parent_line, int parent_col);
/* Win/wmenu.c */
tw_win_t *tww_menu(twt_term_t *terminal, int row, int col, char *text[], twc_border_t *border, int no_acs, int no_color, int foreground, int background, int hl_foreground, int hl_background);
/* Win/wmouseinwin.c */
int tww_mouse_in_win(tw_win_t *win, tw_win_t *event_win, twt_event_t *event);
/* Win/wmove-down.c */
int tww_move_down(tw_win_t *win);
/* Win/wmove-left.c */
int tww_move_left(tw_win_t *win);
/* Win/wmove-right.c */
int tww_move_right(tw_win_t *win);
/* Win/wmove-to.c */
int tww_move_to(tw_win_t *win, int line, int col);
/* Win/wmove-up.c */
int tww_move_up(tw_win_t *win);
/* Win/wmsg-win.c */
tw_win_t *tww_message_win(twt_term_t *term, char *message[], int fg, int bg, int attr);
/* Win/wout-border.c */
void tww_outer_border(tw_win_t *win);
/* Win/wprint-cen.c */
void tww_print_center(tw_win_t *win, int line, char *format, ...);
/* Win/wprintat.c */
int tww_print_at(tw_win_t *win, int line, int col, char *format, ...);
/* Win/wprintf.c */
int tww_printf(tw_win_t *win, const char *format, ...);
/* Win/wputc.c */
void tww_putc(tw_win_t *win, int ch);
/* Win/wputs.c */
void tww_puts(tw_win_t *win, char *string);
void tww_nputs(tw_win_t *win, char *string, int maxlen);
/* Win/wredraw-line.c */
void tww_redraw_line(tw_win_t *win, int line, int leftcol, int rightcol);
void tww_redraw_line_leave_cursor(tw_win_t *win, int line, int leftcol, int rightcol);
/* Win/wredraw.c */
void tww_redraw(tw_win_t *win, int topline, int leftcol, int bottomline, int rightcol);
/* Win/wrestore-lin.c */
void tww_restore_line(tw_win_t *win, int line, int leftcol, int rightcol);
void tww_restore_line_leave_cursor(tw_win_t *win, int line, int leftcol, int rightcol);
/* Win/wrestore.c */
void tww_restore(tw_win_t *win, int topline, int leftcol, int bottomline, int rightcol);
/* Win/wscroll-bar.c */
void tww_draw_scroll_bar(tw_win_t *bar_win);
int tww_move_scroll_bar(tw_win_t *bar_win, int numerator, int denominator);
void tww_draw_block(tw_win_t *win);
/* Win/wscroll-for.c */
void tww_scroll_forward(tw_win_t *win);
void tww_scroll_forward_physical(tw_win_t *win);
/* Win/wscroll-rev.c */
void tww_scroll_reverse(tw_win_t *win);
void tww_scroll_reverse_physical(tw_win_t *win);
/* Win/wset-bg.c */
int tww_set_background(tw_win_t *win, int color);
/* Win/wset-fg.c */
int tww_set_foreground(tw_win_t *win, int color);
/* Win/wset-wattr.c */
void tww_set_attr(tw_win_t *win, int normal_mode, int normal_fg, int normal_bg, int highlight_mode, int highlight_fg, int highlight_bg);
/* Win/wshadow.c */
void tww_shadow(tw_win_t *win);
void tww_checker_shadow(tw_win_t *win);
void tww_blank_shadow(tw_win_t *win);
void tww_dim_shadow(tw_win_t *win);
void tww_match_term_ch(tw_win_t *win, int line, int col);
/* Win/wsync-modes.c */
void tww_sync_modes(tw_win_t *win);
/* Win/wunlist-win.c */
void tww_unlist_win(tw_win_t *win);
int _twt_print_win_list(twt_term_t *terminal);
