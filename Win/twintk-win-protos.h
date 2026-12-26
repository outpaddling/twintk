/* Win/del-win.c */
void tww_del_win(tww_win_t **win);
/* Win/new-win.c */
tww_win_t *tww_new_win(twt_term_t *terminal, int lines, int cols, int screen_line, int screen_col, int traits);
tww_win_t *tww_simple_win(twt_term_t *terminal, int lines, int cols, int screen_line, int screen_col, int traits);
void tww_check_position(int *line_ptr, int *col_ptr, int lines, int cols, int parent_lines, int parent_cols);
void tww_default_attr(tww_win_t *win);
void tww_init_win(tww_win_t *win, int lines, int cols);
/* Win/sub-win.c */
tww_win_t *tww_sub_win(tww_win_t *parent_win, int wlines, int wcols, int parent_line, int parent_col, int traits);
/* Win/waddstr.c */
void tww_add_string(tww_win_t *win, char *string, int maxlen);
/* Win/wblank.c */
void tww_blank_field(tww_win_t *win, int len);
/* Win/wbut-resp.c */
void tww_draw_button(tww_win_t *win, int line, int col, char *button);
int tww_button_response(tww_win_t *win, int button_line, char *buttons[]);
int tww_button_action_key(char *str);
/* Win/wclear-eol.c */
void tww_clear_eol(tww_win_t *win);
/* Win/wclear-eow.c */
void tww_clear_to_eow(tww_win_t *win);
/* Win/wclear.c */
void tww_clear_win(tww_win_t *win);
/* Win/wdelete-ch.c */
void tww_del_ch(tww_win_t *win);
/* Win/wdelete-line.c */
void tww_del_line(tww_win_t *win);
/* Win/wdump.c */
int tww_dump_win(tww_win_t *win, char *filename);
/* Win/wget-item.c */
int tww_get_item(tww_win_t *win, char *menu_text[], twt_event_t *event, int *start_line, int reverse_menu, char selected_text[]);
int tww_mouse_action(tww_win_t *win, char *menu_text[], twt_event_t *event);
/* Win/wget-resp.c */
int tww_get_response(tww_win_t *win, char valid[]);
/* Win/wgetc.c */
int tww_getc(tww_win_t *win);
/* Win/wgetenum.c */
int tww_get_enum(tww_win_t *win, char *string, char *list[], int str_max, twt_event_t *event);
/* Win/wgetevent.c */
int tww_get_event(tww_win_t *win, twt_event_t *event);
/* Win/wgetfloat.c */
float tww_get_float(tww_win_t *win, double incoming, double min, double max, twt_event_t *event);
double tww_get_double(tww_win_t *win, double incoming, double min, double max, twt_event_t *event);
int tww_insert_float_digit(tww_win_t *win, char *temp, int ch, int *pos, int maxlen, int line, int col, int *len, int touched);
/* Win/wgetint.c */
short tww_get_short(tww_win_t *win, int incoming, int min, int max, int base, twt_event_t *event);
int tww_get_int(tww_win_t *win, int incoming, int min, int max, int base, twt_event_t *event);
unsigned short tww_get_ushort(tww_win_t *win, unsigned short incoming, unsigned short min, unsigned short max, int base, twt_event_t *event);
unsigned int tww_get_uint(tww_win_t *win, unsigned int incoming, unsigned int min, unsigned int max, int base, twt_event_t *event);
long tww_get_long(tww_win_t *win, long incoming, long min, long max, int base, twt_event_t *event);
unsigned long tww_get_ulong(tww_win_t *win, unsigned long incoming, unsigned long min, unsigned long max, int base, twt_event_t *event);
void tww_get_int_string(tww_win_t *win, int maxlen, int base, twt_event_t *event, char *temp);
int tww_digit(int ch, int base);
/* Win/wgetmenu.c */
int tww_get_menu(tww_win_t *win, char *string, char *list[], int str_max, twt_event_t *event);
void tww_display_strings(tww_win_t *win, char *list[], int first_str);
/* Win/wgetseq.c */
int tww_get_seq(tww_win_t *win, char *sequence, size_t max_len);
/* Win/wgetstring.c */
void tww_get_string_putc(tww_win_t *win, int ch, twc_str_t string_type);
char *tww_get_string(tww_win_t *win, char *string, int maxlen, int field_width, twc_str_t string_type, twt_event_t *event);
char *tww_get_string_hist(tww_win_t *win, char *string, int maxlen, int field_width, twc_str_t string_type, twt_event_t *event, char *history[]);
/* Win/whigh-print.c */
void tww_high_print(tww_win_t *win, int fg, int bg, int hlfg, int hlbg, char *text);
/* Win/whl-menu.c */
void tww_highlight_last_char(tww_win_t *win, int submenu);
void tww_highlight_menu_item(tww_win_t *win, char *text, int row, int no_color, int reverse_menu, int fg, int bg, int hl_fg, int hl_bg, int main_mode, int highlight_mode, int lc, int rc);
/* Win/whome.c */
void tww_home_win(tww_win_t *win);
/* Win/winn-border.c */
void tww_draw_border(tww_win_t *win);
/* Win/winsert-ch.c */
void tww_insertc(tww_win_t *win, int ch);
/* Win/winsert-line.c */
void tww_insert_line(tww_win_t *win);
/* Win/wlist-win.c */
void tww_list(tww_win_t *win, int parent_line, int parent_col);
/* Win/wmenu.c */
tww_win_t *tww_menu(twt_term_t *terminal, int row, int col, char *text[], twc_border_t *border, int no_acs, int no_color, int foreground, int background, int hl_foreground, int hl_background);
/* Win/wmouseinwin.c */
int tww_mouse_in_win(tww_win_t *win, tww_win_t *event_win, twt_event_t *event);
/* Win/wmove-down.c */
int tww_move_down(tww_win_t *win);
/* Win/wmove-left.c */
int tww_move_left(tww_win_t *win);
/* Win/wmove-right.c */
int tww_move_right(tww_win_t *win);
/* Win/wmove-to.c */
int tww_move_to(tww_win_t *win, int line, int col);
/* Win/wmove-up.c */
int tww_move_up(tww_win_t *win);
/* Win/wmsg-win.c */
tww_win_t *tww_message_win(twt_term_t *term, char *message[], int fg, int bg, int attr);
/* Win/wout-border.c */
void tww_outer_border(tww_win_t *win);
/* Win/wprint-cen.c */
void tww_print_center(tww_win_t *win, int line, char *format, ...);
/* Win/wprintat.c */
int tww_print_at(tww_win_t *win, int line, int col, char *format, ...);
/* Win/wprintf.c */
int tww_printf(tww_win_t *win, const char *format, ...);
/* Win/wputc.c */
void tww_putc(tww_win_t *win, int ch);
/* Win/wputs.c */
void tww_puts(tww_win_t *win, char *string);
void tww_nputs(tww_win_t *win, char *string, int maxlen);
/* Win/wredraw-line.c */
void tww_redraw_line(tww_win_t *win, int line, int leftcol, int rightcol);
void tww_redraw_line_leave_cursor(tww_win_t *win, int line, int leftcol, int rightcol);
/* Win/wredraw.c */
void tww_redraw(tww_win_t *win, int topline, int leftcol, int bottomline, int rightcol);
/* Win/wrestore-lin.c */
void tww_restore_line(tww_win_t *win, int line, int leftcol, int rightcol);
void tww_restore_line_leave_cursor(tww_win_t *win, int line, int leftcol, int rightcol);
/* Win/wrestore.c */
void tww_restore(tww_win_t *win, int topline, int leftcol, int bottomline, int rightcol);
/* Win/wscroll-bar.c */
void tww_draw_scroll_bar(tww_win_t *bar_win);
int tww_move_scroll_bar(tww_win_t *bar_win, int numerator, int denominator);
void tww_draw_block(tww_win_t *win);
/* Win/wscroll-for.c */
void tww_scroll_forward(tww_win_t *win);
void tww_scroll_forward_physical(tww_win_t *win);
/* Win/wscroll-rev.c */
void tww_scroll_reverse(tww_win_t *win);
void tww_scroll_reverse_physical(tww_win_t *win);
/* Win/wset-bg.c */
int tww_set_background(tww_win_t *win, int color);
/* Win/wset-fg.c */
int tww_set_foreground(tww_win_t *win, int color);
/* Win/wset-wattr.c */
void tww_set_attr(tww_win_t *win, int normal_mode, int normal_fg, int normal_bg, int highlight_mode, int highlight_fg, int highlight_bg);
/* Win/wshadow.c */
void tww_shadow(tww_win_t *win);
void tww_checker_shadow(tww_win_t *win);
void tww_blank_shadow(tww_win_t *win);
void tww_dim_shadow(tww_win_t *win);
void tww_match_term_ch(tww_win_t *win, int line, int col);
/* Win/wsync-modes.c */
void tww_sync_modes(tww_win_t *win);
/* Win/wunlist-win.c */
void tww_unlist_win(tww_win_t *win);
int _twt_print_win_list(twt_term_t *terminal);
