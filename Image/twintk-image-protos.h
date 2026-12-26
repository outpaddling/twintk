/* Image/del-image.c */
void twi_del_image(tw_image_t *image, int subwin);
/* Image/iaddc.c */
void twi_addc(tw_image_t *image, int l, int c, int ch);
/* Image/ichange-sreg.c */
int twi_change_scroll_region(tw_image_t *image, int top, int bottom);
/* Image/iclear-eol.c */
void twi_clear_eol(tw_image_t *image);
/* Image/iclear-eos.c */
void twi_clear_eos(tw_image_t *image);
/* Image/iclr-image.c */
void twi_clear_image(tw_image_t *image);
/* Image/idelete-ch.c */
void twi_delete_ch(tw_image_t *image);
/* Image/idump.c */
void twi_dump(tw_image_t *image);
/* Image/iinsert-ch.c */
void twi_insert_ch(tw_image_t *image, int ch);
/* Image/imove-down.c */
int twi_move_down(tw_image_t *image);
/* Image/imove-left.c */
int twi_move_left(tw_image_t *image);
/* Image/imove-right.c */
int twi_move_right(tw_image_t *image);
/* Image/imove-to.c */
int twi_move_to(tw_image_t *image, int line, int col);
/* Image/imove-up.c */
int twi_move_up(tw_image_t *image);
/* Image/inext-line.c */
void twi_next_line(tw_image_t *image);
/* Image/init-image.c */
void twi_init_image(tw_image_t *image, int lines, int cols, int traits);
/* Image/iputc.c */
void twi_putc(tw_image_t *image, int ch);
/* Image/iputs.c */
void twi_puts(tw_image_t *image, char *str);
/* Image/iscroll-for.c */
void twi_scroll_forward(tw_image_t *image, int topline, int bottomline);
/* Image/iscroll-rev.c */
void twi_scroll_reverse(tw_image_t *image, int topline, int bottomline);
/* Image/new-image.c */
void twi_new_image(tw_image_t *image, int lines, int cols, int traits);
/* Image/sub-image.c */
void twi_sub_image(tw_image_t *parent_image, tw_image_t *image, int lines, int cols, int parent_line, int parent_col, int traits);
