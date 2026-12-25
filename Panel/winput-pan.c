#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <xtend/string.h>       // strlcpy() on Linux
#include "twintk.h"

void tw_pgoto_field(tw_win_t * win, tw_pfield_t * field, int original_mode)
{
    tw_wmove_to(win, (field)->line, (field)->col + strlen((field)->prompt));
    if (!TW_TNO_COLOR_VIDEO(win->terminal, TW_NCV_BOLD))
    {
        TW_WSET_MODES(win, original_mode | TW_MODE_BOLD);
    }
    TW_TCURSOR_NORMAL(win->terminal);
}


int tw_pinput_panel(tw_win_t * win, tw_panel_t * panel, int help_line)
{
    int c, c2, ch, nfields = panel->count;
    char *help;
    int original_mode = TW_WCUR_MODES(win);
    tw_event_t event;
    int *menu_str_link = (int *)malloc(nfields * sizeof(int));
    tw_pfield_t *fields = panel->fields;

    /*
     * Go into cbreak mode for input session 
     */
    tw_tpush_tty(win->terminal);
    tw_tcbreak_mode(win->terminal);

    /*
     * Display current data in fields 
     */
    tw_pprint_current(win, fields, nfields);

    /*
     * Display help string 
     */
    help = "Move: (Arrows or TAB),  [ OK ] (Enter),  [ Cancel ] (Esc)";
    tw_wprint_center(win, help_line, help);

    /*
     * Initialize fields 
     */
    tw_pinit_fields(fields, menu_str_link, nfields);

    /*
     * Input new data 
     */
    c = 0;
    do
    {
        TW_TCURSOR_INVISIBLE(win->terminal);
        TW_WSET_MODES(win, original_mode);

        /*
         * Print help message 
         */
        tw_wmove_to(win, help_line - 1, 1);
        tw_wblank_field(win,
            (int)(TW_WCOLS(win) - strlen(fields[c].help) - 1) >> 1);
        tw_wprint_center(win, help_line - 1, fields[c].help);
        tw_wblank_field(win,
            (int)(TW_WCOLS(win) - strlen(fields[c].help) - 1) >> 1);

        if (fields[c].data_type != TW_PMENU)
            tw_pgoto_field(win, fields + c, original_mode);
        switch (fields[c].data_type)
        {
        case TW_PSTRING:
            tw_wget_string(win, fields[c].temp_data.string_ptr,
                fields[c].string_len, fields[c].field_len,
                fields[c].string_type, &event);
            break;
        case TW_PSHORT:
            *fields[c].temp_data.short_ptr = (short)tw_wget_int(win,
                (long)*fields[c].temp_data.short_ptr,
                fields[c].short_min, fields[c].short_max, 10, &event);
            break;
        case TW_PINT:
            *fields[c].temp_data.int_ptr = (int)tw_wget_int(win,
                (long)*fields[c].temp_data.int_ptr,
                fields[c].int_min, fields[c].int_max, 10, &event);
            break;
        case TW_PUINT:
            *fields[c].temp_data.int_ptr = (int)tw_wget_uint(win,
                (long)*fields[c].temp_data.uint_ptr,
                fields[c].uint_min, fields[c].uint_max, 10, &event);
            break;
        case TW_PLONG:
            *fields[c].temp_data.long_ptr = tw_wget_int(win,
                *fields[c].temp_data.long_ptr,
                fields[c].long_min, fields[c].long_max, 10, &event);
            break;
        case TW_PENUM:
            ch = tw_wget_enum(win, fields[c].temp_data.string_ptr,
                fields[c].enum_list, fields[c].string_len, &event);
            break;
        case TW_PMENU:
            ch = tw_wget_menu(fields[c].win, fields[c].temp_data.string_ptr,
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
                tw_pgoto_field(win, fields + c2, original_mode);
                tw_wblank_field(win, fields[c2].field_len);
                tw_wputs(win, fields[c2].temp_data.string_ptr);
            }
            if (ch == TW_KEY_MOUSE)
            {
                event.mouse_line +=
                    (TW_WSCREEN_LINE(fields[c].win) - TW_WSCREEN_LINE(win));
                event.mouse_col +=
                    (TW_WSCREEN_COL(fields[c].win) - TW_WSCREEN_COL(win));
            }
            break;
        case TW_PFLOAT:
            *fields[c].temp_data.float_ptr = tw_wget_float(win,
                *fields[c].temp_data.float_ptr,
                fields[c].float_min, fields[c].float_max, &event);
            break;
        case TW_PDOUBLE:
            *fields[c].temp_data.double_ptr = tw_wget_double(win,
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
        case TW_KEY_UP:           /* Go to previous field */
            c = ((c - 1) + nfields) % nfields;
            break;
        case TW_KEY_ENTER:        /* Go to next field */
        case '\n':
        case '\r':
            ch = TW_WINPUT_DONE;
            break;
        case '\033':
            ch = TW_WINPUT_CANCEL;
            break;
        case TW_KEY_DOWN:
        case '\t':
            c = (c + 1) % nfields;
            break;
        case TW_KEY_MOUSE:
            if (event.type != TW_BUTTON1_PRESS)
                break;
            ch = tw_pmouse_event(win, fields, &event, help, help_line,
                nfields, ch, &c);
            break;
        default:
            break;
        }
    } while ((ch != TW_WINPUT_DONE) && (ch != TW_WINPUT_CANCEL));

    if (ch == TW_WINPUT_DONE)
        tw_pcopy_data(fields, nfields, menu_str_link);
    tw_pfree_temp_fields(fields, nfields);

    TW_WSET_MODES(win, original_mode);
    tw_tpop_tty(win->terminal);
    free(menu_str_link);
    return c | (ch << 8);       /* Return the field # existed from */
}


void tw_pinit_fields(tw_pfield_t fields[], int menu_str_link[], int nfields)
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
        case TW_PMENU:
            for (c2 = 0; c2 < nfields; ++c2)
                if ((fields[c2].data_type == TW_PSTRING) &&
                    (fields[c2].data.string_ptr == fields[c].data.string_ptr))
                    menu_str_link[c] = c2;
        case TW_PSTRING:
        case TW_PENUM:
            fields[c].temp_data.string_ptr =
                TW_MALLOC(fields[c].string_len + 1, char);
            strlcpy(fields[c].temp_data.string_ptr,
                fields[c].data.string_ptr, fields[c].string_len);
            break;
        case TW_PLONG:
            fields[c].temp_data.long_ptr = TW_MALLOC(1, long);

            *fields[c].temp_data.long_ptr = *fields[c].data.long_ptr;
            break;
        case TW_PINT:
            fields[c].temp_data.int_ptr = TW_MALLOC(1, int);

            *fields[c].temp_data.int_ptr = *fields[c].data.int_ptr;
            break;
        case TW_PUINT:
            fields[c].temp_data.uint_ptr = TW_MALLOC(1, unsigned int);

            *fields[c].temp_data.uint_ptr = *fields[c].data.uint_ptr;
            break;
        case TW_PSHORT:
            fields[c].temp_data.short_ptr = TW_MALLOC(1, short);

            *fields[c].temp_data.short_ptr = *fields[c].data.short_ptr;
            break;
        case TW_PFLOAT:
            fields[c].temp_data.float_ptr = TW_MALLOC(1, float);

            *fields[c].temp_data.float_ptr = *fields[c].data.float_ptr;
            break;
        case TW_PDOUBLE:
            fields[c].temp_data.double_ptr = TW_MALLOC(1, double);

            *fields[c].temp_data.double_ptr = *fields[c].data.double_ptr;
            break;
        case TW_PCHAR:
        case TW_PUCHAR:
        case TW_PUSHORT:
        case TW_PULONG:
        case TW_PLONG_LONG:
        case TW_PULONG_LONG:
        case TW_PLONG_DOUBLE:
            break;
        }
    }
}


// FIXME: Does this belong in Panel?
int  tw_pmouse_event(tw_win_t * win, tw_pfield_t fields[], tw_event_t * event, char *help,
    int help_line, int nfields, int ch, int *c)
{
    int done_col, cancel_col, c2;

    /*
     * Clicked on "Done" or "Cancel"? 
     */
    done_col = TW_WCENTER_STRING_COL(win, help) + strstr(help, "[ OK ]") - help;
    cancel_col =
        TW_WCENTER_STRING_COL(win, help) + strstr(help, "[ Cancel ]") - help;
    if (event->mouse_line == help_line)
    {
        if ((event->mouse_col >= done_col) &&
            (event->mouse_col < done_col + 6))
            ch = TW_WINPUT_DONE;        /* Done */
        else if ((event->mouse_col >= cancel_col) &&
            (event->mouse_col < cancel_col + 10))
            ch = TW_WINPUT_CANCEL;      /* Done */
    } else                      /* Didn't click done or cancel */
    {
        for (c2 = 0; c2 < nfields; ++c2)
        {
            if (fields[c2].data_type == TW_PMENU)
            {
                if (tw_wmouse_in_win(fields[c2].win, win, event))
                {
                    /*
                     * Set field number to go to menu field 
                     */
                    *c = c2;

                    /*
                     * Adjust coordinates of event to menu window 
                     */
                    event->mouse_line += TW_WSCREEN_LINE(win) -
                        TW_WSCREEN_LINE(fields[c2].win);
                    event->mouse_col += TW_WSCREEN_COL(win) -
                        TW_WSCREEN_COL(fields[c2].win);
                    event->value = TW_WCLICK_MENU;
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


void tw_pcopy_data(tw_pfield_t fields[], int nfields, int menu_str_link[])
{
    int c, c2;

    for (c = 0; c < nfields; ++c)
    {
        switch (fields[c].data_type)
        {
        case TW_PSTRING:
        case TW_PENUM:
        case TW_PMENU:
            if ((c2 = menu_str_link[c]) >= 0)
                strlcpy(fields[c].data.string_ptr,
                    fields[c2].temp_data.string_ptr, fields[c].string_len);
            else
                strlcpy(fields[c].data.string_ptr,
                    fields[c].temp_data.string_ptr, fields[c].string_len);
            break;
        case TW_PLONG:
            *fields[c].data.long_ptr = *fields[c].temp_data.long_ptr;
            break;
        case TW_PINT:
            *fields[c].data.int_ptr = *fields[c].temp_data.int_ptr;
            break;
        case TW_PUINT:
            *fields[c].data.uint_ptr = *fields[c].temp_data.uint_ptr;
            break;
        case TW_PSHORT:
            *fields[c].data.short_ptr = *fields[c].temp_data.short_ptr;
            break;
        case TW_PDOUBLE:
            *fields[c].data.double_ptr = *fields[c].temp_data.double_ptr;
            break;
        case TW_PFLOAT:
            *fields[c].data.float_ptr = *fields[c].temp_data.float_ptr;
            break;
        case TW_PCHAR:
        case TW_PUCHAR:
        case TW_PUSHORT:
        case TW_PULONG:
        case TW_PLONG_LONG:
        case TW_PULONG_LONG:
        case TW_PLONG_DOUBLE:
            break;
        }
    }
}


void tw_pfree_temp_fields(tw_pfield_t fields[], int nfields)
{
    int c;

    /*
     * It's a union, so string_ptr == int_ptr == ... 
     */
    for (c = 0; c < nfields; ++c)
        free(fields[c].temp_data.string_ptr);
}
