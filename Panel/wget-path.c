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

int tw_pget_pathname(tw_win_t * win, char *file_name, char *file_spec)
{
    tw_win_t *names_win, *dirs_win;
    tw_panel_t panel = TW_PPANEL_INIT;
    char old_file_spec[TW_PSPEC_LEN + 1] = "",
        old_dir[PATH_MAX + 1] = "",
        current_dir[PATH_MAX + 1] = "",
        request_dir[PATH_MAX + 1] = "",
        temp_name[PATH_MAX + 1] = "",
        menu_request_dir[PATH_MAX + 1] = "",
        *file_names[TW_PMAX_FILENAMES + 1],
        *dir_names[TW_PMAX_FILENAMES + 1], **p;
    int dir_spec_changed, file_spec_changed, last_field, status;

    if (getcwd(current_dir, PATH_MAX - 1) == NULL)
    {
        /*
         * sprintw(2,TW_PST_LEN,"Cannot determine current working directory.");
         */
        return TW_WINPUT_CANCEL;
    }
    strlcpy(old_dir, current_dir, PATH_MAX);

    /*
     * Create subwindows with same attributes, minus drop tw_shadows 
     */
    names_win = tw_wsub_win(win, TW_WLINES(win) - 8,
        TW_WCOLS(win) - 20, 1, 1, TW_IMAGE_NO_AUTO_SCROLL);
    dirs_win = tw_wsub_win(win, TW_WLINES(win) - 8, 18, 1,
        TW_WCOLS(win) - 19, TW_IMAGE_NO_AUTO_SCROLL);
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
    TW_WNEW_BOTTOM_SCROLL_BAR(names_win);
    TW_WNEW_BOTTOM_SCROLL_BAR(dirs_win);

    TW_WSET_BORDER(win, TW_WBORDER(win));
    TW_WSET_BORDER(names_win, TW_WBORDER(win));
    TW_WSET_BORDER(dirs_win, TW_WBORDER(win));
    if (TW_TCOLOR_TERM(win->terminal) && !TW_WNO_COLOR(win))
    {
        tw_wset_foreground(win, TW_WCUR_FOREGROUND(win));
        tw_wset_background(win, TW_WCUR_BACKGROUND(win));
        tw_wset_foreground(names_win, TW_WCUR_FOREGROUND(win));
        tw_wset_background(names_win, TW_WCUR_BACKGROUND(win));
        tw_wset_foreground(dirs_win, TW_WCUR_FOREGROUND(win));
        tw_wset_background(dirs_win, TW_WCUR_BACKGROUND(win));
    } else if (TW_THAS_REVERSE_MODE(win->terminal))
    {
        TW_WSET_MODES(win, TW_MODE_REVERSE);
        TW_WSET_MODES(names_win, TW_MODE_REVERSE);
        TW_WSET_MODES(dirs_win, TW_MODE_REVERSE);
    } else
    {
        TW_WSET_MODES(win, TW_MODE_HIGHLIGHT);
        TW_WSET_MODES(names_win, TW_MODE_HIGHLIGHT);
        TW_WSET_MODES(dirs_win, TW_MODE_HIGHLIGHT);
    }
    tw_clear_image(&win->image);
    /*
     * tw_clear_image(&names_win->image);
     * tw_clear_image(&dirs_win->image);
     */

    /*
     * Get file_name 
     */
    *file_name = '\0';
    do
    {
        TW_PRESET_PANEL(&panel);

        /*
         * List files in current directory 
         */
        strlcpy(request_dir, current_dir, PATH_MAX);
        tw_pinit_string(&panel, TW_WLINES(win) - 6, 3, PATH_MAX,
            TW_WCOLS(win) - 18, TW_WVERBATIM, "Filename? ",
            "Enter the name of the file to load.", temp_name);
        tw_pinit_menu(&panel, names_win, PATH_MAX,
            file_names,
            "Use arrows to move, <Ctrl>+d to open file, TAB to exit menu.",
            temp_name);
        tw_pinit_menu(&panel, dirs_win, PATH_MAX, dir_names,
            "Use arrows to move, <Ctrl>+d to open directory, TAB to exit menu.",
            menu_request_dir);
        tw_pinit_string(&panel, TW_WLINES(win) - 7, 3, PATH_MAX, 30,
            TW_WVERBATIM, "Directory? ",
            "Enter a full or relative directory name, then type <Ctrl>+d.",
            request_dir);
        tw_pinit_string(&panel, TW_WLINES(win) - 7, 46, TW_PSPEC_LEN,
            TW_WCOLS(win) - 61, TW_WVERBATIM, "File spec? ",
            "Specify which files to list, then type <Ctrl>+d.", file_spec);

        /*
         * Set up file window 
         */
        if (TW_WHAS_SHADOW(win))
            tw_wshadow(win);
        tw_wdraw_border(win);

        /*
         * Get list of matching files 
         */
        tw_plist_files(file_names, file_spec, S_IFREG, TW_PMAX_FILENAMES);
        if (*file_names == NULL)
        {
            /*
             * Put a freeable name in the list for later free() calls 
             */
            *file_names = strdup("untitled");
            file_names[1] = NULL;
        }
        strlcpy(old_file_spec, file_spec, TW_PSPEC_LEN);
        *menu_request_dir = '\0';
        tw_plist_files(dir_names, "*", S_IFDIR, TW_PMAX_FILENAMES);

        /*
         * Window drawing can be choppy.  Better here at the end of the
         * file listing than elsewhere 
         */
        TW_WRESTORE_WIN(win);
        TW_WFLUSH_OUT(win);

        /*
         * Invoke input panel 
         */
        status = tw_pinput_panel(win, &panel, TW_WLINES(win) - 3);
        last_field = TW_PLAST_FIELD(status);

        /*
         * See if user used the directory menu 
         */
        if ((panel.fields[last_field].win == dirs_win) &&
            (*menu_request_dir != '\0'))
        {
            /*
             * sprintw(2,50,"Changing request_dir to %s",menu_request_dir);
             * tw_tgetc(term);
             */
            strlcpy(request_dir, menu_request_dir, PATH_MAX);
        }

        file_spec_changed = strcmp(old_file_spec, file_spec);
        if ((dir_spec_changed = strcmp(current_dir, request_dir)) != 0)
        {
            if (chdir(request_dir) == -1)
            {
                /*
                 * sprintw(2,TW_PST_LEN,"Cannot open directory \"%s\".",request_dir);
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
    if ((*temp_name == '\0') || (TW_PEXIT_KEY(status) == TW_WINPUT_CANCEL))
        chdir(old_dir);
    else
        xt_strshellcpy(file_name, temp_name, PATH_MAX);
    tw_wdel_win(&dirs_win);
    tw_wdel_win(&names_win);
    return status;
}


/**************************************************************
 * List files matching the file specification and file type
 **************************************************************/

int tw_plist_files(char *names[], char *pattern, int file_type, size_t max_names)
{
    int maxlen = 0, len, c;
    DIR *dp;
    struct dirent *dir_entry;
    struct stat st;
    char **p = names, temp_pattern[TW_PSPEC_LEN + 1], *specs[TW_PMAX_SPECS];

    if ((dp = opendir(".")) != NULL)
    {
        /*
         * Separate filespecs 
         */
        strlcpy(temp_pattern, pattern, TW_PSPEC_LEN);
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
