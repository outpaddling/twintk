/* Image/del-image.c */
void twi_del_image(twi_image_t *image, int subwin);
/* Image/iaddc.c */
void twi_addc(twi_image_t *image, int l, int c, int ch);
/* Image/ichange-sreg.c */
int twi_change_scroll_region(twi_image_t *image, int top, int bottom);
/* Image/iclear-eol.c */
void twi_clear_eol(twi_image_t *image);
/* Image/iclear-eos.c */
void twi_clear_eos(twi_image_t *image);
/* Image/iclr-image.c */
void twi_clear_image(twi_image_t *image);
/* Image/idelete-ch.c */
void twi_delete_ch(twi_image_t *image);
/* Image/idump.c */
void twi_dump(twi_image_t *image);
/* Image/iinsert-ch.c */
void twi_insert_ch(twi_image_t *image, int ch);
/* Image/imove-down.c */
int twi_move_down(twi_image_t *image);
/* Image/imove-left.c */
int twi_move_left(twi_image_t *image);
/* Image/imove-right.c */
int twi_move_right(twi_image_t *image);
/* Image/imove-to.c */
int twi_move_to(twi_image_t *image, int line, int col);
/* Image/imove-up.c */
int twi_move_up(twi_image_t *image);
/* Image/inext-line.c */
void twi_next_line(twi_image_t *image);
/* Image/init-image.c */
void twi_init_image(twi_image_t *image, int lines, int cols, int traits);
/* Image/iputc.c */
void twi_putc(twi_image_t *image, int ch);
/* Image/iputs.c */
void twi_puts(twi_image_t *image, char *str);
/* Image/iscroll-for.c */
void twi_scroll_forward(twi_image_t *image, int topline, int bottomline);
/* Image/iscroll-rev.c */
void twi_scroll_reverse(twi_image_t *image, int topline, int bottomline);
/* Image/new-image.c */
void twi_new_image(twi_image_t *image, int lines, int cols, int traits);
/* Image/sub-image.c */
void twi_sub_image(twi_image_t *parent_image, twi_image_t *image, int lines, int cols, int parent_line, int parent_col, int traits);
