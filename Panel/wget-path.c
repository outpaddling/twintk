#include <string.h>
#include <fnmatch.h>
#include <unistd.h>
#include <limits.h>             // PATH_MAX on SunOS
#include <sys/stat.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/param.h>
#include <xtend/string.h>       // strlcpy() on Linux
#include "twintk.h"

/****************************************************
 * List files matching filespec and enter a filename
 ****************************************************/

int twp_get_pathname(tww_win_t * win, char *file_name, char *file_spec)
{
    tww_win_t *names_win, *dirs_win;
    twp_panel_t panel = TWP_PANEL_INIT;
    char old_file_spec[TWP_SPEC_LEN + 1] = "",
        old_dir[PATH_MAX + 1] = "",
        current_dir[PATH_MAX + 1] = "",
        request_dir[PATH_MAX + 1] = "",
        temp_name[PATH_MAX + 1] = "",
        menu_request_dir[PATH_MAX + 1] = "",
        *file_names[TWP_MAX_FILENAMES + 1],
        *dir_names[TWP_MAX_FILENAMES + 1], **p;
    int dir_spec_changed, file_spec_changed, last_field, status;

    if (getcwd(current_dir, PATH_MAX - 1) == NULL)
    {
        /*
         * sprintw(2,TWP_ST_LEN,"Cannot determine current working directory.");
         */
        return TWW_INPUT_CANCEL;
    }
    strlcpy(old_dir, current_dir, PATH_MAX);

    /*
     * Create subwindows with same attributes, minus drop tw_shadows 
     */
    names_win = tww_sub_win(win, TWW_LINES(win) - 8,
        TWW_COLS(win) - 20, 1, 1, TWI_NO_AUTO_SCROLL);
    dirs_win = tww_sub_win(win, TWW_LINES(win) - 8, 18, 1,
        TWW_COLS(win) - 19, TWI_NO_AUTO_SCROLL);
    /*
     * Give subwindows the same default attributes as the main window 
     */
    names_win->normal = win->normal;
    dirs_win->normal = win->normal;
    names_win->highlight = win->highlight;
    dirs_win->highlight = win->highlight;

    /*
     * Set up scroll bars 
     */
    TWW_NEW_BOTTOM_SCROLL_BAR(names_win);
    TWW_NEW_BOTTOM_SCROLL_BAR(dirs_win);

    TWW_SET_BORDER(win, TWW_BORDER(win));
    TWW_SET_BORDER(names_win, TWW_BORDER(win));
    TWW_SET_BORDER(dirs_win, TWW_BORDER(win));
    if (TWT_COLOR_TERM(win->terminal) && !TWW_NO_COLOR(win))
    {
        tww_set_foreground(win, TWW_CUR_FOREGROUND(win));
        tww_set_background(win, TWW_CUR_BACKGROUND(win));
        tww_set_foreground(names_win, TWW_CUR_FOREGROUND(win));
        tww_set_background(names_win, TWW_CUR_BACKGROUND(win));
        tww_set_foreground(dirs_win, TWW_CUR_FOREGROUND(win));
        tww_set_background(dirs_win, TWW_CUR_BACKGROUND(win));
    } else if (TWT_HAS_REVERSE_MODE(win->terminal))
    {
        TWW_SET_MODES(win, TWC_MODE_REVERSE);
        TWW_SET_MODES(names_win, TWC_MODE_REVERSE);
        TWW_SET_MODES(dirs_win, TWC_MODE_REVERSE);
    } else
    {
        TWW_SET_MODES(win, TWC_MODE_HIGHLIGHT);
        TWW_SET_MODES(names_win, TWC_MODE_HIGHLIGHT);
        TWW_SET_MODES(dirs_win, TWC_MODE_HIGHLIGHT);
    }
    twi_clear_image(&win->image);
    /*
     * twi_clear_image(&names_win->image);
     * twi_clear_image(&dirs_win->image);
     */

    /*
     * Get file_name 
     */
    *file_name = '\0';
    do
    {
        TWP_RESET_PANEL(&panel);

        /*
         * List files in current directory 
         */
        strlcpy(request_dir, current_dir, PATH_MAX);
        twp_init_string(&panel, TWW_LINES(win) - 6, 3, PATH_MAX,
            TWW_COLS(win) - 18, TWC_VERBATIM, "Filename? ",
            "Enter the name of the file to load.", temp_name);
        twp_init_menu(&panel, names_win, PATH_MAX,
            file_names,
            "Use arrows to move, <Ctrl>+d to open file, TAB to exit menu.",
            temp_name);
        twp_init_menu(&panel, dirs_win, PATH_MAX, dir_names,
            "Use arrows to move, <Ctrl>+d to open directory, TAB to exit menu.",
            menu_request_dir);
        twp_init_string(&panel, TWW_LINES(win) - 7, 3, PATH_MAX, 30,
            TWC_VERBATIM, "Directory? ",
            "Enter a full or relative directory name, then type <Ctrl>+d.",
            request_dir);
        twp_init_string(&panel, TWW_LINES(win) - 7, 46, TWP_SPEC_LEN,
            TWW_COLS(win) - 61, TWC_VERBATIM, "File spec? ",
            "Specify which files to list, then type <Ctrl>+d.", file_spec);

        /*
         * Set up file window 
         */
        if (TWW_HAS_SHADOW(win))
            tww_shadow(win);
        tww_draw_border(win);

        /*
         * Get list of matching files 
         */
        twp_list_files(file_names, file_spec, S_IFREG, TWP_MAX_FILENAMES);
        if (*file_names == NULL)
        {
            /*
             * Put a freeable name in the list for later free() calls 
             */
            *file_names = strdup("untitled");
            file_names[1] = NULL;
        }
        strlcpy(old_file_spec, file_spec, TWP_SPEC_LEN);
        *menu_request_dir = '\0';
        twp_list_files(dir_names, "*", S_IFDIR, TWP_MAX_FILENAMES);

        /*
         * Window drawing can be choppy.  Better here at the end of the
         * file listing than elsewhere 
         */
        TWW_RESTORE_WIN(win);
        TWW_FLUSH_OUT(win);

        /*
         * Invoke input panel 
         */
        status = twp_input_panel(win, &panel, TWW_LINES(win) - 3);
        last_field = TWP_LAST_FIELD(status);

        /*
         * See if user used the directory menu 
         */
        if ((panel.fields[last_field].win == dirs_win) &&
            (*menu_request_dir != '\0'))
        {
            /*
             * sprintw(2,50,"Changing request_dir to %s",menu_request_dir);
             * twt_getc(term);
             */
            strlcpy(request_dir, menu_request_dir, PATH_MAX);
        }

        file_spec_changed = strcmp(old_file_spec, file_spec);
        if ((dir_spec_changed = strcmp(current_dir, request_dir)) != 0)
        {
            if (chdir(request_dir) == -1)
            {
                /*
                 * sprintw(2,TWP_ST_LEN,"Cannot open directory \"%s\".",request_dir);
                 */
            } else
                getcwd(current_dir, PATH_MAX - 1);
        }

        /*
         * Free file and directory names 
         */
        for (p = file_names; *p != NULL; ++p)
            free(*p);
        for (p = dir_names; *p != NULL; ++p)
            free(*p);
    } while (dir_spec_changed || file_spec_changed);

    /*
     * Make sure directory hasn't changed if no new file is loaded 
     */
    if ((*temp_name == '\0') || (TWP_EXIT_KEY(status) == TWW_INPUT_CANCEL))
        chdir(old_dir);
    else
        xt_strshellcpy(file_name, temp_name, PATH_MAX);
    tww_del_win(&dirs_win);
    tww_del_win(&names_win);
    return status;
}


/**************************************************************
 * List files matching the file specification and file type
 **************************************************************/

int twp_list_files(char *names[], char *pattern, int file_type, size_t max_names)
{
    int maxlen = 0, len, c;
    DIR *dp;
    struct dirent *dir_entry;
    struct stat st;
    char **p = names, temp_pattern[TWP_SPEC_LEN + 1], *specs[TWP_MAX_SPECS];

    if ((dp = opendir(".")) != NULL)
    {
        /*
         * Separate filespecs 
         */
        strlcpy(temp_pattern, pattern, TWP_SPEC_LEN);
        specs[0] = strtok(temp_pattern, " \t");
        for (c = 1; (specs[c] = strtok(NULL, " \t")) != NULL; ++c)
            ;

        while ((dir_entry = readdir(dp)) != NULL)
        {
            /*
             * See if filename matches one of the specs 
             */
            for (c = 0; (specs[c] != NULL) &&
                fnmatch(specs[c], dir_entry->d_name, FNM_PERIOD); ++c)
                ;

            /*
             * If match found, and not a .o file, add to list
             * Force ".." in to work around PNM_PERIOD flag which would
             * rule it out otherwise. 
             */
            if ((((specs[c] != NULL) &&
                        (fnmatch("*.o", dir_entry->d_name, 0) != 0)) ||
                    (strcmp(dir_entry->d_name, "..") == 0)) &&
                (stat(dir_entry->d_name, &st) != -1) &&
                (p - names < max_names))
                if (st.st_mode & file_type)
                {
                    *p++ = strdup(dir_entry->d_name);
                    if ((len = strlen(dir_entry->d_name)) > maxlen)
                        maxlen = len;
                }
        }
        qsort(names, p - names, sizeof(char *), (int (*)())xt_strptrcmp);
        *p = NULL;
        closedir(dp);
    }
    return maxlen;
}
