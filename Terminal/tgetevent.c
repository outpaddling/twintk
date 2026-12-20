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

int tw_tgetevent(tw_term_t * terminal, tw_event_t * event)
{
    /*
     * All of the below must be static for auto-repeat, since
     * tw_tgetevent() is returned from and reentered between repeats 
     */
    static tw_event_t temp_event = TW_EVENT_INIT;
    static int button_event_type, old_line, old_col;
    static struct timeval *timeout = NULL, delay;
    fd_set readfds;
    int fd_count, status, pointer_moved = 1;

    /*
     * If button releases are masked, reset repeat stuff 
     */
    if (((terminal->event_mask & TW_BUTTON_RELEASE) == 0) ||
        (terminal->button_status == TW_BUTTON_UNKNOWN))
    {
        terminal->button_status = TW_BUTTON_UP;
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
                TW_MAX(fileno(terminal->fpin), MOUSE_FD(terminal->mouse)) + 1;
        } else
            fd_count = fileno(terminal->fpin) + 1;

        /*
         * Make sure all output is displayed before blocking for input 
         */
        if ((MOUSE_FD(terminal->mouse) > -1) && pointer_moved)
            tw_tdisplay_mouse_pointer(terminal);

        /*
         * Get new event, or time out for mouse button auto-repeat 
         */
        TW_TFLUSH_OUT(terminal);
        if ((status =
                select(fd_count, (select_t *) & readfds, NULL, NULL,
                    timeout) != 0))
        {
            /*
             * Keyboard event? 
             */
            if (FD_ISSET(fileno(terminal->fpin), &readfds))
            {
                tw_tget_key_event(terminal, &temp_event);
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
                tw_tget_mouse_event(terminal, &temp_event);
                pointer_moved = (old_line != TW_TMOUSE_LINE(terminal)) ||
                    (old_col != TW_TMOUSE_COL(terminal));
                if (pointer_moved)
                {
                    tw_terase_mouse_pointer(terminal, old_line, old_col);
                    old_line = TW_TMOUSE_LINE(terminal);
                    old_col = TW_TMOUSE_COL(terminal);
                } else
                    temp_event.type &= ~TW_MOTION;
            }

            /*
             * Update timeout value for auto-repeat if button is down 
             */
            /*
             * If just pressed, set initial timeout for auto-repeat 
             */
            if (temp_event.type & TW_BUTTON_PRESS)
            {
                /*
                 * sprintw(2,50,"Button press: button_down = %d",button_down);
                 */
                if (terminal->button_status == TW_BUTTON_UP)
                {
                    button_event_type = temp_event.type;
                    /*
                     * Set button status only if release events are seen 
                     */
                    if ((terminal->event_mask & TW_BUTTON_RELEASE) != 0)
                        terminal->button_status = TW_BUTTON_DOWN;
                    timeout = &delay;
                    delay.tv_sec = 0, delay.tv_usec = 500000;
                    temp_event.repeat = -1;     /* Gets incremented later */
                } else
                    delay.tv_sec = 0, delay.tv_usec = 50000;
            }
            /*
             * If released, cancel timeout and reset repeat count 
             */
            else if (temp_event.type & TW_BUTTON_RELEASE)
            {
                terminal->button_status = TW_BUTTON_UP;
                timeout = NULL;
                temp_event.repeat = -1; /* Gets incremented later */
            }
        } else                  /* Timed out - set auto-repeat timeout */
        {
            delay.tv_sec = 0, delay.tv_usec = 50000;
            temp_event.type = button_event_type;
        }

        if (terminal->button_status == TW_BUTTON_DOWN)
            ++temp_event.repeat;
    } while (((temp_event.type & terminal->event_mask) == 0) ||
        ((temp_event.type & TW_MOTION) && !pointer_moved));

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

int tw_tget_key_event(tw_term_t * terminal, tw_event_t * event)
{
    static int last_press = 0;

    event->value = tw_tgetseq(terminal, event->seq, TW_SEQ_LEN);
    switch (event->value)
    {
        /*
         * Hard-coded vt200/xterm mouse for now 
         */
    case TW_KEY_MOUSE:
        switch ((tw_tgetc(terminal) - 32) & 0x03)
        {
        case 0:
            last_press = event->type = TW_BUTTON1_PRESS;
            break;
        case 1:
            last_press = event->type = TW_BUTTON2_PRESS;
            break;
        case 2:
            last_press = event->type = TW_BUTTON3_PRESS;
            break;
        case 3:                /* Some button release */
            /*
             * BUTTONX_RELEASE is #defined as BUTTONX_PRESS << 3 
             */
            event->type = last_press << 3;
            break;
        }
        TW_GET_TERMINFO_MOUSE_POS(terminal, event->mouse_line, event->mouse_col);
        break;
    default:
        event->repeat = 0;
        event->type = TW_KEY_PRESS;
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

int tw_tget_mouse_event(tw_term_t * terminal, tw_event_t * event)
{
    int new_line = terminal->scaled_mouse_line,
        new_col = terminal->scaled_mouse_col, status;
    packet_t packet;

    /*
     * Read mouse packet 
     */
    status = tw_tget_mouse_packet(terminal, &packet);
    if (status != 0)
    {
        int max_line = (TW_TLINES(terminal) - 1) * terminal->mouse_y_scale,
            max_col = (TW_TCOLS(terminal) - 1) * terminal->mouse_x_scale;

        /*
         * Update mouse position 
         */
        tw_update_pos(packet.dy, &new_line, max_line);
        tw_update_pos(packet.dx, &new_col, max_col);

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
        event->value = TW_KEY_MOUSE;
        event->mouse_line = TW_TMOUSE_LINE(terminal);
        event->mouse_col = TW_TMOUSE_COL(terminal);
        event->seq[0] = '\0';

        event->type = 0;
        /*
         * Most mice send button status as long as the button is down 
         */
        /*
         * We don't report the same button press more than once 
         */
        if (packet.button1_press)
            event->type = TW_BUTTON1_PRESS;
        else if (packet.button2_press)
            event->type = TW_BUTTON2_PRESS;
        else if (packet.button3_press)
            event->type = TW_BUTTON3_PRESS;
        else if (packet.button1_release)
            event->type = TW_BUTTON1_RELEASE;
        else if (packet.button2_release)
            event->type = TW_BUTTON2_RELEASE;
        else if (packet.button3_release)
            event->type = TW_BUTTON3_RELEASE;
        if (packet.dx || packet.dy)
            event->type |= TW_MOTION;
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

void tw_tdisplay_mouse_pointer(tw_term_t * terminal)
{
    int mouse_line = TW_TMOUSE_LINE(terminal),
        mouse_col = TW_TMOUSE_COL(terminal), curline, curcol;
    int save_modes, save_fg, save_bg, use_attr, fg = TW_WHITE, bg = TW_BLACK, modes;

    if (!terminal->mouse_pointer_visible)
        return;

    /*
     * Maybe should use lower level move than tw_tmove_to 
     */
    TW_TFIND_CURSOR(terminal, curline, curcol);
    if ((TW_TCUR_LINE(terminal) != mouse_line)
        || (TW_TCUR_COL(terminal) != mouse_col))
        tw_tmove_to(terminal, mouse_line, mouse_col);
    modes = TW_TMODES(terminal, mouse_line, mouse_col);
    if (TW_TCOLOR_TERM(terminal))
    {
        fg = TW_TFOREGROUND(terminal, mouse_line, mouse_col);
        bg = TW_TBACKGROUND(terminal, mouse_line, mouse_col);
        use_attr = (fg == TW_WHITE) && (bg == TW_BLACK);
    } else
        use_attr = 1;

    if (use_attr)
    {
        save_modes = TW_TCUR_MODES(terminal);
        if (TW_TCOLOR_TERM(terminal))
        {
            if (TW_TCUR_FOREGROUND(terminal) != TW_WHITE)
                tw_tset_foreground(terminal, TW_WHITE);
            if (TW_TCUR_BACKGROUND(terminal) != TW_BLACK)
                tw_tset_background(terminal, TW_BLACK);
        }
        if (modes & TW_MODE_REVERSE)
            tw_tset_modes(terminal, TW_MODE_NORMAL | (modes & TW_MODE_ACS));
        else
            tw_tset_modes(terminal, TW_MODE_REVERSE | (modes & TW_MODE_ACS));

        /*
         * Display on screen without changing attributes in image 
         */
        putc(TW_TCHAR(terminal, mouse_line, mouse_col), terminal->fpout);

        tw_tset_modes(terminal, save_modes);
    } else
    {
        save_fg = TW_TCUR_FOREGROUND(terminal);
        save_bg = TW_TCUR_BACKGROUND(terminal);
        tw_tset_foreground(terminal, bg);
        tw_tset_background(terminal, fg);
        tw_tset_modes(terminal, modes & TW_MODE_ACS);

        putc(TW_TCHAR(terminal, mouse_line, mouse_col), terminal->fpout);

        tw_tset_foreground(terminal, save_fg);
        tw_tset_background(terminal, save_bg);
    }
    tw_tmove_to(terminal, curline, curcol);
}


/************************************************************************
 * Author: Jason Bacon
 * Description:
 * Arguments:
 * Return values:
 * Date:
 * Modifications:
 ************************************************************************/

void tw_terase_mouse_pointer(tw_term_t * terminal, int mouse_line, int mouse_col)
{
    int curline, curcol;
    int save_modes, save_fg, save_bg, use_attr, fg = TW_WHITE, bg = TW_BLACK;

    if (!terminal->mouse_pointer_visible)
        return;

    /*
     * Maybe should use lower level move than tw_tmove_to 
     */
    if (TW_TCOLOR_TERM(terminal))
    {
        fg = TW_TFOREGROUND(terminal, mouse_line, mouse_col);
        bg = TW_TBACKGROUND(terminal, mouse_line, mouse_col);
        use_attr = (fg == TW_WHITE) && (bg == TW_BLACK);
    } else
        use_attr = 1;

    TW_TFIND_CURSOR(terminal, curline, curcol);
    if ((curline != mouse_line) || (curcol != mouse_col))
        tw_tmove_to(terminal, mouse_line, mouse_col);

    if (use_attr)
    {
        save_modes = TW_TCUR_MODES(terminal);
        if (TW_TCOLOR_TERM(terminal))
        {
            if (TW_TCUR_FOREGROUND(terminal) != TW_WHITE)
                tw_tset_foreground(terminal, TW_WHITE);
            if (TW_TCUR_BACKGROUND(terminal) != TW_BLACK)
                tw_tset_background(terminal, TW_BLACK);
        }
        tw_tset_modes(terminal, TW_TMODES(terminal, mouse_line, mouse_col));

        /*
         * Display on screen without changing attributes in image 
         */
        putc(TW_TCHAR(terminal, mouse_line, mouse_col), terminal->fpout);

        tw_tset_modes(terminal, save_modes);
    } else
    {
        save_fg = TW_TCUR_FOREGROUND(terminal);
        save_bg = TW_TCUR_BACKGROUND(terminal);
        tw_tset_foreground(terminal, fg);
        tw_tset_background(terminal, bg);
        tw_tset_modes(terminal, TW_TMODES(terminal, mouse_line, mouse_col));

        /*
         * Display on screen without changing attributes in image 
         */
        putc(TW_TCHAR(terminal, mouse_line, mouse_col), terminal->fpout);

        tw_tset_foreground(terminal, save_fg);
        tw_tset_background(terminal, save_bg);
    }
    tw_tmove_to(terminal, curline, curcol);
}


/************************************************************************
 * Author: Jason Bacon
 * Description:
 * Arguments:
 * Return values:
 * Date:
 * Modifications:
 ************************************************************************/

void tw_update_pos(int d, int *pos, int max)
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
