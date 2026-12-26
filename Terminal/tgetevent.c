#include <string.h>
#include <sys/types.h>
#include <sys/time.h>
#include <unistd.h>
#include "twintk-term.h"

/************************************************************************
 * Author: Jason Bacon
 * Description:     Wait for key or mouse event and return in arg event
 * Arguments:
 * Return values:   The key pressed or other basic event info
 * Date:            March 5, 1998
 * Modifications:
 ************************************************************************/

int twt_getevent(twt_term_t * terminal, twt_event_t * event)
{
    /*
     * All of the below must be static for auto-repeat, since
     * twt_getevent() is returned from and reentered between repeats 
     */
    static twt_event_t temp_event = TWT_EVENT_INIT;
    static int button_event_category, old_line, old_col;
    static struct timeval *timeout = NULL, delay;
    fd_set readfds;
    int fd_count, status, pointer_moved = 1;

    /*
     * If button releases are masked, reset repeat stuff 
     */
    if (((terminal->event_mask & TWT_BUTTON_RELEASE) == 0) ||
        (terminal->button_status == TWT_BUTTON_UNKNOWN))
    {
        terminal->button_status = TWT_BUTTON_UP;
        timeout = NULL;
        temp_event.repeat = -1;
    }

    /*
     * Read events until we find one in the terminal's event mask 
     */
    do
    {
        /*
         * Initialize fd set for select() 
         */
        FD_ZERO(&readfds);
        FD_SET(fileno(terminal->fpin), &readfds);
        if (MOUSE_FD(terminal->mouse) > -1)
        {
            FD_SET(MOUSE_FD(terminal->mouse), &readfds);
            fd_count =
                TWC_MAX(fileno(terminal->fpin), MOUSE_FD(terminal->mouse)) + 1;
        } else
            fd_count = fileno(terminal->fpin) + 1;

        /*
         * Make sure all output is displayed before blocking for input 
         */
        if ((MOUSE_FD(terminal->mouse) > -1) && pointer_moved)
            twt_display_mouse_pointer(terminal);

        /*
         * Get new event, or time out for mouse button auto-repeat 
         */
        TWT_FLUSH_OUT(terminal);
        if ((status =
                select(fd_count, (select_t *) & readfds, NULL, NULL,
                    timeout) != 0))
        {
            /*
             * Keyboard event? 
             */
            if (FD_ISSET(fileno(terminal->fpin), &readfds))
            {
                twt_get_key_event(terminal, &temp_event);
                timeout = NULL;
            }
            /*
             * Mouse event? 
             */
            else if ((MOUSE_FD(terminal->mouse) != -1) &&
                FD_ISSET(MOUSE_FD(terminal->mouse), &readfds))
            {
                /*
                 * ATI bus mouse sends data even when idle 
                 */
                twt_get_mouse_event(terminal, &temp_event);
                pointer_moved = (old_line != TWT_MOUSE_LINE(terminal)) ||
                    (old_col != TWT_MOUSE_COL(terminal));
                if (pointer_moved)
                {
                    twt_erase_mouse_pointer(terminal, old_line, old_col);
                    old_line = TWT_MOUSE_LINE(terminal);
                    old_col = TWT_MOUSE_COL(terminal);
                } else
                    temp_event.category &= ~TWT_MOTION;
            }

            /*
             * Update timeout value for auto-repeat if button is down 
             */
            /*
             * If just pressed, set initial timeout for auto-repeat 
             */
            if (temp_event.category & TWT_BUTTON_PRESS)
            {
                /*
                 * sprintw(2,50,"Button press: button_down = %d",button_down);
                 */
                if (terminal->button_status == TWT_BUTTON_UP)
                {
                    button_event_category = temp_event.category;
                    /*
                     * Set button status only if release events are seen 
                     */
                    if ((terminal->event_mask & TWT_BUTTON_RELEASE) != 0)
                        terminal->button_status = TWT_BUTTON_DOWN;
                    timeout = &delay;
                    delay.tv_sec = 0, delay.tv_usec = 500000;
                    temp_event.repeat = -1;     /* Gets incremented later */
                } else
                    delay.tv_sec = 0, delay.tv_usec = 50000;
            }
            /*
             * If released, cancel timeout and reset repeat count 
             */
            else if (temp_event.category & TWT_BUTTON_RELEASE)
            {
                terminal->button_status = TWT_BUTTON_UP;
                timeout = NULL;
                temp_event.repeat = -1; /* Gets incremented later */
            }
        } else                  /* Timed out - set auto-repeat timeout */
        {
            delay.tv_sec = 0, delay.tv_usec = 50000;
            temp_event.category = button_event_category;
        }

        if (terminal->button_status == TWT_BUTTON_DOWN)
            ++temp_event.repeat;
    } while (((temp_event.category & terminal->event_mask) == 0) ||
        ((temp_event.category & TWT_MOTION) && !pointer_moved));

    /*
     * If event is NULL, caller only wants value 
     */
    if (event != NULL)
        *event = temp_event;
    return temp_event.value;
}


/************************************************************************
 * Author: Jason Bacon
 * Description: Get a keyboard event
 * Arguments:
 * Return values:   None.
 * Date:            March 12, 1998
 * Modifications:
 ************************************************************************/

int twt_get_key_event(twt_term_t * terminal, twt_event_t * event)
{
    static int last_press = 0;

    event->value = twt_getseq(terminal, event->seq, TWT_SEQ_LEN);
    switch (event->value)
    {
        /*
         * Hard-coded vt200/xterm mouse for now 
         */
    case TWT_KEY_MOUSE:
        switch ((twt_getc(terminal) - 32) & 0x03)
        {
        case 0:
            last_press = event->category = TWT_BUTTON1_PRESS;
            break;
        case 1:
            last_press = event->category = TWT_BUTTON2_PRESS;
            break;
        case 2:
            last_press = event->category = TWT_BUTTON3_PRESS;
            break;
        case 3:                /* Some button release */
            /*
             * BUTTONX_RELEASE is #defined as BUTTONX_PRESS << 3 
             */
            event->category = last_press << 3;
            break;
        }
        TWT_GET_TERMINFO_MOUSE_POS(terminal, event->mouse_line, event->mouse_col);
        break;
    default:
        event->repeat = 0;
        event->category = TWT_KEY_PRESS;
        break;
    }
    return 0;
}


/************************************************************************
 * Author: Jason Bacon
 * Description: Get a mouse event
 * Arguments:   
 * Return values:   None.
 * Date:            March 12, 1998
 * Modifications:
 ************************************************************************/

int twt_get_mouse_event(twt_term_t * terminal, twt_event_t * event)
{
    int new_line = terminal->scaled_mouse_line,
        new_col = terminal->scaled_mouse_col, status;
    packet_t packet;

    /*
     * Read mouse packet 
     */
    status = twt_get_mouse_packet(terminal, &packet);
    if (status != 0)
    {
        int max_line = (TWT_LINES(terminal) - 1) * terminal->mouse_y_scale,
            max_col = (TWT_COLS(terminal) - 1) * terminal->mouse_x_scale;

        /*
         * Update mouse position 
         */
        twt_update_pos(packet.dy, &new_line, max_line);
        twt_update_pos(packet.dx, &new_col, max_col);

        /*
         * Move mouse pointer 
         */
        if ((new_line < max_line) || (new_col < max_col))
        {
            terminal->scaled_mouse_line = new_line;
            terminal->scaled_mouse_col = new_col;
        }

        /*
         * Set up temp_event with mouse info 
         */
        event->value = TWT_KEY_MOUSE;
        event->mouse_line = TWT_MOUSE_LINE(terminal);
        event->mouse_col = TWT_MOUSE_COL(terminal);
        event->seq[0] = '\0';

        event->category = 0;
        /*
         * Most mice send button status as long as the button is down 
         */
        /*
         * We don't report the same button press more than once 
         */
        if (packet.button1_press)
            event->category = TWT_BUTTON1_PRESS;
        else if (packet.button2_press)
            event->category = TWT_BUTTON2_PRESS;
        else if (packet.button3_press)
            event->category = TWT_BUTTON3_PRESS;
        else if (packet.button1_release)
            event->category = TWT_BUTTON1_RELEASE;
        else if (packet.button2_release)
            event->category = TWT_BUTTON2_RELEASE;
        else if (packet.button3_release)
            event->category = TWT_BUTTON3_RELEASE;
        if (packet.dx || packet.dy)
            event->category |= TWT_MOTION;
    }
    return status;
}


/************************************************************************
 * Author: Jason Bacon
 * Description:
 * Arguments:
 * Return values:
 * Date:
 * Modifications:
 ************************************************************************/

void twt_display_mouse_pointer(twt_term_t * terminal)
{
    int mouse_line = TWT_MOUSE_LINE(terminal),
        mouse_col = TWT_MOUSE_COL(terminal), curline, curcol;
    int save_modes, save_fg, save_bg, use_attr, fg = TWC_WHITE, bg = TWC_BLACK, modes;

    if (!terminal->mouse_pointer_visible)
        return;

    /*
     * Maybe should use lower level move than twt_move_to 
     */
    TWT_FIND_CURSOR(terminal, curline, curcol);
    if ((TWT_CUR_LINE(terminal) != mouse_line)
        || (TWT_CUR_COL(terminal) != mouse_col))
        twt_move_to(terminal, mouse_line, mouse_col);
    modes = TWT_MODES(terminal, mouse_line, mouse_col);
    if (TWT_COLOR_TERM(terminal))
    {
        fg = TWT_FOREGROUND(terminal, mouse_line, mouse_col);
        bg = TWT_BACKGROUND(terminal, mouse_line, mouse_col);
        use_attr = (fg == TWC_WHITE) && (bg == TWC_BLACK);
    } else
        use_attr = 1;

    if (use_attr)
    {
        save_modes = TWT_CUR_MODES(terminal);
        if (TWT_COLOR_TERM(terminal))
        {
            if (TWT_CUR_FOREGROUND(terminal) != TWC_WHITE)
                twt_set_foreground(terminal, TWC_WHITE);
            if (TWT_CUR_BACKGROUND(terminal) != TWC_BLACK)
                twt_set_background(terminal, TWC_BLACK);
        }
        if (modes & TWC_MODE_REVERSE)
            twt_set_modes(terminal, TWC_MODE_NORMAL | (modes & TWC_MODE_ACS));
        else
            twt_set_modes(terminal, TWC_MODE_REVERSE | (modes & TWC_MODE_ACS));

        /*
         * Display on screen without changing attributes in image 
         */
        putc(TWT_CHAR(terminal, mouse_line, mouse_col), terminal->fpout);

        twt_set_modes(terminal, save_modes);
    } else
    {
        save_fg = TWT_CUR_FOREGROUND(terminal);
        save_bg = TWT_CUR_BACKGROUND(terminal);
        twt_set_foreground(terminal, bg);
        twt_set_background(terminal, fg);
        twt_set_modes(terminal, modes & TWC_MODE_ACS);

        putc(TWT_CHAR(terminal, mouse_line, mouse_col), terminal->fpout);

        twt_set_foreground(terminal, save_fg);
        twt_set_background(terminal, save_bg);
    }
    twt_move_to(terminal, curline, curcol);
}


/************************************************************************
 * Author: Jason Bacon
 * Description:
 * Arguments:
 * Return values:
 * Date:
 * Modifications:
 ************************************************************************/

void twt_erase_mouse_pointer(twt_term_t * terminal, int mouse_line, int mouse_col)
{
    int curline, curcol;
    int save_modes, save_fg, save_bg, use_attr, fg = TWC_WHITE, bg = TWC_BLACK;

    if (!terminal->mouse_pointer_visible)
        return;

    /*
     * Maybe should use lower level move than twt_move_to 
     */
    if (TWT_COLOR_TERM(terminal))
    {
        fg = TWT_FOREGROUND(terminal, mouse_line, mouse_col);
        bg = TWT_BACKGROUND(terminal, mouse_line, mouse_col);
        use_attr = (fg == TWC_WHITE) && (bg == TWC_BLACK);
    } else
        use_attr = 1;

    TWT_FIND_CURSOR(terminal, curline, curcol);
    if ((curline != mouse_line) || (curcol != mouse_col))
        twt_move_to(terminal, mouse_line, mouse_col);

    if (use_attr)
    {
        save_modes = TWT_CUR_MODES(terminal);
        if (TWT_COLOR_TERM(terminal))
        {
            if (TWT_CUR_FOREGROUND(terminal) != TWC_WHITE)
                twt_set_foreground(terminal, TWC_WHITE);
            if (TWT_CUR_BACKGROUND(terminal) != TWC_BLACK)
                twt_set_background(terminal, TWC_BLACK);
        }
        twt_set_modes(terminal, TWT_MODES(terminal, mouse_line, mouse_col));

        /*
         * Display on screen without changing attributes in image 
         */
        putc(TWT_CHAR(terminal, mouse_line, mouse_col), terminal->fpout);

        twt_set_modes(terminal, save_modes);
    } else
    {
        save_fg = TWT_CUR_FOREGROUND(terminal);
        save_bg = TWT_CUR_BACKGROUND(terminal);
        twt_set_foreground(terminal, fg);
        twt_set_background(terminal, bg);
        twt_set_modes(terminal, TWT_MODES(terminal, mouse_line, mouse_col));

        /*
         * Display on screen without changing attributes in image 
         */
        putc(TWT_CHAR(terminal, mouse_line, mouse_col), terminal->fpout);

        twt_set_foreground(terminal, save_fg);
        twt_set_background(terminal, save_bg);
    }
    twt_move_to(terminal, curline, curcol);
}


/************************************************************************
 * Author: Jason Bacon
 * Description:
 * Arguments:
 * Return values:
 * Date:
 * Modifications:
 ************************************************************************/

void twt_update_pos(int d, int *pos, int max)
{
    double new_pos;

    if (d != 0)
    {
        new_pos = *pos + d;
        if (new_pos < 0)
            *pos = 0;
        else if (new_pos > max)
            *pos = max;
        else
            *pos = new_pos;
    }
}
