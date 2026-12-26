/*********************************************************************
* Add the character sequence "new_str" to array of sequences "seq"
* Each sequence consists of a string and a value.  The twt_st_get_seq()     
* function will find the string and return the value associated
* with it.  Strings are stored in sorted order for efficient lookup
* by twt_st_get_seq().
**********************************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <xtend/string.h>       // xt_strviscpy()
#include "twintk-term.h"

int twt_st_add_seq(twt_sequ_t seq_table[], char new_str[], int value, int max_seq)
{
    int s, c, diff = 1;
    static int count = 0;
    unsigned char temp[128];

    if (new_str == NULL)
        return (TWT_NULL_SEQ_STR);

    /*
     * Room left in array? 
     */
    if (count == max_seq)
        return (TWT_SEQ_TABLE_FULL);

    /*
     * Mark current end of array for the loop that follows 
     */
    seq_table[count].string = NULL;

    /*
     * Find correct spot for new sequence 
     */
    for (s = 0; (s < count) &&
        ((diff = strcmp(seq_table[s].string, new_str)) > 0); ++s)
        ;

    /*
     * Insert new sequence 
     */
    if ((diff < 0) || (s == count))
    {
        /*
         * char    temp[101];
         * 
         * xt_strviscpy(temp,new_str,100);
         * printf("Adding %s at position %d\r\n",temp,s);
         */
        for (c = count; c > s; --c)
        {
            seq_table[c].string = seq_table[c - 1].string;
            seq_table[c].value = seq_table[c - 1].value;
        }
        seq_table[s].string = strdup(new_str);
        seq_table[s].value = value;
        seq_table[++count].string = NULL;
        return (0);
    }
    xt_strviscpy(temp, (unsigned char *)new_str, 127);
    /*
     * fprintf(stderr,"twt_st_add_seq(): Warning: Sequence %s, key %d collided with existing key %d.\n",
     * new_str, value, seq_table[s].value);
     */
    return (TWT_SEQ_COLLISION);     /* Diff == 0 (collision) */
}
