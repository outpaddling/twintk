#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <xtend/string.h>       // strlcpy() on Linux
#include "twintk.h"

void twp_goto_field(tww_win_t * win, twp_field_t * field, int original_mode)
{
    tww_move_to(win, (field)->line, (field)->col + strlen((field)->prompt));
    if (!TWT_NO_COLOR_VIDEO(win->terminal, TWC_NCV_BOLD))
    {
        TWW_SET_MODES(win, original_mode | TWC_MODE_BOLD);
    }
    TWT_CURSOR_NORMAL(win->terminal);
}


int twp_input_panel(tww_win_t * win, twp_panel_t * panel, int help_line)
{
    int c, c2, ch, nfields = panel->count;
    char *help;
    int original_mode = TWW_CUR_MODES(win);
    twt_event_t event;
    int *menu_str_link = (int *)malloc(nfields * sizeof(int));
    twp_field_t *fields = panel->fields;

    /*
     * Go into cbreak mode for input session 
     */
    twt_push_tty(win->terminal);
    twt_cbreak_mode(win->terminal);

    /*
     * Display current data in fields 
     */
    twp_print_current(win, fields, nfields);

    /*
     * Display help string 
     */
    help = "Move: (Arrows or TAB),  [ OK ] (Enter),  [ Cancel ] (Esc)";
    tww_print_center(win, help_line, help);

    /*
     * Initialize fields 
     */
    twp_init_fields(fields, menu_str_link, nfields);

    /*
     * Input new data 
     */
    c = 0;
    do
    {
        TWT_CURSOR_INVISIBLE(win->terminal);
        TWW_SET_MODES(win, original_mode);

        /*
         * Print help message 
         */
        tww_move_to(win, help_line - 1, 1);
        tww_blank_field(win,
            (int)(TWW_COLS(win) - strlen(fields[c].help) - 1) >> 1);
        tww_print_center(win, help_line - 1, fields[c].help);
        tww_blank_field(win,
            (int)(TWW_COLS(win) - strlen(fields[c].help) - 1) >> 1);

        if (fields[c].data_type != TWP_MENU)
            twp_goto_field(win, fields + c, original_mode);
        switch (fields[c].data_type)
        {
        case TWP_STRING:
            tww_get_string(win, fields[c].temp_data.string_ptr,
                fields[c].string_len, fields[c].field_len,
                fields[c].string_type, &event);
            break;
        case TWP_SHORT:
            *fields[c].temp_data.short_ptr = (short)tww_get_int(win,
                (long)*fields[c].temp_data.short_ptr,
                fields[c].short_min, fields[c].short_max, 10, &event);
            break;
        case TWP_INT:
            *fields[c].temp_data.int_ptr = (int)tww_get_int(win,
                (long)*fields[c].temp_data.int_ptr,
                fields[c].int_min, fields[c].int_max, 10, &event);
            break;
        case TWP_UINT:
            *fields[c].temp_data.int_ptr = (int)tww_get_uint(win,
                (long)*fields[c].temp_data.uint_ptr,
                fields[c].uint_min, fields[c].uint_max, 10, &event);
            break;
        case TWP_LONG:
            *fields[c].temp_data.long_ptr = tww_get_int(win,
                *fields[c].temp_data.long_ptr,
                fields[c].long_min, fields[c].long_max, 10, &event);
            break;
        case TWP_ENUM:
            ch = tww_get_enum(win, fields[c].temp_data.string_ptr,
                fields[c].enum_list, fields[c].string_len, &event);
            break;
        case TWP_MENU:
            ch = tww_get_menu(fields[c].win, fields[c].temp_data.string_ptr,
                fields[c].enum_list, fields[c].string_len, &event);
            /*
             * If this menu is linked to a string field, copy 
             */
            /*
             * the new value to the string field's temp data 
             */
            if (menu_str_link[c] >= 0)
            {
                c2 = menu_str_link[c];
                strlcpy(fields[c2].temp_data.string_ptr,
                    fields[c].temp_data.string_ptr, fields[c2].string_len);
                twp_goto_field(win, fields + c2, original_mode);
                tww_blank_field(win, fields[c2].field_len);
                tww_puts(win, fields[c2].temp_data.string_ptr);
            }
            if (ch == TWT_KEY_MOUSE)
            {
                event.mouse_line +=
                    (TWW_SCREEN_LINE(fields[c].win) - TWW_SCREEN_LINE(win));
                event.mouse_col +=
                    (TWW_SCREEN_COL(fields[c].win) - TWW_SCREEN_COL(win));
            }
            break;
        case TWP_FLOAT:
            *fields[c].temp_data.float_ptr = tww_get_float(win,
                *fields[c].temp_data.float_ptr,
                fields[c].float_min, fields[c].float_max, &event);
            break;
        case TWP_DOUBLE:
            *fields[c].temp_data.double_ptr = tww_get_double(win,
                *fields[c].temp_data.double_ptr,
                fields[c].double_min, fields[c].double_max, &event);
            break;
        default:
            ch = ' ';           /* OK? */
            break;
        }

        /*
         * Return value from any above input function determines where
         * we go from here 
         */
        ch = event.value;

        switch (ch)
        {
        case 16:
        case TWT_KEY_UP:           /* Go to previous field */
            c = ((c - 1) + nfields) % nfields;
            break;
        case TWT_KEY_ENTER:        /* Go to next field */
        case '\n':
        case '\r':
            ch = TWW_INPUT_DONE;
            break;
        case '\033':
            ch = TWW_INPUT_CANCEL;
            break;
        case TWT_KEY_DOWN:
        case '\t':
            c = (c + 1) % nfields;
            break;
        case TWT_KEY_MOUSE:
            if (event.category != TWT_BUTTON1_PRESS)
                break;
            ch = twp_mouse_event(win, fields, &event, help, help_line,
                nfields, ch, &c);
            break;
        default:
            break;
        }
    } while ((ch != TWW_INPUT_DONE) && (ch != TWW_INPUT_CANCEL));

    if (ch == TWW_INPUT_DONE)
        twp_copy_data(fields, nfields, menu_str_link);
    twp_free_temp_fields(fields, nfields);

    TWW_SET_MODES(win, original_mode);
    twt_pop_tty(win->terminal);
    free(menu_str_link);
    return c | (ch << 8);       /* Return the field # existed from */
}


void twp_init_fields(twp_field_t fields[], int menu_str_link[], int nfields)
{
    int c, c2;

    /*
     * sprintw(2,50,"Init_fields: nfields = %d",nfields);
     * getchar();
     */
    for (c = 0; c < nfields; ++c)
    {
        menu_str_link[c] = -1;

        /*
         * Allocate temp space 
         */
        switch (fields[c].data_type)
        {
        case TWP_MENU:
            for (c2 = 0; c2 < nfields; ++c2)
                if ((fields[c2].data_type == TWP_STRING) &&
                    (fields[c2].data.string_ptr == fields[c].data.string_ptr))
                    menu_str_link[c] = c2;
        case TWP_STRING:
        case TWP_ENUM:
            fields[c].temp_data.string_ptr =
                TWC_MALLOC(fields[c].string_len + 1, char);
            strlcpy(fields[c].temp_data.string_ptr,
                fields[c].data.string_ptr, fields[c].string_len);
            break;
        case TWP_LONG:
            fields[c].temp_data.long_ptr = TWC_MALLOC(1, long);

            *fields[c].temp_data.long_ptr = *fields[c].data.long_ptr;
            break;
        case TWP_INT:
            fields[c].temp_data.int_ptr = TWC_MALLOC(1, int);

            *fields[c].temp_data.int_ptr = *fields[c].data.int_ptr;
            break;
        case TWP_UINT:
            fields[c].temp_data.uint_ptr = TWC_MALLOC(1, unsigned int);

            *fields[c].temp_data.uint_ptr = *fields[c].data.uint_ptr;
            break;
        case TWP_SHORT:
            fields[c].temp_data.short_ptr = TWC_MALLOC(1, short);

            *fields[c].temp_data.short_ptr = *fields[c].data.short_ptr;
            break;
        case TWP_FLOAT:
            fields[c].temp_data.float_ptr = TWC_MALLOC(1, float);

            *fields[c].temp_data.float_ptr = *fields[c].data.float_ptr;
            break;
        case TWP_DOUBLE:
            fields[c].temp_data.double_ptr = TWC_MALLOC(1, double);

            *fields[c].temp_data.double_ptr = *fields[c].data.double_ptr;
            break;
        case TWP_CHAR:
        case TWP_UCHAR:
        case TWP_USHORT:
        case TWP_ULONG:
        case TWP_LONG_LONG:
        case TWP_ULONG_LONG:
        case TWP_LONG_DOUBLE:
            break;
        }
    }
}


// FIXME: Does this belong in Panel?
int  twp_mouse_event(tww_win_t * win, twp_field_t fields[], twt_event_t * event, char *help,
    int help_line, int nfields, int ch, int *c)
{
    int done_col, cancel_col, c2;

    /*
     * Clicked on "Done" or "Cancel"? 
     */
    done_col = TWW_CENTER_STRING_COL(win, help) + strstr(help, "[ OK ]") - help;
    cancel_col =
        TWW_CENTER_STRING_COL(win, help) + strstr(help, "[ Cancel ]") - help;
    if (event->mouse_line == help_line)
    {
        if ((event->mouse_col >= done_col) &&
            (event->mouse_col < done_col + 6))
            ch = TWW_INPUT_DONE;        /* Done */
        else if ((event->mouse_col >= cancel_col) &&
            (event->mouse_col < cancel_col + 10))
            ch = TWW_INPUT_CANCEL;      /* Done */
    } else                      /* Didn't click done or cancel */
    {
        for (c2 = 0; c2 < nfields; ++c2)
        {
            if (fields[c2].data_type == TWP_MENU)
            {
                if (tww_mouse_in_win(fields[c2].win, win, event))
                {
                    /*
                     * Set field number to go to menu field 
                     */
                    *c = c2;

                    /*
                     * Adjust coordinates of event to menu window 
                     */
                    event->mouse_line += TWW_SCREEN_LINE(win) -
                        TWW_SCREEN_LINE(fields[c2].win);
                    event->mouse_col += TWW_SCREEN_COL(win) -
                        TWW_SCREEN_COL(fields[c2].win);
                    event->value = TWW_CLICK_MENU;
                    break;
                }
            }
            /*
             * Non-menu field 
             */
            else if ((event->mouse_line == fields[c2].line) &&
                (event->mouse_col >= fields[c2].col) &&
                (event->mouse_col < fields[c2].col +
                    (int)strlen(fields[c2].prompt) + fields[c2].field_len))
            {
                *c = c2;
                break;
            }
        }
    }
    return ch;
}


void twp_copy_data(twp_field_t fields[], int nfields, int menu_str_link[])
{
    int c, c2;

    for (c = 0; c < nfields; ++c)
    {
        switch (fields[c].data_type)
        {
        case TWP_STRING:
        case TWP_ENUM:
        case TWP_MENU:
            if ((c2 = menu_str_link[c]) >= 0)
                strlcpy(fields[c].data.string_ptr,
                    fields[c2].temp_data.string_ptr, fields[c].string_len);
            else
                strlcpy(fields[c].data.string_ptr,
                    fields[c].temp_data.string_ptr, fields[c].string_len);
            break;
        case TWP_LONG:
            *fields[c].data.long_ptr = *fields[c].temp_data.long_ptr;
            break;
        case TWP_INT:
            *fields[c].data.int_ptr = *fields[c].temp_data.int_ptr;
            break;
        case TWP_UINT:
            *fields[c].data.uint_ptr = *fields[c].temp_data.uint_ptr;
            break;
        case TWP_SHORT:
            *fields[c].data.short_ptr = *fields[c].temp_data.short_ptr;
            break;
        case TWP_DOUBLE:
            *fields[c].data.double_ptr = *fields[c].temp_data.double_ptr;
            break;
        case TWP_FLOAT:
            *fields[c].data.float_ptr = *fields[c].temp_data.float_ptr;
            break;
        case TWP_CHAR:
        case TWP_UCHAR:
        case TWP_USHORT:
        case TWP_ULONG:
        case TWP_LONG_LONG:
        case TWP_ULONG_LONG:
        case TWP_LONG_DOUBLE:
            break;
        }
    }
}


void twp_free_temp_fields(twp_field_t fields[], int nfields)
{
    int c;

    /*
     * It's a union, so string_ptr == int_ptr == ... 
     */
    for (c = 0; c < nfields; ++c)
        free(fields[c].temp_data.string_ptr);
}
