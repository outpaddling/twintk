/* Image/del_image.c */
void tw_del_image(tw_image_t *image, int subwin);
/* Image/iaddc.c */
void tw_iaddc(tw_image_t *image, int l, int c, int ch);
/* Image/ichange_sreg.c */
int tw_ichange_scroll_region(tw_image_t *image, int top, int bottom);
/* Image/iclear_eol.c */
void tw_iclear_eol(tw_image_t *image);
/* Image/iclear_eos.c */
void tw_iclear_eos(tw_image_t *image);
/* Image/iclr_image.c */
void tw_clear_image(tw_image_t *image);
/* Image/idelete_ch.c */
void tw_idelete_ch(tw_image_t *image);
/* Image/idump.c */
void tw_idump(tw_image_t *image);
/* Image/iinsert_ch.c */
void tw_iinsert_ch(tw_image_t *image, int ch);
/* Image/imove_down.c */
int tw_imove_down(tw_image_t *image);
/* Image/imove_left.c */
int tw_imove_left(tw_image_t *image);
/* Image/imove_right.c */
int tw_imove_right(tw_image_t *image);
/* Image/imove_to.c */
int tw_imove_to(tw_image_t *image, int line, int col);
/* Image/imove_up.c */
int tw_imove_up(tw_image_t *image);
/* Image/inext_line.c */
void tw_inext_line(tw_image_t *image);
/* Image/init_image.c */
void tw_init_image(tw_image_t *image, int lines, int cols, int traits);
/* Image/iputc.c */
void tw_iputc(tw_image_t *image, int ch);
/* Image/iputs.c */
void tw_iputs(tw_image_t *image, char *str);
/* Image/iscroll_for.c */
void tw_iscroll_forward(tw_image_t *image, int topline, int bottomline);
/* Image/iscroll_rev.c */
void tw_iscroll_reverse(tw_image_t *image, int topline, int bottomline);
/* Image/new_image.c */
void tw_new_image(tw_image_t *image, int lines, int cols, int traits);
/* Image/sub_image.c */
void tw_sub_image(tw_image_t *parent_image, tw_image_t *image, int lines, int cols, int parent_line, int parent_col, int traits);
