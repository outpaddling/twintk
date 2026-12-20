#ifndef _DIRECT_H_
#define _DIRECT_H_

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

#include "twintk_image.h"    /* Includes term.h and termios.h */
#include "twintk_mouse.h"

enum { TW_C_IFLAG, TW_C_OFLAG, TW_C_CFLAG, TW_C_LFLAG, TW_C_LINE };

/*****************/
/* General stuff */

#define TW_TERMINFO_DIR    "share/twintk/terminfo"

#define TW_STACK_SIZE       40

#define TW_NPUSH(x)    if (stack_index < TW_STACK_SIZE)\
			stack[stack_index++].num = (x);

#define TW_NPOP()  ((stack_index > 0) ? stack[--stack_index].num : 0)
#define TW_SPOP()  ((stack_index > 0) ? stack[--stack_index].str : (char *) 0)

typedef union
{
	int         num;
	char        *str;
}       tw_stack_frame_t;

#ifndef TW_MAX
#define TW_MAX(a,b)    ((a) > (b) ? (a) : (b))
#endif

#ifndef TW_ABS
#define TW_ABS(a)      ((a) > 0 ? (a) : -(a))
#endif

#ifndef TW_CEIL
#define TW_CEIL(x) (int)((x)+1.0)
#endif

/* Control chars that are modified on output in OPOST mode */
#define TW_EOT '\004'
#define TW_TAB '\t'
#define TW_NL  '\n'
#define TW_DLE '\020'
#define TW_ESC '\033'

/******************/
/* Terminfo stuff */

#define TW_ENV             NULL

#define TW_TBUFF_SIZE      4096
#define TW_MAX_TERM_NAME   40

#define TW_TERM_MAGIC      0432
#define TW_NAME_SIZE       128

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

#define TW_SWAP(x)     ( (x<<8) | ((unsigned short)x >> 8 ))
#define TW_ODD(x)      ( (x) % 2 )

/***************************************/
/* Portable alternate character macros */

#define TW_ACS_MISSING         0x100   /* Bit 8 is flag for missing ACS codes */

#define TW_ACS_ULCORNER(term) ((term)->acs_map['l'])  /* upper left corner */
#define TW_ACS_LLCORNER(term) ((term)->acs_map['m'])  /* lower left corner */
#define TW_ACS_URCORNER(term) ((term)->acs_map['k'])  /* upper right corner */
#define TW_ACS_LRCORNER(term) ((term)->acs_map['j'])  /* lower right corner */
#define TW_ACS_RTEE(term)     ((term)->acs_map['u'])  /* right tee */
#define TW_ACS_LTEE(term)     ((term)->acs_map['t'])  /* left tee */
#define TW_ACS_BTEE(term)     ((term)->acs_map['v'])  /* bottom tee */
#define TW_ACS_TTEE(term)     ((term)->acs_map['w'])  /* top tee */
#define TW_ACS_HLINE(term)    ((term)->acs_map['q'])  /* horizontal line */
#define TW_ACS_VLINE(term)    ((term)->acs_map['x'])  /* vertical line */
#define TW_ACS_PLUS(term)     ((term)->acs_map['n'])  /* plus */
#define TW_ACS_S1(term)       ((term)->acs_map['o'])  /* scan line 1 */
#define TW_ACS_S9(term)       ((term)->acs_map['s'])  /* scan line 9 */
#define TW_ACS_DIAMOND(term)  ((term)->acs_map['`'])  /* diamond */
#define TW_ACS_CKBOARD(term)  ((term)->acs_map['a'])  /* checker board (stipple) */
#define TW_ACS_DEGREE(term)   ((term)->acs_map['f'])  /* degree symbol */
#define TW_ACS_PLMINUS(term)  ((term)->acs_map['g'])  /* plus/minus */
#define TW_ACS_BULLET(term)   ((term)->acs_map['~'])  /* bullet */
#define TW_ACS_LARROW(term)   ((term)->acs_map[','])  /* arrow pointing left */
#define TW_ACS_RARROW(term)   ((term)->acs_map['+'])  /* arrow pointing right */
#define TW_ACS_DARROW(term)   ((term)->acs_map['.'])  /* arrow pointing down */
#define TW_ACS_UARROW(term)   ((term)->acs_map['-'])  /* arrow pointing up */
#define TW_ACS_BOARD(term)    ((term)->acs_map['h'])  /* board of squares */
#define TW_ACS_LANTERN(term)  ((term)->acs_map['i'])  /* lantern symbol */
#define TW_ACS_BLOCK(term)    ((term)->acs_map['0'])  /* solid square block */


/******************************/
/* Sequences for keys, screen */

#define TW_SEQ_LEN         64      /* Sequence strings are strduped(), so this
				   can be way bigger than necessary */
#define TW_INITIAL_KEYS    256     /* Start count for term->max_keys */
#define TW_MORE_KEYS       32      /* Increment for expanding term->max_keys */
#define TW_UNDEFINED_KEY   -2
#define TW_SEQ_TOO_LONG    -3

/* tw_st_add_seq() errors */
#define TW_SEQ_TABLE_FULL  -1
#define TW_NULL_SEQ_STR    -2
#define TW_SEQ_COLLISION   -3

/* DEC vt200/xterm mouse stuff */
#define TW_X10_MOUSE           9
#define TW_NORMAL_MOUSE        1000
#define TW_HIGHLIGHT_MOUSE     1001
#define TW_CELL_MOTION_MOUSE   1002
#define TW_ALL_MOTION_MOUSE    1003

/* tw_init_term flags */
#define MOUSE_ON    0x0001

#define TW_TERMINFO_MOUSE_ON(t,m) /* DECSET with parm */\
    {\
	if ( (t)->get_mouse != NULL )\
	{\
	    tw_traw_print(t,tw_tparm((t)->get_mouse,m);\
	}\
    }

#define TW_TERMINFO_MOUSE_OFF(t)\
    if ( (t)->get_mouse != NULL )\
	tw_traw_print(t,"\033[?1000l")  /* DECRST with parm 1000  */

#define TW_GET_TERMINFO_MOUSE_POS(t,row,col)\
	    col = tw_tgetc(t) - 33,\
	    row = tw_tgetc(t) - 33

/* Sequence table entries */
typedef struct
{   
    int     value;
    char    *string;
}   tw_sequ_t;

/* Event values */
#define TW_KEY_PRESS       0X0001
#define TW_KEY_RELEASE     0X0002

#define TW_BUTTON1_PRESS   0X0004
#define TW_BUTTON2_PRESS   0X0008
#define TW_BUTTON3_PRESS   0X0010
#define TW_BUTTON_PRESS    (TW_BUTTON1_PRESS|TW_BUTTON2_PRESS|TW_BUTTON3_PRESS)

/* Button release x should be (button press x) << 3 for tw_tgetevent */
#define TW_BUTTON1_RELEASE 0X0020
#define TW_BUTTON2_RELEASE 0X0040
#define TW_BUTTON3_RELEASE 0X0080
#define TW_BUTTON_RELEASE  (TW_BUTTON1_RELEASE|TW_BUTTON2_RELEASE|TW_BUTTON3_RELEASE)

#define TW_MOTION          0X0100
#define TW_BUTTON1_MOTION  (TW_BUTTON1_PRESS|TW_MOTION)
#define TW_BUTTON2_MOTION  (TW_BUTTON2_PRESS|TW_MOTION)
#define TW_BUTTON3_MOTION  (TW_BUTTON3_PRESS|TW_MOTION)
#define TW_BUTTON_MOTION   (TW_BUTTON_PRESS|TW_MOTION)

/* button_status values */
#define TW_BUTTON_DOWN     0
#define TW_BUTTON_UP       1
#define TW_BUTTON_UNKNOWN  -1

typedef int tw_event_category_t;

typedef struct
{
    tw_event_category_t  type;
    int         repeat;
    short       value;
    char        mouse_line;
    char        mouse_col;
    char        seq[TW_SEQ_LEN+1];
}   tw_event_t;

#define TW_EVENT_INIT  {0,-1,0,0,0,""}

typedef enum
{
    TW_KEY_BACKSPACE = 256,
    TW_KEY_CATAB = 257,
    TW_KEY_CLEAR = 258,
    TW_KEY_CTAB = 259,
    TW_KEY_DC = 260,
    TW_KEY_DL = 261,
    TW_KEY_DOWN = 262,
    TW_KEY_EIC = 263,
    TW_KEY_EOL = 264,
    TW_KEY_EOS = 265,
    TW_KEY_F0 = 266,
    TW_KEY_F1 = 267,
    TW_KEY_F10 = 268,
    TW_KEY_F2 = 269,
    TW_KEY_F3 = 270,
    TW_KEY_F4 = 271,
    TW_KEY_F5 = 272,
    TW_KEY_F6 = 273,
    TW_KEY_F7 = 274,
    TW_KEY_F8 = 275,
    TW_KEY_F9 = 276,
    TW_KEY_HOME = 277,
    TW_KEY_IC = 278,
    TW_KEY_IL = 279,
    TW_KEY_LEFT = 280,
    TW_KEY_LL = 281,
    TW_KEY_NPAGE = 282,
    TW_KEY_PPAGE = 283,
    TW_KEY_RIGHT = 284,
    TW_KEY_SF = 285,
    TW_KEY_SR = 286,
    TW_KEY_STAB = 287,
    TW_KEY_UP = 288,
    TW_PKEY_KEY = 289,
    TW_PKEY_LOCAL = 290,
    TW_PKEY_XMIT = 291,
    TW_KEY_A1 = 292,
    TW_KEY_A3 = 293,
    TW_KEY_B2 = 294,
    TW_KEY_C1 = 295,
    TW_KEY_C3 = 296,
    TW_KEY_BTAB = 297,
    TW_KEY_BEG = 298,
    TW_KEY_CANCEL = 299,
    TW_KEY_CLOSE = 300,
    TW_KEY_COMMAND = 301,
    TW_KEY_COPY = 302,
    TW_KEY_CREATE = 303,
    TW_KEY_END = 304,
    TW_KEY_ENTER = 305,
    TW_KEY_EXIT = 306,
    TW_KEY_FIND = 307,
    TW_KEY_HELP = 308,
    TW_KEY_MARK = 309,
    TW_KEY_MESSAGE = 310,
    TW_KEY_MOVE = 311,
    TW_KEY_NEXT = 312,
    TW_KEY_OPEN = 313,
    TW_KEY_OPTIONS = 314,
    TW_KEY_PREVIOUS = 315,
    TW_KEY_PRINT = 316,
    TW_KEY_REDO = 317,
    TW_KEY_REFERENCE = 318,
    TW_KEY_REFRESH = 319,
    TW_KEY_REPLACE = 320,
    TW_KEY_RESTART = 321,
    TW_KEY_RESUME = 322,
    TW_KEY_SAVE = 323,
    TW_KEY_SUSPEND = 324,
    TW_KEY_UNDO = 325,
    TW_KEY_SBEG = 326,
    TW_KEY_SCANCEL = 327,
    TW_KEY_SCOMMAND = 328,
    TW_KEY_SCOPY = 329,
    TW_KEY_SCREATE = 330,
    TW_KEY_SDC = 331,
    TW_KEY_SDL = 332,
    TW_KEY_SELECT = 333,
    TW_KEY_SEND = 334,
    TW_KEY_SEOL = 335,
    TW_KEY_SEXIT = 336,
    TW_KEY_SFIND = 337,
    TW_KEY_SHELP = 338,
    TW_KEY_SHOME = 339,
    TW_KEY_SIC = 340,
    TW_KEY_SLEFT = 341,
    TW_KEY_SMESSAGE = 342,
    TW_KEY_SMOVE = 343,
    TW_KEY_SNEXT = 344,
    TW_KEY_SOPTIONS = 345,
    TW_KEY_SPREVIOUS = 346,
    TW_KEY_SPRINT = 347,
    TW_KEY_SREDO = 348,
    TW_KEY_SREPLACE = 349,
    TW_KEY_SRIGHT = 350,
    TW_KEY_SRSUME = 351,
    TW_KEY_SSAVE = 352,
    TW_KEY_SSUSPEND = 353,
    TW_KEY_SUNDO = 354,
    TW_KEY_F11 = 355,
    TW_KEY_F12 = 356,
    TW_KEY_F13 = 357,
    TW_KEY_F14 = 358,
    TW_KEY_F15 = 359,
    TW_KEY_F16 = 360,
    TW_KEY_F17 = 361,
    TW_KEY_F18 = 362,
    TW_KEY_F19 = 363,
    TW_KEY_F20 = 364,
    TW_KEY_F21 = 365,
    TW_KEY_F22 = 366,
    TW_KEY_F23 = 367,
    TW_KEY_F24 = 368,
    TW_KEY_F25 = 369,
    TW_KEY_F26 = 370,
    TW_KEY_F27 = 371,
    TW_KEY_F28 = 372,
    TW_KEY_F29 = 373,
    TW_KEY_F30 = 374,
    TW_KEY_F31 = 375,
    TW_KEY_F32 = 376,
    TW_KEY_F33 = 377,
    TW_KEY_F34 = 378,
    TW_KEY_F35 = 379,
    TW_KEY_F36 = 380,
    TW_KEY_F37 = 381,
    TW_KEY_F38 = 382,
    TW_KEY_F39 = 383,
    TW_KEY_F40 = 384,
    TW_KEY_F41 = 385,
    TW_KEY_F42 = 386,
    TW_KEY_F43 = 387,
    TW_KEY_F44 = 388,
    TW_KEY_F45 = 389,
    TW_KEY_F46 = 390,
    TW_KEY_F47 = 391,
    TW_KEY_F48 = 392,
    TW_KEY_F49 = 393,
    TW_KEY_F50 = 394,
    TW_KEY_F51 = 395,
    TW_KEY_F52 = 396,
    TW_KEY_F53 = 397,
    TW_KEY_F54 = 398,
    TW_KEY_F55 = 399,
    TW_KEY_F56 = 400,
    TW_KEY_F57 = 401,
    TW_KEY_F58 = 402,
    TW_KEY_F59 = 403,
    TW_KEY_F60 = 404,
    TW_KEY_F61 = 405,
    TW_KEY_F62 = 406,
    TW_KEY_F63 = 407,
    TW_KEY_MOUSE = 408    /* Currently an official terminfo cap */
}   tw_keyseq_t;

/* List of windows linked to this terminal */
/* Used for redraw following xterm resize signal, etc. */

typedef struct tw_win_st   tw_win_t;
typedef struct winlist  tw_winlist_t;
struct winlist
{
    tw_win_t       *win;
    int         parent_line;
    int         parent_col;
    tw_winlist_t   *next;
};

#define TW_MAX_EVENT_STACK 20

/* Don't change these without updating the tw_term_t structure! */
#define TW_MAX_BOOLEANS    37
#define TW_MAX_NUMBERS     33
#define TW_MAX_STRINGS     392

/**************************************/
/* Terminal structure for t functions */

typedef struct
{
    /* Basic terminal characteristics */
    char    term_type[TW_MAX_TERM_NAME+1]; /* vt100, ansi, vp3ap, etc. */
    char    buff[TW_TBUFF_SIZE];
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
    int     event_stack[TW_MAX_EVENT_STACK];
    int     event_top;
    tw_sequ_t  *keymap;
    int     max_keys;
    unsigned short       acs_map[256];
    tw_winlist_t   *winlist_head, *winlist_tail;

    /* Terminal settings */
    struct termios  tty_mode,startup_tty_mode;
    tw_node_t          *mode_stack;

    /* Screen image and control */
    tw_image_t     image;

    /* border characters */
    int     ul,up,ur,ri,lr,lo,ll,le;
    
    /* Terminfo capabilities */
    /* Don't add or delete fields below without updating the constants above! */
    boolean auto_left_margin;
    boolean auto_right_margin;
    boolean no_esc_ctlc;
    boolean ceol_standout_glitch;
    boolean eat_newline_glitch;
    boolean erase_overstrike;
    boolean generic_type;
    boolean hard_copy;
    boolean has_meta_key;
    boolean has_status_line;
    boolean insert_null_glitch;
    boolean memory_above;
    boolean memory_below;
    boolean move_insert_mode;
    boolean move_standout_mode;
    boolean over_strike;
    boolean status_line_esc_ok;
    boolean dest_tabs_magic_smso;
    boolean tilde_glitch;
    boolean transparent_underline;
    boolean xon_xoff;
    boolean needs_xon_xoff;
    boolean prtr_silent;
    boolean hard_cursor;
    boolean non_rev_rmcup;
    boolean no_pad_char;
    boolean non_dest_scroll_region;
    boolean can_change;
    boolean back_color_erase;
    boolean hue_lightness_saturation;
    boolean col_addr_glitch;
    boolean cr_cancels_micro_mode;
    boolean has_print_wheel;
    boolean row_addr_glitch;
    boolean semi_auto_right_margin;
    boolean cpi_changes_res;
    boolean lpi_changes_res;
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
}   tw_term_t;

/********************************
 * Terminfo macros 
 ********************************/
 
#define TW_TTY_IFLAG_ON(t,m)       ((t)->tty_mode.c_iflag & (m))
#define TW_TTY_OFLAG_ON(t,m)       ((t)->tty_mode.c_oflag & (m))
#define TW_TTY_LFLAG_ON(t,m)       ((t)->tty_mode.c_lflag & (m))
#define TW_TSTARTUP_TTY_IFLAG(t)   ((t)->startup_tty_mode.c_iflag)
#define TW_TSTARTUP_TTY_OFLAG(t)   ((t)->startup_tty_mode.c_oflag)
#define TW_TSTARTUP_TTY_LFLAG(t)   ((t)->startup_tty_mode.c_lflag)

#define TW_TCAN_CLEAR_TO_EOL(t)    ((t)->clr_eol != NULL)
#define TW_TINSERT_MODE_ON(t)      TW_IINSERT_MODE_ON(&(t)->image)

#define TW_TLINES(t)               ((t)->lines)
#define TW_TCOLS(t)                ((t)->columns)
#define TW_TCUR_LINE(t)            TW_ICUR_LINE(&(t)->image)
#define TW_TCUR_COL(t)             TW_ICUR_COL(&(t)->image)
#define TW_TFIND_CURSOR(t,l,c)     TW_IFIND_CURSOR(&(t)->image,l,c)

#define TW_TADDC(t,line,col,c)     TW_IADDC(&(t)->image,line,col,c)
#define TW_TCHAR(t,line,col)       TW_ICHAR(&(t)->image,line,col)
#define TW_TATTR(t,line,col)       TW_IATTR(&(t)->image,line,col)
#define TW_TMODES(t,line,col)      TW_IMODES(&(t)->image,line,col)
#define TW_TFOREGROUND(t,line,col) IFOREGROUND(&(t)->image,line,col)
#define TW_TBACKGROUND(t,line,col) IBACKGROUND(&(t)->image,line,col)

#define TW_TCUR_FOREGROUND(t)      TW_ICUR_FOREGROUND(&(t)->image)
#define TW_TCUR_BACKGROUND(t)      TW_ICUR_BACKGROUND(&(t)->image)
#define TW_TCUR_MODES(t)           TW_ICUR_MODES(&(t)->image)
#define TW_TCUR_ATTR(t)            TW_ICUR_ATTR(&(t)->image)

#define TW_TSCROLL_TOP(t)          TW_ISCROLL_TOP(&(t)->image)
#define TW_TSCROLL_BOTTOM(t)       TW_ISCROLL_BOTTOM(&(t)->image)
#define TW_TAUTO_SCROLL(t)         TW_IAUTO_SCROLL(&(t)->image)
#define TW_TSET_AUTO_SCROLL(t)     TW_ISET_AUTO_SCROLL(&(t)->image)
#define TW_TUNSET_AUTO_SCROLL(t)   TW_IUNSET_AUTO_SCROLL(&(t)->image)

/* Replace tw_tset_modes with individual macros */
#define TW_TCURSOR_INVISIBLE(t)\
	if ( (t)->cursor_invisible != NULL )\
	    tw_traw_print((t),(t)->cursor_invisible);\
	else\
	    tw_tmove_to((t), TW_TLINES((t))-1,TW_TCOLS((t))-1);

#define TW_TCURSOR_NORMAL(t)\
	  if ( (t)->cursor_normal != NULL )\
		tw_traw_print((t),(t)->cursor_normal)

#define TW_TCURSOR_VERY_VISIBLE(t)\
	  if ( (t)->cursor_visible != NULL )\
		tw_traw_print((t),(t)->cursor_visible)

#define TW_TREDRAW_SCREEN(t)       tw_tredraw_region(t,0,0,TW_TLINES(t)-1,TW_TCOLS(t)-1)
#define TW_TFLUSH_OUT(t)           fflush((t)->fpout)

/* Capability tests */
#define TW_TCAN_CHANGE_COLORS(t)   (t)->can_change
#define TW_THAS_ACS(t)             ((t)->acs_chars != NULL)
#define TW_THAS_DIM_MODE(t)        ((t)->enter_dim_mode != NULL)
#define TW_THAS_BOLD_MODE(t)       ((t)->enter_bold_mode != NULL)
#define TW_THAS_UNDERLINE_MODE(t)  ((t)->enter_underline_mode != NULL)
#define TW_THAS_REVERSE_MODE(t)    ((t)->enter_reverse_mode != NULL)
#define TW_THAS_STANDOUT_MODE(t)   ((t)->enter_standout_mode != NULL)
#define TW_THAS_BRIGHT_MODE(t)     TW_THAS_BOLD_MODE(t)
#define TW_THAS_HALFBRIGHT_MODE(t) TW_THAS_DIM_MODE(t)

#define TW_TMAX_COLORS(t)          (t)->max_colors
#define TW_TCOLOR_TERM(t)          ((t)->max_colors > 2)
#define TW_TNO_COLOR_VIDEO(t,m)    ( ((t)->no_color_video != -1) &&\
				  ((t)->no_color_video & (m)) )
#define TW_TNCV(t,m)               ((t)->no_color_video & (m))

#define TW_USE_DELAYS(t)           ((t)->use_delays = 1)
#define TW_DONT_USE_DELAYS(t)      ((t)->use_delays = 0)

#define TW_THAS_TERMINFO_MOUSE(t)  (((t)->get_mouse != NULL) || ((t)->key_mouse != NULL))
#define TW_THAS_MOUSE(t)           (((t)->buttons > 0) || TW_THAS_TERMINFO_MOUSE(t))
#define TW_TMOUSE_LINE(t)          ((t)->scaled_mouse_line / (t)->mouse_y_scale)
#define TW_TMOUSE_COL(t)           ((t)->scaled_mouse_col / (t)->mouse_x_scale)
#define TW_TMOUSE_POINTER_INVISIBLE(t)\
				((t)->mouse_pointer_visible = TW_FALSE)
#define TW_TMOUSE_POINTER_VISIBLE(t)\
				((t)->mouse_pointer_visible = TW_TRUE)
#define TW_TRESET_MOUSE(t)         (t)->button_down =\
				(t)->scaled_mouse_line =\
				(t)->scaled_mouse_col = 0;\
				TW_TMOUSE_POINTER_VISIBLE(t)
#define TW_TRESET_TERM(t)          if ((t)->reset_1string != NULL)\
				    tw_traw_print((t),(t)->reset_1string)
#define TW_TENABLE_ACS(t)          if ((t)->ena_acs != NULL)\
				    tw_traw_print((t),(t)->ena_acs)

/* Terminal event handling */
#define TW_TEVENT_MASK(t)          ((t)->event_mask)
#define TW_TSELECT_INPUT(t,m)      ((t)->event_mask = (m))
#define TW_TSEND_EVENT(t,m)        ((t)->event_mask |= (m))
#define TW_TIGNORE_EVENT(t,m)      ((t)->event_mask &= ~(m))

/* addseq.c */
int tw_st_add_seq (
	tw_sequ_t seq_table[], 
	char new_str[], 
	int value, 
	int max_seq);

/* tw_del_term.c */
void tw_del_term (
	tw_term_t **term);

/* getseq.c */
int tw_st_get_seq (
	tw_sequ_t table[], 
	int first, 
	FILE *stream, 
	char key_seq[], 
	size_t max_len);

/* tw_tinit_keymap.c */
void tw_tinit_keymap (
	tw_term_t *terminal);
void vtxxx_keys (
	tw_term_t *term);

/* tw_tinit_names.c */
void tw_tinit_names (
	tw_term_t *terminal, 
	char booleans[], 
	short numbers[], 
	char *strings[]);

/* tw_init_term.c */
tw_term_t *tw_init_term (
	FILE *fpin, 
	FILE *fpout, 
	FILE *fperr, 
	char *termtype, 
	unsigned flags);
void tw_tinit_acsmap (
	tw_term_t *terminal);
void resize_terminal (
	tw_term_t *terminal);

/* tw_tload_termcap.c */
int tw_tload_termcap (
	char *term_name, 
	tw_term_t *terminal);

/* tw_tload_terminfo.c */
int tw_tload_terminfo (
	char *term_name, 
	tw_term_t *terminal);

/* mouseserver.c */
void tw_mouse_handler (void);

/* tw_traw_print.c */
void tw_traw_print (
	tw_term_t *terminal, 
	char *str);

/* tadd_kmous.c */
void tw_tadd_key_mouse (
	tw_term_t *terminal);

/* tw_taddc.c */
void tw_taddc (
	tw_term_t *terminal, 
	int ch);

/* tw_taddseq.c */
int tw_taddseq (
	tw_term_t *term, 
	char *new_str, 
	int value);

/* tw_tcbreak_mode.c */
void tw_tcbreak_mode (
	tw_term_t *terminal);

/* tchange_sreg.c */
int tw_tchange_scroll_region (
	tw_term_t *terminal, 
	int top, 
	int bottom);

/* tw_tclear_eol.c */
void tw_tclear_eol (
	tw_term_t *terminal);

/* tw_tclear_eos.c */
void tw_tclear_eos (
	tw_term_t *terminal);

/* tclr_screen.c */
void tw_tclear_screen (
	tw_term_t *terminal);

/* tw_tdelete_ch.c */
void tw_tdelete_ch (
	tw_term_t *terminal);

/* tw_tdelete_line.c */
void tw_tdelete_line (
	tw_term_t *terminal);

/* tw_tdump.c */
int tw_tdump (
	tw_term_t *term, 
	char *filename);

/* tw_tget_resp.c */
int tw_tget_resp (
	tw_term_t *term, 
	char *valid);

/* tw_tgetc.c */
int tw_tgetc (
	tw_term_t *terminal);

/* tw_tgetevent.c */
int tw_tgetevent (
	tw_term_t *terminal, 
	tw_event_t *event);
int tw_tget_key_event (
	tw_term_t *terminal, 
	tw_event_t *event);
int tw_tget_mouse_event (
	tw_term_t *terminal, 
	tw_event_t *event);
void tw_tdisplay_mouse_pointer (
	tw_term_t *terminal);
void tw_terase_mouse_pointer (
	tw_term_t *terminal, 
	int mouse_line, 
	int mouse_col);
void tw_update_pos (
	int d, 
	int *pos, 
	int max);

/* tgetmouse.c */
int tw_tget_mouse_packet (
	tw_term_t *terminal, 
	packet_t *packet);

/* tw_tgets.c */
char *tw_tgets (
	tw_term_t *terminal, 
	char string[], 
	int maxlen);

/* tw_tgetseq.c */
int tw_tgetseq (
	tw_term_t *terminal, 
	char seq[], 
	size_t max_len);

/* tw_thome.c */
void tw_thome (
	tw_term_t *terminal);

/* tw_tinsert_ch.c */
void tw_tinsert_ch (
	tw_term_t *terminal, 
	int ch);

/* tw_tinsert_line.c */
void tw_tinsert_line (
	tw_term_t *terminal);

/* tw_tinsert_mode.c */
int tw_tinsert_mode (
	tw_term_t *term);

/* tmousesrvr.c */
int tw_topen_mouse_server (
	tw_term_t *terminal, 
	char *server, 
	char *device, 
	int type);
void tw_tclose_mouse_server (
	tw_term_t *terminal);

/* tw_tmove_down.c */
int tw_tmove_down (
	tw_term_t *terminal);

/* tw_tmove_left.c */
int tw_tmove_left (
	tw_term_t *terminal);

/* tw_tmove_right.c */
int tw_tmove_right (
	tw_term_t *terminal);

/* tw_tmove_to.c */
int tw_tmove_to (
	tw_term_t *terminal, 
	int line, 
	int col);

/* tw_tmove_up.c */
int tw_tmove_up (
	tw_term_t *terminal);

/* tw_tparm.c */
char *tw_tparm (
	char *string, 
	...);

/* tw_tpop_tty.c */
int tw_tpop_tty (
	tw_term_t *terminal);

/* tw_tprintf.c */
int tw_tprintf (
	tw_term_t *terminal, 
	char *format, 
	...);

/* tpush_event.c */
int tw_tpush_event_mask (
	tw_term_t *terminal);
int tw_tpop_event_mask (
	tw_term_t *terminal);

/* tw_tpush_tty.c */
int tw_tpush_tty (
	tw_term_t *terminal);

/* tw_tputc.c */
void tw_tputc (
	tw_term_t *terminal, 
	int ch);

/* tw_tputs.c */
void tw_tputs (
	tw_term_t *terminal, 
	char *str);

/* tw_traw_mode.c */
void tw_traw_mode (
	tw_term_t *terminal);

/* tw_tredraw_region.c */
void tw_tredraw_region (
	tw_term_t *terminal, 
	int topline, 
	int leftcol, 
	int bottomline, 
	int rightcol);

/* tw_tredraw_line.c */
void tw_tredraw_line (
	tw_term_t *terminal, 
	int line, 
	int leftcol, 
	int rightcol);
void tw_tredraw_line_leave_cursor (
	tw_term_t *terminal, 
	int line, 
	int leftcol, 
	int rightcol);

/* tscroll_for.c */
void tw_tscroll_forward (
	tw_term_t *terminal);

/* tscroll_rev.c */
void tw_tscroll_reverse (
	tw_term_t *terminal);

/* tset_bg.c */
int tw_tset_background (
	tw_term_t *terminal, 
	int color);

/* tset_dim.c */
void tw_tset_dimensions (
	tw_term_t *terminal, 
	int lines, 
	int cols);

/* tset_fg.c */
int tw_tset_foreground (
	tw_term_t *terminal, 
	int color);

/* tw_tset_modes.c */
int tw_tset_modes (
	tw_term_t *terminal, 
	int mode);

/* tset_start.c */
int tw_tset_startup_tty (
	tw_term_t *terminal);

/* tw_tset_tty.c */
int tw_tset_tty (
	tw_term_t *terminal, 
	int flag, 
	int mode);

/* tw_tunset_tty.c */
int tw_tunset_tty (
	tw_term_t *terminal, 
	int flag, 
	int mode);

#endif
