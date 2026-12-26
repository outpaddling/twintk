#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <limits.h>             // PATH_MAX on SunOS
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/param.h>
#include <time.h>
#include <stdio.h>
#include <errno.h>
#include <ctype.h>
#include <xtend/string.h>       // strlcpy() on Linux
#include "twintk-term.h"


/* Endian check.  Keep parens for gcc 2.5.6 */
const short Split = 1;

#define MUST_SWAP   *( ((char *)(&Split)) + 1)

int twt_load_terminfo(char *term_name, twt_term_t * terminal)
{
    int fd = -1, bytes_read, num_strings, i;
    struct tinfo_header header;
    char ch, filename[PATH_MAX + 1], term_names[TWT_NAME_SIZE], *dir, *path,
        temp_path[PATH_MAX + 1] = "", message[PATH_MAX + 50];
    extern int errno;

    /*
     * Temp space to inhale terminfo data into 
     */
    short offset[TWT_MAX_STRINGS];  /* String offsets in str_table */
    short numbers[TWT_MAX_NUMBERS]; /* Numeric caps */
    char booleans[TWT_MAX_BOOLEANS];        /* Boolean caps */
    char *strings[TWT_MAX_STRINGS]; /* Pointers to string caps */

    /*
     * Permanent contiguous space malloc()'d for strings end to end 
     */
    char *str_table;

    /*
     * Must be fixed length static array so patch can replace with
     * potentially longer string 
     */
    static char twin_path[PATH_MAX + 1] = "No Twinpath";

    /*
     * TWINPATH env overrides built-in default 
     */
    if ((path = getenv("TWINPATH")) != NULL)
        strlcpy(temp_path, path, PATH_MAX);
    /*
     * Avoid putting "No Path" in again since patch will replace it 
     */
    else if (memcmp(twin_path, "No ", 3) != 0)
    {
        strlcpy(temp_path, twin_path, PATH_MAX);
    }

    dir = strtok(temp_path, ":");
    while ((dir != NULL) && (fd == -1))
    {
        snprintf(filename, PATH_MAX, "%s/%c/%s", dir, *term_name, term_name);
        if ((fd = open(filename, O_RDONLY, 0)) == -1)
            dir = strtok(NULL, ":");
    }

    if ((dir == NULL) || (fd == -1))
    {
        dir = TWT_TERMINFO_DIR;
        /*
         * Work around case-insensitive filesystems by putting capitalized
         * terminal names in their own subdir
         */
        if (isupper(*term_name))
            snprintf(filename, PATH_MAX, "%s/%s/CAPS/%c/%s", PREFIX, dir,
                *term_name, term_name);
        else
            snprintf(filename, PATH_MAX, "%s/%s/%c/%s", PREFIX, dir,
                *term_name, term_name);
        if ((fd = open(filename, O_RDONLY, 0)) == -1)
        {
            snprintf(message, PATH_MAX + 50, "twt_load_terminfo(): Could not open %s",
                filename);
            perror(message);
            if (errno == ENOENT)
            {
                fprintf(stderr,
                    "If you're using a non-standard terminfo directory, you may need to set the\n");
                fprintf(stderr,
                    "environment variable TWINPATH to the directory containing the entry.\n");
                fprintf(stderr,
                    "This should be done in .cshrc and any other shell init scripts.\n");
                fprintf(stderr, "Press return...");
            }
            getchar();
            return (-1);
        }
    }

    /*
     * Get header info and swap bytes if big-endian 
     */
    read(fd, &header, sizeof(header));
    if (MUST_SWAP)
    {
        header.magic = TWC_SWAP(header.magic);
        header.name_size = TWC_SWAP(header.name_size);
        header.bool_count = TWC_SWAP(header.bool_count);
        header.num_count = TWC_SWAP(header.num_count);
        header.str_count = TWC_SWAP(header.str_count);
        header.str_size = TWC_SWAP(header.str_size);
    }
    str_table = TWC_MALLOC(header.str_size, char);

    /*
     * Verify file is a terminfo binary 
     */
    if (header.magic != TWT_TERM_MAGIC)
    {
        close(fd);
        fprintf(stderr,
            "twt_load_terminfo(): Bad magic number (%o) in terminfo entry %s.\n",
            header.magic, filename);
        return (-1);
    }

    /*
     * Read terminal names 
     */
    read(fd, term_names, TWC_MIN(127, header.name_size));
    term_names[127] = '\0';
    if (header.name_size > 127)
        lseek(fd, (long)(header.name_size - 127), SEEK_CUR);

#ifdef DEBUG
    fprintf(stderr, "Names: %s\n", term_names);
#endif

    /*
     * Read booleans 
     */
    read(fd, booleans, TWC_MIN(TWT_MAX_BOOLEANS, header.bool_count));
    if (header.bool_count > TWT_MAX_BOOLEANS)
        lseek(fd, (long)(header.bool_count - TWT_MAX_BOOLEANS), SEEK_CUR);
    else
        for (i = header.bool_count; i < TWT_MAX_BOOLEANS; i++)
            booleans[i] = 0;

    if (TWC_ODD(header.name_size + header.bool_count))
        read(fd, &ch, 1);

#ifdef  DEBUG
    fprintf(stderr, "%d Booleans: (Should be all 0 or 1)\n",
        header.bool_count);
    for (i = 0; i < header.bool_count; ++i)
        fprintf(stderr, "%d ", booleans[i]);
#endif

    /*
     * Read numbers 
     */
    read(fd, numbers, TWC_MIN(TWT_MAX_NUMBERS, header.num_count) * 2);
    if (MUST_SWAP)
    {
        for (i = 0; i < TWC_MIN(header.num_count, TWT_MAX_NUMBERS); i++)
            numbers[i] = TWC_SWAP(numbers[i]);
    }

    if (header.num_count > TWT_MAX_NUMBERS)
        lseek(fd, (long)(2 * (header.num_count - TWT_MAX_NUMBERS)), SEEK_CUR);
    else
        for (i = header.num_count; i < TWT_MAX_NUMBERS; i++)
            numbers[i] = -1;

#ifdef DEBUG
    fprintf(stderr, "\n%d Numbers:\n", header.num_count);
    for (i = 0; i < header.num_count; ++i)
        fprintf(stderr, "%d ", numbers[i]);
#endif

    /*
     * Read string offsets 
     */
    num_strings = TWC_MIN(TWT_MAX_STRINGS, header.str_count);
#ifdef DEBUG
    fprintf(stderr, "Reading %d strings...\n", header.str_count);
#endif
    bytes_read = read(fd, offset, sizeof(*offset) * num_strings);
    if (bytes_read <= 0)
    {
        fprintf(stderr, "twt_load_terminfo(): Could not read strings.\n");
        close(fd);
        return (-1);
    }

    if (MUST_SWAP)
    {
        for (i = 0; i < bytes_read / 2; i++)
        {
            offset[i] = TWC_SWAP(offset[i]);
            strings[i] = (offset[i] == -1) ? NULL : str_table + offset[i];
        }
    } else
    {
        for (i = 0; i < bytes_read / 2; i++)
            strings[i] = (offset[i] == -1) ? NULL : str_table + offset[i];
    }

    if (header.str_count > TWT_MAX_STRINGS)
        lseek(fd, (long)(2 * (header.str_count - TWT_MAX_STRINGS)), SEEK_CUR);
    else
        for (i = header.str_count; i < TWT_MAX_STRINGS; i++)
            strings[i] = NULL;

#ifdef DEBUG
#endif

    /*
     * Read and check string table 
     */
    bytes_read = read(fd, str_table, header.str_size);
    close(fd);
    if (bytes_read != header.str_size)
    {
        fprintf(stderr, "twt_load_terminfo(): Error reading string table.\n");
        return (-1);
    }

#ifdef DEBUG
    fprintf(stderr, "\n%d Strings:\n", header.str_count);
    for (i = 0; i < header.str_count; ++i)
    {
        char temp[1024];

        printf("%3d=%3d ", i, offset[i]);
        *temp = '\0';
        xt_strviscpy((unsigned char *)temp, (unsigned char *)strings[i], 1024);
        puts(temp);
    }
#endif

    /*
     * Assign values to named fields in twt_term_t structure 
     */
    twt_init_names(terminal, booleans, numbers, strings);
    return (0);
}
