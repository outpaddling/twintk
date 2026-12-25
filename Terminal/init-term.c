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

tw_term_t *tw_init_term(FILE * fpin, FILE * fpout, FILE * fperr, char *termtype,
    unsigned flags)
{
    tw_term_t *terminal;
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
    if ((terminal = TW_MALLOC(1, tw_term_t)) == NULL)
    {
        fprintf(stderr, "tw_init_term(): Cannot allocate structure.\n");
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
            fprintf(stderr, "tw_init_term(): getenv(\"TERM\") failed.\n");
            return (NULL);
        }
    }
    strlcpy(terminal->term_type, termtype, TW_MAX_TERM_NAME);

    /*
     * Load terminfo data 
     */
    error = tw_tload_terminfo(termtype, terminal);
    switch (error)
    {
    case -1:
        exit(1);
    case 0:
        break;
    default:
        fprintf(stderr,
            "read_terminfo(): Weird return value from tw_tload_terminfo().\n");
        exit(1);
    }

#ifdef COHERENT
    if (memcmp(terminal->term_type, "ansipc", 6) == 0)
        terminal->buttons = 2;
#endif

    /*
     * Initialize alternate character set map 
     */
    tw_tinit_acsmap(terminal);

    /*
     * Initialize window list for wredraw_all 
     */
    terminal->winlist_head = terminal->winlist_tail = NULL;

    /*
     * Resize - term_type field must be set! 
     */
    resize_terminal(terminal);

    /*
     * Initialize terminal 
     */
    terminal->use_delays = 1;   /* Use delays after each magic sequence */
    terminal->event_mask = TW_KEY_PRESS | TW_BUTTON1_PRESS | TW_BUTTON3_PRESS | TW_MOTION;
    terminal->event_top = 0;
    terminal->button_status = TW_BUTTON_UP;
    terminal->windowid = -1;

    /*
     * Get terminal settings and initialize image mode stack 
     */
    tcgetattr(fileno(fpout), &terminal->tty_mode);
    terminal->startup_tty_mode = terminal->tty_mode;
    terminal->mode_stack = NULL;
    tw_tpush_tty(terminal);

    /*
     * Initialize file streams 
     */
    terminal->fpin = fpin;
    terminal->fpout = fpout;
    terminal->fperr = fperr;
    INIT_MOUSE(terminal->mouse);
    terminal->mouse_pid = -1;
    *terminal->mouse_pipe = '\0';
    terminal->mouse_pointer_visible = TW_TRUE;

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
    terminal->max_keys = TW_INITIAL_KEYS;
    terminal->keymap = TW_MALLOC(terminal->max_keys, tw_sequ_t);

    /*
     * Init input mask 
     */
    TW_TSELECT_INPUT(terminal, TW_KEY_PRESS | TW_BUTTON_PRESS | TW_BUTTON_RELEASE);

    if ((buff = TW_MALLOC(TW_TBUFF_SIZE, char)) == NULL)
    {
        fprintf(fperr, "tw_init_term(): Cannot malloc output buffer.\n");
        exit(1);
    }
    fflush(terminal->fpout);
    setvbuf(terminal->fpout, buff, _IOFBF, TW_TBUFF_SIZE);
    if (flags & MOUSE_ON)
        tw_tadd_key_mouse(terminal);
    tw_tinit_keymap(terminal);

    /*
     * Force tw_tset_foreground() and tw_tset_background() to send 
     * B&W color magic sequences in case terminal has been left in
     * some other colors 
     */
    if (TW_TCOLOR_TERM(terminal))
    {
        TW_ISET_FOREGROUND(&terminal->image, -1);
        TW_ISET_BACKGROUND(&terminal->image, -1);
    }

    /*
     * Set terminal to white on black 
     */
    tw_tset_foreground(terminal, TW_WHITE);
    tw_tset_background(terminal, TW_BLACK);

    TW_TENABLE_ACS(terminal);
    return (terminal);
}


void tw_tinit_acsmap(tw_term_t * terminal)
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
        terminal->acs_map[c] = TW_ACS_MISSING;

    /*
     * Some default look-alikes for common ACS chars 
     */
    TW_ACS_ULCORNER(terminal) |= '*';
    TW_ACS_LLCORNER(terminal) |= '*';
    TW_ACS_URCORNER(terminal) |= '*';
    TW_ACS_LRCORNER(terminal) |= '*';
    TW_ACS_RTEE(terminal) |= '|';
    TW_ACS_LTEE(terminal) |= '|';
    TW_ACS_BTEE(terminal) |= '-';
    TW_ACS_TTEE(terminal) |= '-';
    TW_ACS_HLINE(terminal) |= '-';
    TW_ACS_VLINE(terminal) |= '|';
    TW_ACS_PLUS(terminal) |= '+';
    TW_ACS_S1(terminal) |= '-';
    TW_ACS_S9(terminal) |= '_';
    TW_ACS_DIAMOND(terminal) |= '*';
    TW_ACS_CKBOARD(terminal) |= '#';
    TW_ACS_DEGREE(terminal) |= '`';
    TW_ACS_PLMINUS(terminal) |= '~';
    TW_ACS_BULLET(terminal) |= 'o';
    TW_ACS_LARROW(terminal) |= '<';
    TW_ACS_RARROW(terminal) |= '>';
    TW_ACS_UARROW(terminal) |= '^';
    TW_ACS_DARROW(terminal) |= 'v';
    TW_ACS_BOARD(terminal) |= '#';
    TW_ACS_LANTERN(terminal) |= '&';
    TW_ACS_BLOCK(terminal) |= ' ';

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


void resize_terminal(tw_term_t * terminal)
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
            still_no_size = TW_FALSE;
            if (wsize.ws_row)
                terminal->lines = wsize.ws_row;
            if (wsize.ws_col)
                terminal->columns = wsize.ws_col;
        } else
            still_no_size = TW_TRUE;
    } else
        still_no_size = TW_FALSE;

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
    tw_new_image(&terminal->image, terminal->lines, terminal->columns, TW_IMAGE_PLAIN);
    TW_ISET_AUTO_SCROLL(&terminal->image);
}
