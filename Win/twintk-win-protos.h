/* Win/del-win.c */
void tw_wdel_win(tw_win_t **win);
/* Win/new-win.c */
tw_win_t *tw_wnew_win(tw_term_t *terminal, int lines, int cols, int screen_line, int screen_col, int traits);
tw_win_t *tw_wsimple_win(tw_term_t *terminal, int lines, int cols, int screen_line, int screen_col, int traits);
void tw_check_position(int *line_ptr, int *col_ptr, int lines, int cols, int parent_lines, int parent_cols);
void tw_wdefault_attr(tw_win_t *win);
void tw_winit_win(tw_win_t *win, int lines, int cols);
/* Win/sub-win.c */
tw_win_t *tw_wsub_win(tw_win_t *parent_win, int wlines, int wcols, int parent_line, int parent_col, int traits);
/* Win/waddstr.c */
void tw_wadd_string(tw_win_t *win, char *string, int maxlen);
/* Win/wblank.c */
void tw_wblank_field(tw_win_t *win, int len);
/* Win/wbut-resp.c */
void tw_wdraw_button(tw_win_t *win, int line, int col, char *button);
int tw_wbutton_response(tw_win_t *win, int button_line, char *buttons[]);
int tw_wbutton_action_key(char *str);
/* Win/wclear.c */
void tw_wclear_win(tw_win_t *win);
/* Win/wclear-eol.c */
void tw_wclear_eol(tw_win_t *win);
/* Win/wclear-eow.c */
void tw_wclear_to_eow(tw_win_t *win);
/* Win/wdelete-ch.c */
void tw_wdel_ch(tw_win_t *win);
/* Win/wdelete-line.c */
void tw_wdel_line(tw_win_t *win);
/* Win/wdump.c */
int tw_wdump_win(tw_win_t *win, char *filename);
/* Win/wget-item.c */
int tw_wget_item(tw_win_t *win, char *menu_text[], tw_event_t *event, int *start_line, int reverse_menu, char selected_text[]);
int tw_wmouse_action(tw_win_t *win, char *menu_text[], tw_event_t *event);
/* Win/wget-resp.c */
int tw_wget_response(tw_win_t *win, char valid[]);
/* Win/wgetc.c */
int tw_wgetc(tw_win_t *win);
/* Win/wgetenum.c */
int tw_wget_enum(tw_win_t *win, char *string, char *list[], int str_max, tw_event_t *event);
/* Win/wgetevent.c */
int tw_wget_event(tw_win_t *win, tw_event_t *event);
/* Win/wgetfloat.c */
float tw_wget_float(tw_win_t *win, double incoming, double min, double max, tw_event_t *event);
double tw_wget_double(tw_win_t *win, double incoming, double min, double max, tw_event_t *event);
int tw_winsert_float_digit(tw_win_t *win, char *temp, int ch, int *pos, int maxlen, int line, int col, int *len, int touched);
/* Win/wgetint.c */
short tw_wget_short(tw_win_t *win, int incoming, int min, int max, int base, tw_event_t *event);
int tw_wget_int(tw_win_t *win, int incoming, int min, int max, int base, tw_event_t *event);
unsigned short tw_wget_ushort(tw_win_t *win, unsigned short incoming, unsigned short min, unsigned short max, int base, tw_event_t *event);
unsigned int tw_wget_uint(tw_win_t *win, unsigned int incoming, unsigned int min, unsigned int max, int base, tw_event_t *event);
long tw_wget_long(tw_win_t *win, long incoming, long min, long max, int base, tw_event_t *event);
unsigned long tw_wget_ulong(tw_win_t *win, unsigned long incoming, unsigned long min, unsigned long max, int base, tw_event_t *event);
void tw_wget_int_string(tw_win_t *win, int maxlen, int base, tw_event_t *event, char *temp);
int tw_digit(int ch, int base);
/* Win/wgetmenu.c */
int tw_wget_menu(tw_win_t *win, char *string, char *list[], int str_max, tw_event_t *event);
void tw_wdisplay_strings(tw_win_t *win, char *list[], int first_str);
/* Win/wgetseq.c */
int tw_wget_seq(tw_win_t *win, char *sequence, size_t max_len);
/* Win/wgetstring.c */
void tw_wget_string_putc(tw_win_t *win, int ch, tw_wstr_t string_type);
char *tw_wget_string(tw_win_t *win, char *string, int maxlen, int field_width, tw_wstr_t string_type, tw_event_t *event);
char *tw_wget_string_hist(tw_win_t *win, char *string, int maxlen, int field_width, tw_wstr_t string_type, tw_event_t *event, char *history[]);
/* Win/whigh-print.c */
void tw_whigh_print(tw_win_t *win, int fg, int bg, int hlfg, int hlbg, char *text);
/* Win/whl-menu.c */
void tw_whighlight_last_char(tw_win_t *win, int submenu);
void tw_whighlight_menu_item(tw_win_t *win, char *text, int row, int no_color, int reverse_menu, int fg, int bg, int hl_fg, int hl_bg, int main_mode, int highlight_mode, int lc, int rc);
/* Win/whome.c */
void tw_whome_win(tw_win_t *win);
/* Win/winn-border.c */
void tw_wdraw_border(tw_win_t *win);
/* Win/winsert-ch.c */
void tw_winsertc(tw_win_t *win, int ch);
/* Win/winsert-line.c */
void tw_winsert_line(tw_win_t *win);
/* Win/wlist-win.c */
void tw_wlist(tw_win_t *win, int parent_line, int parent_col);
/* Win/wmenu.c */
tw_win_t *tw_wmenu(tw_term_t *terminal, int row, int col, char *text[], tw_border_t *border, int no_acs, int no_color, int foreground, int background, int hl_foreground, int hl_background);
/* Win/wmouseinwin.c */
int tw_wmouse_in_win(tw_win_t *win, tw_win_t *event_win, tw_event_t *event);
/* Win/wmove-down.c */
int tw_wmove_down(tw_win_t *win);
/* Win/wmove-left.c */
int tw_wmove_left(tw_win_t *win);
/* Win/wmove-right.c */
int tw_wmove_right(tw_win_t *win);
/* Win/wmove-to.c */
int tw_wmove_to(tw_win_t *win, int line, int col);
/* Win/wmove-up.c */
int tw_wmove_up(tw_win_t *win);
/* Win/wmsg-win.c */
tw_win_t *tw_wmessage_win(tw_term_t *term, char *message[], int fg, int bg, int attr);
/* Win/wout-border.c */
void tw_wouter_border(tw_win_t *win);
/* Win/wprint-cen.c */
void tw_wprint_center(tw_win_t *win, int line, char *format, ...);
/* Win/wprintat.c */
int tw_wprint_at(tw_win_t *win, int line, int col, char *format, ...);
/* Win/wprintf.c */
int tw_wprintf(tw_win_t *win, const char *format, ...);
/* Win/wputc.c */
void tw_wputc(tw_win_t *win, int ch);
/* Win/wputs.c */
void tw_wputs(tw_win_t *win, char *string);
void tw_wnputs(tw_win_t *win, char *string, int maxlen);
/* Win/wredraw.c */
void tw_wredraw(tw_win_t *win, int topline, int leftcol, int bottomline, int rightcol);
/* Win/wredraw-all.c */
void tw_wredraw_all(tw_term_t *terminal);
/* Win/wredraw-line.c */
void tw_wredraw_line(tw_win_t *win, int line, int leftcol, int rightcol);
void tw_wredraw_line_leave_cursor(tw_win_t *win, int line, int leftcol, int rightcol);
/* Win/wresp-win.c */
int tw_wresponse_win(tw_term_t *term, int line, int col, char *message[], char *buttons[], int extra_flags, tw_border_t *border);
/* Win/wrestore.c */
void tw_wrestore(tw_win_t *win, int topline, int leftcol, int bottomline, int rightcol);
/* Win/wrestore-lin.c */
void tw_wrestore_line(tw_win_t *win, int line, int leftcol, int rightcol);
void tw_wrestore_line_leave_cursor(tw_win_t *win, int line, int leftcol, int rightcol);
/* Win/wscroll-bar.c */
void tw_wdraw_scroll_bar(tw_win_t *bar_win);
int tw_wmove_scroll_bar(tw_win_t *bar_win, int numerator, int denominator);
void tw_wdraw_block(tw_win_t *win);
/* Win/wscroll-for.c */
void tw_wscroll_forward(tw_win_t *win);
void tw_wscroll_forward_physical(tw_win_t *win);
/* Win/wscroll-rev.c */
void tw_wscroll_reverse(tw_win_t *win);
void tw_wscroll_reverse_physical(tw_win_t *win);
/* Win/wset-bg.c */
int tw_wset_background(tw_win_t *win, int color);
/* Win/wset-fg.c */
int tw_wset_foreground(tw_win_t *win, int color);
/* Win/wset-wattr.c */
void tw_wset_attr(tw_win_t *win, int normal_mode, int normal_fg, int normal_bg, int highlight_mode, int highlight_fg, int highlight_bg);
/* Win/wshadow.c */
void tw_wshadow(tw_win_t *win);
void tw_wchecker_shadow(tw_win_t *win);
void tw_wblank_shadow(tw_win_t *win);
void tw_wdim_shadow(tw_win_t *win);
void tw_wmatch_term_ch(tw_win_t *win, int line, int col);
/* Win/wsync-modes.c */
void tw_wsync_modes(tw_win_t *win);
/* Win/wunlist-win.c */
void tw_wunlist_win(tw_win_t *win);
int tw_wshow_list(tw_term_t *terminal);
