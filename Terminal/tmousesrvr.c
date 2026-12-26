#if 0
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include "twintk-term.h"

int twt_open_mouse_server(twt_term_t * terminal, char *server, char *device, int type)
{
    char mouse_type[10];
    int mouse;

    /*
     * Is mouse configured? 
     */
    if (type == NO_MOUSE)
        return NO_MOUSE_DEVICE;

    /*
     * Start mouse server with output to pipe 
     */
    if (tmpnam(terminal->mouse_pipe) == NULL)
        return NO_TMPFILE;
    mkfifo(terminal->mouse_pipe, 0600);

    /*
     * Create mouse server process 
     */
    snprintf(mouse_type, 9, "%d", type);
    terminal->mouse_pid = spawnlp(P_NOWAIT, P_NOECHO, NULL,
        terminal->mouse_pipe, NULL, server, device, mouse_type, NULL);

    /*
     * Open pipe file to receive input from server 
     */
    if ((mouse = open(terminal->mouse_pipe, O_RDONLY, 0600)) != -1)
    {
        /*
         * bytes = read(mouse,buff,999);
         */
        /*
         * twt_printf(terminal,"%d bytes read.\n",bytes);
         * twt_getc(terminal);
         */
        MOUSE_TYPE(terminal->mouse) = type;
        MOUSE_FD(terminal->mouse) = mouse;
    }
    return mouse;
}


void twt_close_mouse_server(twt_term_t * terminal)
{
    if (MOUSE_FD(terminal->mouse) != -1)
    {
        close(MOUSE_FD(terminal->mouse));
        INIT_MOUSE(terminal->mouse);
        /*
         * MOUSE_FD(terminal->mouse) = -1;
         */

        /*
         * Remove pipe file 
         */
        if (*terminal->mouse_pipe != '\0')
        {
            unlink(terminal->mouse_pipe);
            *terminal->mouse_pipe = '\0';
        }

        /*
         * Kill mouse server 
         */
        if (terminal->mouse_pid != -1)
        {
            kill(terminal->mouse_pid, SIGKILL);
            terminal->mouse_pid = -1;
        }
    }
}
#endif
