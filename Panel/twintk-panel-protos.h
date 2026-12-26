/* Panel/init-double.c */
void twp_init_double(twp_panel_t *panel, int line, int col, double min, double max, char *prompt, char *help, double *double_ptr);
/* Panel/init-enum.c */
void twp_init_enum(twp_panel_t *panel, int line, int col, int len, char *list[], char *prompt, char *help, char *string_ptr);
/* Panel/init-int.c */
void twp_init_int(twp_panel_t *panel, int line, int col, int min, int max, char *prompt, char *help, int *int_ptr);
void twp_init_uint(twp_panel_t *panel, int line, int col, unsigned int min, unsigned int max, char *prompt, char *help, unsigned int *uint_ptr);
/* Panel/init-ldouble.c */
void twp_init_ldouble(twp_panel_t *panel, int line, int col, long double min, long double max, char *prompt, char *help, long double *ldouble_ptr);
/* Panel/init-llong.c */
void twp_init_llong(twp_panel_t *panel, int line, int col, long long min, long long max, char *prompt, char *help, long long *llong_ptr);
/* Panel/init-long.c */
void twp_init_long(twp_panel_t *panel, int line, int col, long min, long max, char *prompt, char *help, long *long_ptr);
/* Panel/init-menu.c */
void twp_init_menu(twp_panel_t *panel, tww_win_t *win, int string_len, char *list[], char *help, char *string_ptr);
/* Panel/init-string.c */
void twp_init_string(twp_panel_t *panel, int line, int col, int string_len, int field_len, twc_str_t tw_str_type, char *prompt, char *help, char *string_ptr);
/* Panel/panel-check.c */
void twp_expand_panel_if_needed(twp_panel_t *panel);
/* Panel/print-cur.c */
void twp_print_current(tww_win_t *win, twp_field_t *fields, int nfields);
/* Panel/wget-path.c */
int twp_get_pathname(tww_win_t *win, char *file_name, char *file_spec);
int twp_list_files(char *names[], char *pattern, int file_type, size_t max_names);
/* Panel/winput-pan.c */
void twp_goto_field(tww_win_t *win, twp_field_t *field, int original_mode);
int twp_input_panel(tww_win_t *win, twp_panel_t *panel, int help_line);
void twp_init_fields(twp_field_t fields[], int menu_str_link[], int nfields);
int twp_mouse_event(tww_win_t *win, twp_field_t fields[], twt_event_t *event, char *help, int help_line, int nfields, int ch, int *c);
void twp_copy_data(twp_field_t fields[], int nfields, int menu_str_link[]);
void twp_free_temp_fields(twp_field_t fields[], int nfields);
