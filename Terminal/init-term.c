#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sysexits.h>
#include <xtend/string.h>       // xt_strblank()
#include "twintk-term.h"

twt_term_t *twt_init_term(FILE * fpin, FILE * fpout, FILE * fperr, char *termtype,
    unsigned flags)
{
    twt_term_t *terminal;
    int error;
    char *buff;

    if (!isatty(fileno(stdin)) || !isatty(fileno(stdout)) ||
        !isatty(fileno(stderr)))
    {
        fputs("One of the standard streams is not a tty.  Aborting...\n",
            stderr);
        exit(EX_USAGE);
    }

    /*
     * Allocate terminal structure 
     */
    if ((terminal = TWC_MALLOC(1, twt_term_t)) == NULL)
    {
        fprintf(stderr, "twt_init_term(): Cannot allocate structure.\n");
        exit(EX_UNAVAILABLE);
    }

    /*
     *  Get terminal type from env if not provided as an argument.
     *  There does not seem to be a terminfo entry for truecolor, so
     *  ignore it if present.
     */

    if (termtype == NULL)
    {
        termtype = getenv("TWINTERM");
        if ((termtype == NULL) || xt_strblank(termtype))
            termtype = getenv("COLORTERM");
        if ((termtype == NULL) || xt_strblank(termtype) ||
            (strcmp(termtype, "truecolor") == 0))
            termtype = getenv("TERM");
        if ((termtype == NULL) || xt_strblank(termtype))
        {
            fprintf(stderr, "twt_init_term(): getenv(\"TERM\") failed.\n");
            return (NULL);
        }
    }
    strlcpy(terminal->term_type, termtype, TWT_TERM_NAME_MAX);

    /*
     * Load terminfo data 
     */
    error = twt_load_terminfo(termtype, terminal);
    switch (error)
    {
    case -1:
        exit(1);
    case 0:
        break;
    default:
        fprintf(stderr,
            "read_terminfo(): Weird return value from twt_load_terminfo().\n");
        exit(1);
    }

#ifdef COHERENT
    if (memcmp(terminal->term_type, "ansipc", 6) == 0)
        terminal->buttons = 2;
#endif

    /*
     * Initialize alternate character set map 
     */
    twt_init_acsmap(terminal);

    /*
     * Initialize window list for wredraw_all 
     */
    terminal->winlist_head = terminal->winlist_tail = NULL;

    /*
     * Resize - term_type field must be set! 
     */
    twt_resize_terminal(terminal);

    /*
     * Initialize terminal 
     */
    terminal->use_delays = 1;   /* Use delays after each magic sequence */
    terminal->event_mask = TWT_KEY_PRESS | TWT_BUTTON1_PRESS | TWT_BUTTON3_PRESS | TWT_MOTION;
    terminal->event_top = 0;
    terminal->button_status = TWT_BUTTON_UP;
    terminal->windowid = -1;

    /*
     * Get terminal settings and initialize image mode stack 
     */
    tcgetattr(fileno(fpout), &terminal->tty_mode);
    terminal->startup_tty_mode = terminal->tty_mode;
    terminal->mode_stack = NULL;
    twt_push_tty(terminal);

    /*
     * Initialize file streams 
     */
    terminal->fpin = fpin;
    terminal->fpout = fpout;
    terminal->fperr = fperr;
    INIT_MOUSE(terminal->mouse);
    terminal->mouse_pid = -1;
    *terminal->mouse_pipe = '\0';
    terminal->mouse_pointer_visible = TWC_TRUE;

    /*
     * Init mouse position 
     */
    terminal->mouse_x_scale = 5;
    terminal->mouse_y_scale = 9;
    terminal->scaled_mouse_line = 0;
    terminal->scaled_mouse_col = 0;

    /*
     * Init keymap 
     */
    terminal->max_keys = TWT_INITIAL_KEYS;
    terminal->keymap = TWC_MALLOC(terminal->max_keys, twt_sequ_t);

    /*
     * Init input mask 
     */
    TWT_SELECT_INPUT(terminal, TWT_KEY_PRESS | TWT_BUTTON_PRESS | TWT_BUTTON_RELEASE);

    if ((buff = TWC_MALLOC(TWT_BUFF_SIZE, char)) == NULL)
    {
        fprintf(fperr, "twt_init_term(): Cannot malloc output buffer.\n");
        exit(1);
    }
    fflush(terminal->fpout);
    setvbuf(terminal->fpout, buff, _IOFBF, TWT_BUFF_SIZE);
    if (flags & TWT_MOUSE_ON)
        twt_add_key_mouse(terminal);
    twt_init_keymap(terminal);

    /*
     * Force twt_set_foreground() and twt_set_background() to send 
     * B&W color magic sequences in case terminal has been left in
     * some other colors 
     */
    if (TWT_COLOR_TERM(terminal))
    {
        TWI_SET_FOREGROUND(&terminal->image, -1);
        TWI_SET_BACKGROUND(&terminal->image, -1);
    }

    /*
     * Set terminal to white on black 
     */
    twt_set_foreground(terminal, TWC_WHITE);
    twt_set_background(terminal, TWC_BLACK);

    TWT_ENABLE_ACS(terminal);
    return (terminal);
}


void twt_init_acsmap(twt_term_t * terminal)
{
    unsigned char *p;

#ifdef osf1
    unsigned char *p2;
#endif
    int c;

    /*
     * Init to defaults in case ACS char not present 
     */
    for (c = 0; c < 256; ++c)
        terminal->acs_map[c] = TWT_ACS_MISSING;

    /*
     * Some default look-alikes for common ACS chars 
     */
    TWT_ACS_ULCORNER(terminal) |= '*';
    TWT_ACS_LLCORNER(terminal) |= '*';
    TWT_ACS_URCORNER(terminal) |= '*';
    TWT_ACS_LRCORNER(terminal) |= '*';
    TWT_ACS_RTEE(terminal) |= '|';
    TWT_ACS_LTEE(terminal) |= '|';
    TWT_ACS_BTEE(terminal) |= '-';
    TWT_ACS_TTEE(terminal) |= '-';
    TWT_ACS_HLINE(terminal) |= '-';
    TWT_ACS_VLINE(terminal) |= '|';
    TWT_ACS_PLUS(terminal) |= '+';
    TWT_ACS_S1(terminal) |= '-';
    TWT_ACS_S9(terminal) |= '_';
    TWT_ACS_DIAMOND(terminal) |= '*';
    TWT_ACS_CKBOARD(terminal) |= '#';
    TWT_ACS_DEGREE(terminal) |= '`';
    TWT_ACS_PLMINUS(terminal) |= '~';
    TWT_ACS_BULLET(terminal) |= 'o';
    TWT_ACS_LARROW(terminal) |= '<';
    TWT_ACS_RARROW(terminal) |= '>';
    TWT_ACS_UARROW(terminal) |= '^';
    TWT_ACS_DARROW(terminal) |= 'v';
    TWT_ACS_BOARD(terminal) |= '#';
    TWT_ACS_LANTERN(terminal) |= '&';
    TWT_ACS_BLOCK(terminal) |= ' ';

    if (terminal->acs_chars != NULL)
    {
#if 0                           /* #ifdef osf1 */
        /*
         * DEC bug: ACS map stored as adjacent sets instead of adjacent characters 
         */
        for (p = terminal->acs_chars, p2 = terminal->char_padding; *p != '\0';
            ++p, ++p2)
        {
            terminal->acs_map[*p] = *p2;
        }
#else                           /* not osf1 */
        for (p = (unsigned char *)terminal->acs_chars; *p != '\0'; p += 2)
            terminal->acs_map[*p] = *(p + 1);
#endif                          /* osf1 */
    }
}


void twt_resize_terminal(twt_term_t * terminal)
{
    int still_no_size;
    struct winsize wsize;
    char *termcap, *li = NULL, *co = NULL;

    /*
     * Check environment for window size override 
     */
    /*
     * Can't trust TIOGWINSIZE on some systems 
     */
    if ((li = getenv("LINES")) != NULL)
        terminal->lines = atoi(li);
    if ((co = getenv("COLUMNS")) != NULL)
        terminal->columns = atoi(co);

    /*
     * Ask driver for window size if not specified in env 
     */
    if ((li == NULL) && (co == NULL))
    {
        if (ioctl(1, TIOCGWINSZ, &wsize) != -1)
        {
            still_no_size = TWC_FALSE;
            if (wsize.ws_row)
                terminal->lines = wsize.ws_row;
            if (wsize.ws_col)
                terminal->columns = wsize.ws_col;
        } else
            still_no_size = TWC_TRUE;
    } else
        still_no_size = TWC_FALSE;

    /*
     * Check TERMCAP variable for xterm size.  This is the least reliable
     * * source since it's usually just fixed values from the termcap entry 
     */
    if (still_no_size)
    {
        if ((termcap = getenv("TERMCAP")) != NULL)
        {
            if ((li = strstr(termcap, "li#")) != NULL)
                terminal->lines = atoi(li + 3);
            if ((co = strstr(termcap, "co#")) != NULL)
                terminal->columns = atoi(co + 3);
        }
    }

    /*
     * Set up screen image buffer 
     */
    twi_new_image(&terminal->image, terminal->lines, terminal->columns, TWI_PLAIN);
    TWI_SET_AUTO_SCROLL(&terminal->image);
}
