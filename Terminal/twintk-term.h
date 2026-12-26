#ifndef _TWINTK_TERM_H_
#define _TWINTK_TERM_H_

#ifdef  __cplusplus
extern "C" {
#endif

/***********************************************************************
 * (c) Copyright 1996 by Jason W. Bacon.  All Rights Reserved.
 *
 * This copyright is protected by United States federal
 * law.  Violators WILL be prosecuted to the full extent of the law.
 *
 * Commercial software may not be copied, except under express permission
 * of the author or current owner of the copyright.
 * 
 * GNU public software may be copied and distributed provided all the
 * conditions specified in LICENSE.DOC are maintained.
 *
 * See the file LICENSE.DOC, provided with this software, for details
 * of your rights and responsibilities regarding this software.
 ***********************************************************************/
 

#if !defined(_STDIO_H_) && !defined(__STDIO_H__)
#include <stdio.h>
#endif

#include "twintk-image.h"    /* Includes term.h and termios.h */
#include "twintk-mouse.h"

enum { TWT_C_IFLAG, TWT_C_OFLAG, TWT_C_CFLAG, TWT_C_LFLAG, TWT_C_LINE };

/*****************/
/* General stuff */

#define TWT_TERMINFO_DIR    "share/twintk/terminfo"

#define TWT_STACK_SIZE       40

#define TWT_NPUSH(x)    if (stack_index < TWT_STACK_SIZE)\
			stack[stack_index++].num = (x);

#define TWT_NPOP()  ((stack_index > 0) ? stack[--stack_index].num : 0)
#define TWT_SPOP()  ((stack_index > 0) ? stack[--stack_index].str : (char *) 0)

typedef union
{
    int         num;
    char        *str;
}   twt_stack_item_t;

/* Control chars that are modified on output in OPOST mode */
#define TWT_EOT '\004'
#define TWT_TAB '\t'
#define TWT_NL  '\n'
#define TWT_DLE '\020'
#define TWT_ESC '\033'

/******************/
/* Terminfo stuff */

#define TWT_ENV             NULL

#define TWT_BUFF_SIZE      4096
#define TWT_TERM_NAME_MAX   40

#define TWT_TERM_MAGIC      0432
#define TWT_NAME_SIZE       128

/* Terminfo binary header */
struct tinfo_header
{
    short   magic;              /* Magic Number (0432)                  */
    short   name_size;          /* Size of names section                */
    short   bool_count;         /* Number of booleans                   */
    short   num_count;          /* Number of numbers                    */
    short   str_count;          /* Number of strings                    */
    short   str_size;           /* Size of string table                 */
};

/***************************************/
/* Portable alternate character macros */

#define TWT_ACS_MISSING         0x100   /* Bit 8 is flag for missing ACS codes */

#define TWT_ACS_ULCORNER(term) ((term)->acs_map['l'])  /* upper left corner */
#define TWT_ACS_LLCORNER(term) ((term)->acs_map['m'])  /* lower left corner */
#define TWT_ACS_URCORNER(term) ((term)->acs_map['k'])  /* upper right corner */
#define TWT_ACS_LRCORNER(term) ((term)->acs_map['j'])  /* lower right corner */
#define TWT_ACS_RTEE(term)     ((term)->acs_map['u'])  /* right tee */
#define TWT_ACS_LTEE(term)     ((term)->acs_map['t'])  /* left tee */
#define TWT_ACS_BTEE(term)     ((term)->acs_map['v'])  /* bottom tee */
#define TWT_ACS_TTEE(term)     ((term)->acs_map['w'])  /* top tee */
#define TWT_ACS_HLINE(term)    ((term)->acs_map['q'])  /* horizontal line */
#define TWT_ACS_VLINE(term)    ((term)->acs_map['x'])  /* vertical line */
#define TWT_ACS_PLUS(term)     ((term)->acs_map['n'])  /* plus */
#define TWT_ACS_S1(term)       ((term)->acs_map['o'])  /* scan line 1 */
#define TWT_ACS_S9(term)       ((term)->acs_map['s'])  /* scan line 9 */
#define TWT_ACS_DIAMOND(term)  ((term)->acs_map['`'])  /* diamond */
#define TWT_ACS_CKBOARD(term)  ((term)->acs_map['a'])  /* checker board (stipple) */
#define TWT_ACS_DEGREE(term)   ((term)->acs_map['f'])  /* degree symbol */
#define TWT_ACS_PLMINUS(term)  ((term)->acs_map['g'])  /* plus/minus */
#define TWT_ACS_BULLET(term)   ((term)->acs_map['~'])  /* bullet */
#define TWT_ACS_LARROW(term)   ((term)->acs_map[','])  /* arrow pointing left */
#define TWT_ACS_RARROW(term)   ((term)->acs_map['+'])  /* arrow pointing right */
#define TWT_ACS_DARROW(term)   ((term)->acs_map['.'])  /* arrow pointing down */
#define TWT_ACS_UARROW(term)   ((term)->acs_map['-'])  /* arrow pointing up */
#define TWT_ACS_BOARD(term)    ((term)->acs_map['h'])  /* board of squares */
#define TWT_ACS_LANTERN(term)  ((term)->acs_map['i'])  /* lantern symbol */
#define TWT_ACS_BLOCK(term)    ((term)->acs_map['0'])  /* solid square block */


/******************************/
/* Sequences for keys, screen */

#define TWT_SEQ_LEN         64      /* Sequence strings are strduped(), so this
				   can be way bigger than necessary */
#define TWT_INITIAL_KEYS    256     /* Start count for term->max_keys */
#define TWT_MORE_KEYS       32      /* Increment for expanding term->max_keys */
#define TWT_UNDEFINED_KEY   -2
#define TWT_SEQ_TOO_LONG    -3

/* twt_st_add_seq() errors */
#define TWT_SEQ_TABLE_FULL  -1
#define TWT_NULL_SEQ_STR    -2
#define TWT_SEQ_COLLISION   -3

/* DEC vt200/xterm mouse stuff */
#define TWT_X10_MOUSE           9
#define TWT_NORMAL_MOUSE        1000
#define TWT_HIGHLIGHT_MOUSE     1001
#define TWT_CELL_MOTION_MOUSE   1002
#define TWT_ALL_MOTION_MOUSE    1003

/* twt_init_term flags */
#define TWT_MOUSE_ON    0x0001

#define TWT_TERMINFO_MOUSE_ON(t,m) /* DECSET with parm */\
    {\
	if ( (t)->get_mouse != NULL )\
	{\
	    twt_raw_print(t,twt_parm((t)->get_mouse,m);\
	}\
    }

#define TWT_TERMINFO_MOUSE_OFF(t)\
    if ( (t)->get_mouse != NULL )\
	twt_raw_print(t,"\033[?1000l")  /* DECRST with parm 1000  */

#define TWT_GET_TERMINFO_MOUSE_POS(t,row,col)\
	    col = twt_getc(t) - 33,\
	    row = twt_getc(t) - 33

/* Sequence table entries */
typedef struct
{   
    int     value;
    char    *string;
}   twt_sequ_t;

/* Event values */
#define TWT_KEY_PRESS       0X0001
#define TWT_KEY_RELEASE     0X0002

#define TWT_BUTTON1_PRESS   0X0004
#define TWT_BUTTON2_PRESS   0X0008
#define TWT_BUTTON3_PRESS   0X0010
#define TWT_BUTTON_PRESS    (TWT_BUTTON1_PRESS|TWT_BUTTON2_PRESS|TWT_BUTTON3_PRESS)

/* Button release x should be (button press x) << 3 for twt_getevent */
#define TWT_BUTTON1_RELEASE 0X0020
#define TWT_BUTTON2_RELEASE 0X0040
#define TWT_BUTTON3_RELEASE 0X0080
#define TWT_BUTTON_RELEASE  (TWT_BUTTON1_RELEASE|TWT_BUTTON2_RELEASE|TWT_BUTTON3_RELEASE)

#define TWT_MOTION          0X0100
#define TWT_BUTTON1_MOTION  (TWT_BUTTON1_PRESS|TWT_MOTION)
#define TWT_BUTTON2_MOTION  (TWT_BUTTON2_PRESS|TWT_MOTION)
#define TWT_BUTTON3_MOTION  (TWT_BUTTON3_PRESS|TWT_MOTION)
#define TWT_BUTTON_MOTION   (TWT_BUTTON_PRESS|TWT_MOTION)

/* button_status values */
#define TWT_BUTTON_DOWN     0
#define TWT_BUTTON_UP       1
#define TWT_BUTTON_UNKNOWN  -1

typedef int twt_event_category_t;

typedef struct
{
    twt_event_category_t  category;
    int         repeat;
    short       value;
    char        mouse_line;
    char        mouse_col;
    char        seq[TWT_SEQ_LEN+1];
}   twt_event_t;

#define TWT_EVENT_INIT  {0,-1,0,0,0,""}

typedef enum
{
    TWT_KEY_BACKSPACE = 256,
    TWT_KEY_CATAB = 257,
    TWT_KEY_CLEAR = 258,
    TWT_KEY_CTAB = 259,
    TWT_KEY_DC = 260,
    TWT_KEY_DL = 261,
    TWT_KEY_DOWN = 262,
    TWT_KEY_EIC = 263,
    TWT_KEY_EOL = 264,
    TWT_KEY_EOS = 265,
    TWT_KEY_F0 = 266,
    TWT_KEY_F1 = 267,
    TWT_KEY_F10 = 268,
    TWT_KEY_F2 = 269,
    TWT_KEY_F3 = 270,
    TWT_KEY_F4 = 271,
    TWT_KEY_F5 = 272,
    TWT_KEY_F6 = 273,
    TWT_KEY_F7 = 274,
    TWT_KEY_F8 = 275,
    TWT_KEY_F9 = 276,
    TWT_KEY_HOME = 277,
    TWT_KEY_IC = 278,
    TWT_KEY_IL = 279,
    TWT_KEY_LEFT = 280,
    TWT_KEY_LL = 281,
    TWT_KEY_NPAGE = 282,
    TWT_KEY_PPAGE = 283,
    TWT_KEY_RIGHT = 284,
    TWT_KEY_SF = 285,
    TWT_KEY_SR = 286,
    TWT_KEY_STAB = 287,
    TWT_KEY_UP = 288,
    TWT_PKEY_KEY = 289,
    TWT_PKEY_LOCAL = 290,
    TWT_PKEY_XMIT = 291,
    TWT_KEY_A1 = 292,
    TWT_KEY_A3 = 293,
    TWT_KEY_B2 = 294,
    TWT_KEY_C1 = 295,
    TWT_KEY_C3 = 296,
    TWT_KEY_BTAB = 297,
    TWT_KEY_BEG = 298,
    TWT_KEY_CANCEL = 299,
    TWT_KEY_CLOSE = 300,
    TWT_KEY_COMMAND = 301,
    TWT_KEY_COPY = 302,
    TWT_KEY_CREATE = 303,
    TWT_KEY_END = 304,
    TWT_KEY_ENTER = 305,
    TWT_KEY_EXIT = 306,
    TWT_KEY_FIND = 307,
    TWT_KEY_HELP = 308,
    TWT_KEY_MARK = 309,
    TWT_KEY_MESSAGE = 310,
    TWT_KEY_MOVE = 311,
    TWT_KEY_NEXT = 312,
    TWT_KEY_OPEN = 313,
    TWT_KEY_OPTIONS = 314,
    TWT_KEY_PREVIOUS = 315,
    TWT_KEY_PRINT = 316,
    TWT_KEY_REDO = 317,
    TWT_KEY_REFERENCE = 318,
    TWT_KEY_REFRESH = 319,
    TWT_KEY_REPLACE = 320,
    TWT_KEY_RESTART = 321,
    TWT_KEY_RESUME = 322,
    TWT_KEY_SAVE = 323,
    TWT_KEY_SUSPEND = 324,
    TWT_KEY_UNDO = 325,
    TWT_KEY_SBEG = 326,
    TWT_KEY_SCANCEL = 327,
    TWT_KEY_SCOMMAND = 328,
    TWT_KEY_SCOPY = 329,
    TWT_KEY_SCREATE = 330,
    TWT_KEY_SDC = 331,
    TWT_KEY_SDL = 332,
    TWT_KEY_SELECT = 333,
    TWT_KEY_SEND = 334,
    TWT_KEY_SEOL = 335,
    TWT_KEY_SEXIT = 336,
    TWT_KEY_SFIND = 337,
    TWT_KEY_SHELP = 338,
    TWT_KEY_SHOME = 339,
    TWT_KEY_SIC = 340,
    TWT_KEY_SLEFT = 341,
    TWT_KEY_SMESSAGE = 342,
    TWT_KEY_SMOVE = 343,
    TWT_KEY_SNEXT = 344,
    TWT_KEY_SOPTIONS = 345,
    TWT_KEY_SPREVIOUS = 346,
    TWT_KEY_SPRINT = 347,
    TWT_KEY_SREDO = 348,
    TWT_KEY_SREPLACE = 349,
    TWT_KEY_SRIGHT = 350,
    TWT_KEY_SRSUME = 351,
    TWT_KEY_SSAVE = 352,
    TWT_KEY_SSUSPEND = 353,
    TWT_KEY_SUNDO = 354,
    TWT_KEY_F11 = 355,
    TWT_KEY_F12 = 356,
    TWT_KEY_F13 = 357,
    TWT_KEY_F14 = 358,
    TWT_KEY_F15 = 359,
    TWT_KEY_F16 = 360,
    TWT_KEY_F17 = 361,
    TWT_KEY_F18 = 362,
    TWT_KEY_F19 = 363,
    TWT_KEY_F20 = 364,
    TWT_KEY_F21 = 365,
    TWT_KEY_F22 = 366,
    TWT_KEY_F23 = 367,
    TWT_KEY_F24 = 368,
    TWT_KEY_F25 = 369,
    TWT_KEY_F26 = 370,
    TWT_KEY_F27 = 371,
    TWT_KEY_F28 = 372,
    TWT_KEY_F29 = 373,
    TWT_KEY_F30 = 374,
    TWT_KEY_F31 = 375,
    TWT_KEY_F32 = 376,
    TWT_KEY_F33 = 377,
    TWT_KEY_F34 = 378,
    TWT_KEY_F35 = 379,
    TWT_KEY_F36 = 380,
    TWT_KEY_F37 = 381,
    TWT_KEY_F38 = 382,
    TWT_KEY_F39 = 383,
    TWT_KEY_F40 = 384,
    TWT_KEY_F41 = 385,
    TWT_KEY_F42 = 386,
    TWT_KEY_F43 = 387,
    TWT_KEY_F44 = 388,
    TWT_KEY_F45 = 389,
    TWT_KEY_F46 = 390,
    TWT_KEY_F47 = 391,
    TWT_KEY_F48 = 392,
    TWT_KEY_F49 = 393,
    TWT_KEY_F50 = 394,
    TWT_KEY_F51 = 395,
    TWT_KEY_F52 = 396,
    TWT_KEY_F53 = 397,
    TWT_KEY_F54 = 398,
    TWT_KEY_F55 = 399,
    TWT_KEY_F56 = 400,
    TWT_KEY_F57 = 401,
    TWT_KEY_F58 = 402,
    TWT_KEY_F59 = 403,
    TWT_KEY_F60 = 404,
    TWT_KEY_F61 = 405,
    TWT_KEY_F62 = 406,
    TWT_KEY_F63 = 407,
    TWT_KEY_MOUSE = 408    /* Currently an official terminfo cap */
}   twt_keyseq_t;

/* List of windows linked to this terminal */
/* Used for redraw following xterm resize signal, etc. */

typedef struct tww_win   tww_win_t;
typedef struct tww_winlist  tww_winlist_t;
struct tww_winlist
{
    tww_win_t       *win;
    int         parent_line;
    int         parent_col;
    tww_winlist_t   *next;
};

#define TWT_MAX_EVENT_STACK 20

/* Don't change these without updating the twt_term_t structure! */
#define TWT_MAX_BOOLEANS    37
#define TWT_MAX_NUMBERS     33
#define TWT_MAX_STRINGS     392

/**************************************/
/* Terminal structure for t functions */

typedef struct
{
    /* Basic terminal characteristics */
    char    term_type[TWT_TERM_NAME_MAX+1]; /* vt100, ansi, vp3ap, etc. */
    char    buff[TWT_BUFF_SIZE];
    char    mouse_pipe[L_tmpnam+1];
    FILE    *fpin,*fpout,*fperr;
    mouse_t mouse;
    int     scaled_mouse_line;
    int     scaled_mouse_col;
    int     mouse_x_scale;
    int     mouse_y_scale;
    int     mouse_pointer_visible;
    int     button_status;
    int     mouse_pid;          /* PID of server process */
    int     windowid;           /* xterm window ID */
    int     use_delays;
    int     use_alt_charset;
    int     event_mask;
    int     event_stack[TWT_MAX_EVENT_STACK];
    int     event_top;
    twt_sequ_t  *keymap;
    int     max_keys;
    unsigned short       acs_map[256];
    tww_winlist_t   *winlist_head, *winlist_tail;

    /* Terminal settings */
    struct termios  tty_mode,startup_tty_mode;
    twc_mode_list_t          *mode_stack;

    /* Screen image and control */
    twi_image_t     image;

    /* border characters */
    int     ul,up,ur,ri,lr,lo,ll,le;
    
    /* Terminfo capabilities */
    /* Don't add or delete fields below without updating the constants above! */
    twc_boolean auto_left_margin;
    twc_boolean auto_right_margin;
    twc_boolean no_esc_ctlc;
    twc_boolean ceol_standout_glitch;
    twc_boolean eat_newline_glitch;
    twc_boolean erase_overstrike;
    twc_boolean generic_type;
    twc_boolean hard_copy;
    twc_boolean has_meta_key;
    twc_boolean has_status_line;
    twc_boolean insert_null_glitch;
    twc_boolean memory_above;
    twc_boolean memory_below;
    twc_boolean move_insert_mode;
    twc_boolean move_standout_mode;
    twc_boolean over_strike;
    twc_boolean status_line_esc_ok;
    twc_boolean dest_tabs_magic_smso;
    twc_boolean tilde_glitch;
    twc_boolean transparent_underline;
    twc_boolean xon_xoff;
    twc_boolean needs_xon_xoff;
    twc_boolean prtr_silent;
    twc_boolean hard_cursor;
    twc_boolean non_rev_rmcup;
    twc_boolean no_pad_char;
    twc_boolean non_dest_scroll_region;
    twc_boolean can_change;
    twc_boolean back_color_erase;
    twc_boolean hue_lightness_saturation;
    twc_boolean col_addr_glitch;
    twc_boolean cr_cancels_micro_mode;
    twc_boolean has_print_wheel;
    twc_boolean row_addr_glitch;
    twc_boolean semi_auto_right_margin;
    twc_boolean cpi_changes_res;
    twc_boolean lpi_changes_res;
    int     columns;
    int     init_tabs;
    int     lines;
    int     lines_of_memory;
    int     magic_cookie_glitch;
    int     padding_baud_rate;
    int     virtual_terminal;
    int     width_status_line;
    int     num_labels;
    int     label_height;
    int     label_width;
    int     max_attributes;
    int     maximum_windows;
    int     max_colors;
    int     max_pairs;
    int     no_color_video;
    int     buffer_capacity;
    int     dot_vert_spacing;
    int     dot_horz_spacing;
    int     max_micro_address;
    int     max_micro_jump;
    int     micro_char_size;
    int     micro_line_size;
    int     number_of_pins;
    int     output_res_char;
    int     output_res_line;
    int     output_res_horz;
    int     output_res_vert;
    int     print_rate;
    int     wide_char_size;
    int     buttons;
    int     bit_image_entwining;
    int     bit_image_type;
#if 0
    /* Twin extensions */
    int     mouse_protocol;
#endif

    char    *back_tab;
    char    *bell;
    char    *carriage_return;
    char    *change_scroll_region;
    char    *clear_all_tabs;
    char    *clear_screen;
    char    *clr_eol;
    char    *clr_eos;
    char    *column_address;
    char    *command_character;
    char    *cursor_address;
    char    *cursor_down;
    char    *cursor_home;
    char    *cursor_invisible;
    char    *cursor_left;
    char    *cursor_mem_address;
    char    *cursor_normal;
    char    *cursor_right;
    char    *cursor_to_ll;
    char    *cursor_up;
    char    *cursor_visible;
    char    *delete_character;
    char    *delete_line;
    char    *dis_status_line;
    char    *down_half_line;
    char    *enter_alt_charset_mode;
    char    *enter_blink_mode;
    char    *enter_bold_mode;
    char    *enter_ca_mode;
    char    *enter_delete_mode;
    char    *enter_dim_mode;
    char    *enter_insert_mode;
    char    *enter_secure_mode;
    char    *enter_protected_mode;
    char    *enter_reverse_mode;
    char    *enter_standout_mode;
    char    *enter_underline_mode;
    char    *erase_chars;
    char    *exit_alt_charset_mode;
    char    *exit_attribute_mode;
    char    *exit_ca_mode;
    char    *exit_delete_mode;
    char    *exit_insert_mode;
    char    *exit_standout_mode;
    char    *exit_underline_mode;
    char    *flash_screen;
    char    *form_feed;
    char    *from_status_line;
    char    *init_1string;
    char    *init_2string;
    char    *init_3string;
    char    *init_file;
    char    *insert_character;
    char    *insert_line;
    char    *insert_padding;
    char    *key_backspace;
    char    *key_catab;
    char    *key_clear;
    char    *key_ctab;
    char    *key_dc;
    char    *key_dl;
    char    *key_down;
    char    *key_eic;
    char    *key_eol;
    char    *key_eos;
    char    *key_f0;
    char    *key_f1;
    char    *key_f10;
    char    *key_f2;
    char    *key_f3;
    char    *key_f4;
    char    *key_f5;
    char    *key_f6;
    char    *key_f7;
    char    *key_f8;
    char    *key_f9;
    char    *key_home;
    char    *key_ic;
    char    *key_il;
    char    *key_left;
    char    *key_ll;
    char    *key_npage;
    char    *key_ppage;
    char    *key_right;
    char    *key_sf;
    char    *key_sr;
    char    *key_stab;
    char    *key_up;
    char    *keypad_local;
    char    *keypad_xmit;
    char    *lab_f0;
    char    *lab_f1;
    char    *lab_f10;
    char    *lab_f2;
    char    *lab_f3;
    char    *lab_f4;
    char    *lab_f5;
    char    *lab_f6;
    char    *lab_f7;
    char    *lab_f8;
    char    *lab_f9;
    char    *meta_off;
    char    *meta_on;
    char    *newline;
    char    *pad_char;
    char    *parm_dch;
    char    *parm_delete_line;
    char    *parm_down_cursor;
    char    *parm_ich;
    char    *parm_index;
    char    *parm_insert_line;
    char    *parm_left_cursor;
    char    *parm_right_cursor;
    char    *parm_rindex;
    char    *parm_up_cursor;
    char    *pkey_key;
    char    *pkey_local;
    char    *pkey_xmit;
    char    *print_screen;
    char    *prtr_off;
    char    *prtr_on;
    char    *repeat_char;
    char    *reset_1string;
    char    *reset_2string;
    char    *reset_3string;
    char    *reset_file;
    char    *restore_cursor;
    char    *row_address;
    char    *save_cursor;
    char    *scroll_forward;
    char    *scroll_reverse;
    char    *set_attributes;
    char    *set_tab;
    char    *set_window;
    char    *tab;
    char    *to_status_line;
    char    *underline_char;
    char    *up_half_line;
    char    *init_prog;
    char    *key_a1;
    char    *key_a3;
    char    *key_b2;
    char    *key_c1;
    char    *key_c3;
    char    *prtr_non;
    char    *char_padding;
    char    *acs_chars;
    char    *plab_norm;
    char    *key_btab;
    char    *enter_xon_mode;
    char    *exit_xon_mode;
    char    *enter_am_mode;
    char    *exit_am_mode;
    char    *xon_character;
    char    *xoff_character;
    char    *ena_acs;
    char    *label_on;
    char    *label_off;
    char    *key_beg;
    char    *key_cancel;
    char    *key_close;
    char    *key_command;
    char    *key_copy;
    char    *key_create;
    char    *key_end;
    char    *key_enter;
    char    *key_exit;
    char    *key_find;
    char    *key_help;
    char    *key_mark;
    char    *key_message;
    char    *key_move;
    char    *key_next;
    char    *key_open;
    char    *key_options;
    char    *key_previous;
    char    *key_print;
    char    *key_redo;
    char    *key_reference;
    char    *key_refresh;
    char    *key_replace;
    char    *key_restart;
    char    *key_resume;
    char    *key_save;
    char    *key_suspend;
    char    *key_undo;
    char    *key_sbeg;
    char    *key_scancel;
    char    *key_scommand;
    char    *key_scopy;
    char    *key_screate;
    char    *key_sdc;
    char    *key_sdl;
    char    *key_select;
    char    *key_send;
    char    *key_seol;
    char    *key_sexit;
    char    *key_sfind;
    char    *key_shelp;
    char    *key_shome;
    char    *key_sic;
    char    *key_sleft;
    char    *key_smessage;
    char    *key_smove;
    char    *key_snext;
    char    *key_soptions;
    char    *key_sprevious;
    char    *key_sprint;
    char    *key_sredo;
    char    *key_sreplace;
    char    *key_sright;
    char    *key_srsume;
    char    *key_ssave;
    char    *key_ssuspend;
    char    *key_sundo;
    char    *req_for_input;
    char    *key_f11;
    char    *key_f12;
    char    *key_f13;
    char    *key_f14;
    char    *key_f15;
    char    *key_f16;
    char    *key_f17;
    char    *key_f18;
    char    *key_f19;
    char    *key_f20;
    char    *key_f21;
    char    *key_f22;
    char    *key_f23;
    char    *key_f24;
    char    *key_f25;
    char    *key_f26;
    char    *key_f27;
    char    *key_f28;
    char    *key_f29;
    char    *key_f30;
    char    *key_f31;
    char    *key_f32;
    char    *key_f33;
    char    *key_f34;
    char    *key_f35;
    char    *key_f36;
    char    *key_f37;
    char    *key_f38;
    char    *key_f39;
    char    *key_f40;
    char    *key_f41;
    char    *key_f42;
    char    *key_f43;
    char    *key_f44;
    char    *key_f45;
    char    *key_f46;
    char    *key_f47;
    char    *key_f48;
    char    *key_f49;
    char    *key_f50;
    char    *key_f51;
    char    *key_f52;
    char    *key_f53;
    char    *key_f54;
    char    *key_f55;
    char    *key_f56;
    char    *key_f57;
    char    *key_f58;
    char    *key_f59;
    char    *key_f60;
    char    *key_f61;
    char    *key_f62;
    char    *key_f63;
    char    *clr_bol;
    char    *clear_margins;
    char    *set_left_margin;
    char    *set_right_margin;
    char    *label_format;
    char    *set_clock;
    char    *display_clock;
    char    *remove_clock;
    char    *create_window;
    char    *goto_window;
    char    *hangup;
    char    *dial_phone;
    char    *quick_dial;
    char    *tone;
    char    *pulse;
    char    *flash_hook;
    char    *fixed_pause;
    char    *wait_tone;
    char    *user0;
    char    *user1;
    char    *user2;
    char    *user3;
    char    *user4;
    char    *user5;
    char    *user6;
    char    *user7;
    char    *user8;
    char    *user9;
    char    *orig_pair;
    char    *orig_colors;
    char    *initialize_color;
    char    *initialize_pair;
    char    *set_color_pair;
    char    *set_foreground;
    char    *set_background;
    char    *change_char_pitch;
    char    *change_line_pitch;
    char    *change_res_horz;
    char    *change_res_vert;
    char    *define_char;
    char    *enter_doublewide_mode;
    char    *enter_draft_quality;
    char    *enter_italics_mode;
    char    *enter_leftward_mode;
    char    *enter_micro_mode;
    char    *enter_nr_letter_quality;
    char    *enter_normal_quality;
    char    *enter_shadow_mode;
    char    *enter_subscript_mode;
    char    *enter_superscript_mode;
    char    *enter_upward_mode;
    char    *exit_doublewide_mode;
    char    *exit_italics_mode;
    char    *exit_leftward_mode;
    char    *exit_micro_mode;
    char    *exit_shadow_mode;
    char    *exit_subscript_mode;
    char    *exit_superscript_mode;
    char    *exit_upward_mode;
    char    *micro_column_address;
    char    *micro_down;
    char    *micro_left;
    char    *micro_right;
    char    *micro_row_address;
    char    *micro_up;
    char    *order_of_pins;
    char    *parm_down_micro;
    char    *parm_left_micro;
    char    *parm_right_micro;
    char    *parm_up_micro;
    char    *select_char_set;
    char    *set_bottom_margin;
    char    *set_bottom_margin_parm;
    char    *set_left_margin_parm;
    char    *set_right_margin_parm;
    char    *set_top_margin;
    char    *set_top_margin_parm;
    char    *start_bit_image;
    char    *start_char_set_def;
    char    *stop_bit_image;
    char    *stop_char_set_def;
    char    *subscript_characters;
    char    *superscript_characters;
    char    *these_cause_cr;
    char    *zero_motion;
    char    *char_set_names;
    char    *key_mouse;
    char    *mouse_info;
    char    *req_mouse_pos;
    char    *get_mouse;
    char    *set_a_foreground;
    char    *set_a_background;
    char    *pkey_plab;
    char    *device_type;
    char    *code_set_init;
    char    *set0_des_seq;
    char    *set1_des_seq;
    char    *set2_des_seq;
    char    *set3_des_seq;
    char    *set_lr_margin;
    char    *set_tb_margin;
    char    *bit_image_repeat;
    char    *bit_image_newline;
    char    *bit_image_carriage_return;
    char    *color_names;
    char    *define_bit_image_region;
    char    *end_bit_image_region;
    char    *set_color_band;
    char    *set_page_length;
    char    *display_pc_char;
    char    *enter_pc_charset_mode;
    char    *exit_pc_charset_mode;
    char    *enter_scancode_mode;
    char    *exit_scancode_mode;
    char    *pc_term_options;
    char    *scancode_escape;
    char    *alt_scancode_esc;
    char    *enter_horizontal_hl_mode;
    char    *enter_left_hl_mode;
    char    *enter_low_hl_mode;
    char    *enter_right_hl_mode;
    char    *enter_top_hl_mode;
    char    *enter_vertical_hl_mode;

    /* Twin extensions */
#if 0
    char    *enter_button_press_mode;   /* xterm X10 compat mode */
    char    *enter_button_event_mode;   /* vt200 mode */
    char    *enter_button_track_mode;   /* vt200 highlighting mode */
    char    *enter_button_motion_mode;  /* xterm button motion extensions */
    char    *exit_mouse_mode;           /* Turn off muose reporting */
#endif
}   twt_term_t;

/********************************
 * Terminfo macros 
 ********************************/
 
#define TWT_TTY_IFLAG_ON(t,m)       ((t)->tty_mode.c_iflag & (m))
#define TWT_TTY_OFLAG_ON(t,m)       ((t)->tty_mode.c_oflag & (m))
#define TWT_TTY_LFLAG_ON(t,m)       ((t)->tty_mode.c_lflag & (m))
#define TWT_STARTUP_TTY_IFLAG(t)   ((t)->startup_tty_mode.c_iflag)
#define TWT_STARTUP_TTY_OFLAG(t)   ((t)->startup_tty_mode.c_oflag)
#define TWT_STARTUP_TTY_LFLAG(t)   ((t)->startup_tty_mode.c_lflag)

#define TWT_CAN_CLEAR_TO_EOL(t)    ((t)->clr_eol != NULL)
#define TWT_INSERT_MODE_ON(t)      TWI_INSERT_MODE_ON(&(t)->image)

#define TWT_LINES(t)               ((t)->lines)
#define TWT_COLS(t)                ((t)->columns)
#define TWT_CUR_LINE(t)            TWI_CUR_LINE(&(t)->image)
#define TWT_CUR_COL(t)             TWI_CUR_COL(&(t)->image)
#define TWT_FIND_CURSOR(t,l,c)     TWI_FIND_CURSOR(&(t)->image,l,c)

#define TWT_ADDC(t,line,col,c)     TWI_ADDC(&(t)->image,line,col,c)
#define TWT_CHAR(t,line,col)       TWI_CHAR(&(t)->image,line,col)
#define TWT_ATTR(t,line,col)       TWI_ATTR(&(t)->image,line,col)
#define TWT_MODES(t,line,col)      TWI_MODES(&(t)->image,line,col)
#define TWT_FOREGROUND(t,line,col) TWI_FOREGROUND(&(t)->image,line,col)
#define TWT_BACKGROUND(t,line,col) TWI_BACKGROUND(&(t)->image,line,col)

#define TWT_CUR_FOREGROUND(t)      TWI_CUR_FOREGROUND(&(t)->image)
#define TWT_CUR_BACKGROUND(t)      TWI_CUR_BACKGROUND(&(t)->image)
#define TWT_CUR_MODES(t)           TWI_CUR_MODES(&(t)->image)
#define TWT_CUR_ATTR(t)            TWI_CUR_ATTR(&(t)->image)

#define TWT_SCROLL_TOP(t)          TWI_SCROLL_TOP(&(t)->image)
#define TWT_SCROLL_BOTTOM(t)       TWI_SCROLL_BOTTOM(&(t)->image)
#define TWT_AUTO_SCROLL(t)         TWI_AUTO_SCROLL(&(t)->image)
#define TWT_SET_AUTO_SCROLL(t)     TWI_SET_AUTO_SCROLL(&(t)->image)
#define TWT_UNSET_AUTO_SCROLL(t)   TWI_UNSET_AUTO_SCROLL(&(t)->image)

/* Replace twt_set_modes with individual macros */
#define TWT_CURSOR_INVISIBLE(t)\
	if ( (t)->cursor_invisible != NULL )\
	    twt_raw_print((t),(t)->cursor_invisible);\
	else\
	    twt_move_to((t), TWT_LINES((t))-1,TWT_COLS((t))-1);

#define TWT_CURSOR_NORMAL(t)\
	  if ( (t)->cursor_normal != NULL )\
		twt_raw_print((t),(t)->cursor_normal)

#define TWT_CURSOR_VERY_VISIBLE(t)\
	  if ( (t)->cursor_visible != NULL )\
		twt_raw_print((t),(t)->cursor_visible)

#define TWT_REDRAW_SCREEN(t)       twt_redraw_region(t,0,0,TWT_LINES(t)-1,TWT_COLS(t)-1)
#define TWT_FLUSH_OUT(t)           fflush((t)->fpout)

/* Capability tests */
#define TWT_CAN_CHANGE_COLORS(t)   (t)->can_change
#define TWT_HAS_ACS(t)             ((t)->acs_chars != NULL)
#define TWT_HAS_DIM_MODE(t)        ((t)->enter_dim_mode != NULL)
#define TWT_HAS_BOLD_MODE(t)       ((t)->enter_bold_mode != NULL)
#define TWT_HAS_UNDERLINE_MODE(t)  ((t)->enter_underline_mode != NULL)
#define TWT_HAS_REVERSE_MODE(t)    ((t)->enter_reverse_mode != NULL)
#define TWT_HAS_STANDOUT_MODE(t)   ((t)->enter_standout_mode != NULL)
#define TWT_HAS_BRIGHT_MODE(t)     TWT_HAS_BOLD_MODE(t)
#define TWT_HAS_HALFBRIGHT_MODE(t) TWT_HAS_DIM_MODE(t)

#define TWT_MAX_COLORS(t)          (t)->max_colors
#define TWT_COLOR_TERM(t)          ((t)->max_colors > 2)
#define TWT_NO_COLOR_VIDEO(t,m)    ( ((t)->no_color_video != -1) &&\
				  ((t)->no_color_video & (m)) )
#define TWT_NCV(t,m)               ((t)->no_color_video & (m))

#define TWT_USE_DELAYS(t)           ((t)->use_delays = 1)
#define TWT_DONT_USE_DELAYS(t)      ((t)->use_delays = 0)

#define TWT_HAS_TERMINFO_MOUSE(t)  (((t)->get_mouse != NULL) || ((t)->key_mouse != NULL))
#define TWT_HAS_MOUSE(t)           (((t)->buttons > 0) || TWT_HAS_TERMINFO_MOUSE(t))
#define TWT_MOUSE_LINE(t)          ((t)->scaled_mouse_line / (t)->mouse_y_scale)
#define TWT_MOUSE_COL(t)           ((t)->scaled_mouse_col / (t)->mouse_x_scale)
#define TWT_MOUSE_POINTER_INVISIBLE(t)\
				((t)->mouse_pointer_visible = TWC_FALSE)
#define TWT_MOUSE_POINTER_VISIBLE(t)\
				((t)->mouse_pointer_visible = TWC_TRUE)
#define TWT_RESET_MOUSE(t)         (t)->button_down =\
				(t)->scaled_mouse_line =\
				(t)->scaled_mouse_col = 0;\
				TWT_MOUSE_POINTER_VISIBLE(t)
#define TWT_RESET_TERM(t)          if ((t)->reset_1string != NULL)\
				    twt_raw_print((t),(t)->reset_1string)
#define TWT_ENABLE_ACS(t)          if ((t)->ena_acs != NULL)\
				    twt_raw_print((t),(t)->ena_acs)

/* Terminal event handling */
#define TWT_EVENT_MASK(t)          ((t)->event_mask)
#define TWT_SELECT_INPUT(t,m)      ((t)->event_mask = (m))
#define TWT_SEND_EVENT(t,m)        ((t)->event_mask |= (m))
#define TWT_IGNORE_EVENT(t,m)      ((t)->event_mask &= ~(m))

#include "twintk-terminal-protos.h"

#ifdef  __cplusplus
}
#endif

#endif  // _TWINTK_TERM_H
