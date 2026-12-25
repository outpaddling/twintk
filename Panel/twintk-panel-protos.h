/* Panel/init-double.c */
void tw_pinit_double(tw_panel_t *panel, int line, int col, double min, double max, char *prompt, char *help, double *double_ptr);
/* Panel/init-enum.c */
void tw_pinit_enum(tw_panel_t *panel, int line, int col, int len, char *list[], char *prompt, char *help, char *string_ptr);
/* Panel/init-int.c */
void tw_pinit_int(tw_panel_t *panel, int line, int col, int min, int max, char *prompt, char *help, int *int_ptr);
void tw_pinit_uint(tw_panel_t *panel, int line, int col, unsigned int min, unsigned int max, char *prompt, char *help, unsigned int *uint_ptr);
/* Panel/init-ldouble.c */
void tw_pinit_ldouble(tw_panel_t *panel, int line, int col, long double min, long double max, char *prompt, char *help, long double *ldouble_ptr);
/* Panel/init-llong.c */
void tw_pinit_llong(tw_panel_t *panel, int line, int col, long long min, long long max, char *prompt, char *help, long long *llong_ptr);
/* Panel/init-long.c */
void tw_pinit_long(tw_panel_t *panel, int line, int col, long min, long max, char *prompt, char *help, long *long_ptr);
/* Panel/init-menu.c */
void tw_pinit_menu(tw_panel_t *panel, tw_win_t *win, int string_len, char *list[], char *help, char *string_ptr);
/* Panel/init-string.c */
void tw_pinit_string(tw_panel_t *panel, int line, int col, int string_len, int field_len, tw_wstr_t tw_str_type, char *prompt, char *help, char *string_ptr);
/* Panel/panel-check.c */
void tw_pexpand_panel_if_needed(tw_panel_t *panel);
/* Panel/print-cur.c */
void tw_pprint_current(tw_win_t *win, tw_pfield_t *fields, int nfields);
/* Panel/wget-path.c */
int tw_pget_pathname(tw_win_t *win, char *file_name, char *file_spec);
int tw_plist_files(char *names[], char *pattern, int file_type, size_t max_names);
/* Panel/winput-pan.c */
void tw_pgoto_field(tw_win_t *win, tw_pfield_t *field, int original_mode);
int tw_pinput_panel(tw_win_t *win, tw_panel_t *panel, int help_line);
void tw_pinit_fields(tw_pfield_t fields[], int menu_str_link[], int nfields);
int tw_pmouse_event(tw_win_t *win, tw_pfield_t fields[], tw_event_t *event, char *help, int help_line, int nfields, int ch, int *c);
void tw_pcopy_data(tw_pfield_t fields[], int nfields, int menu_str_link[]);
void tw_pfree_temp_fields(tw_pfield_t fields[], int nfields);
