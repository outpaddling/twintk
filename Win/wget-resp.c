#include <string.h>
#include "twintk.h"

/************************************************
 * Get a single key stroke response and validate
 ************************************************/

int tww_get_response(tww_win_t * win, char valid[])
{
    int ch;

    /*
     * Read until a valid character is entered 
     */
    do
    {
	ch = tww_getc(win);
    } while (strchr(valid, ch) == NULL);
    return (ch);
}
