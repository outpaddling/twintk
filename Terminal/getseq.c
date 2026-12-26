/*********************************************************************
* Read a key sequence and return an integer identifying the sequence 
* The strings and associated integer values are stored in the array
* "seq", sorted by string for fast lookup.  When a sequence is entered
* fully, the value in the same structure is returned.
**********************************************************************/

#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/time.h>
#include "twintk-term.h"

int
twt_st_get_seq(twt_sequ_t table[], int first, FILE * stream, char key_seq[],
    size_t max_len)
{
    int s, len = 1, start = 0, diff = 0, chars = 1;
    char buff[2];
    fd_set readfds;
    struct timeval timeout;

    timeout.tv_sec = 2;
    timeout.tv_usec = 0;

    key_seq[0] = first;
    while ((len < max_len) && (table[start].string != NULL) && (chars > 0))
    {
        /*
         * Skip all sequences > key_seq so far 
         */
        for (s = start; (table[s].string != NULL) &&
            ((diff = memcmp(table[s].string, key_seq, len)) > 0); ++s)
            ;

        /*
         * If match so far, see if end 
         */
        if ((table[s].string != NULL) && (diff == 0))
        {
            if (table[s].string[len] == '\0')
            {
                return (table[s].value);
            } else
            {
                FD_ZERO(&readfds);
                FD_SET(0, &readfds);
                chars = select(1, &readfds, NULL, NULL, &timeout);
                if (chars == 1)
                {
                    read(fileno(stream), buff, 1);
                    key_seq[len++] = *buff;
                    start = s;
                }
            }
        } else                  /* If no match, quit now */
        {
            key_seq[len] = '\0';
            return (TWT_UNDEFINED_KEY);
        }
    }

    /*
     * Checked every sequence in table - not found 
     */
    key_seq[len] = '\0';
    if (len == max_len)
        return TWT_SEQ_TOO_LONG;
    else
        return TWT_UNDEFINED_KEY;
}
