#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include <xtend/string.h>       // strlcpy() on Linux
#include "twintk-term.h"

#define BUFFER_LEN  256

#ifdef __STDC__
char *tw_tparm(char *string, ...)
#else
char *tw_tparm(string)
	char *string;
#endif

{
    int len, number, level, x, y, stack_index = 0, i;
    tw_stack_frame_t stack[TW_STACK_SIZE];
    static char buffer[BUFFER_LEN];     /* Must be static - address returned */
    static int param[10];
    static char *bufptr;
    static int variable[26];
    va_list list;
    char *p;

    va_start(list, string);
    for (i = 0; i < 10; ++i)
    {
	param[i] = va_arg(list, int);
    }
    va_end(list);

#ifdef TRACE
    if (_tracing)
	_tracef("tw_tparm(%s,%d,%d,%d,%d,%d,%d,%d,%d,%d) called",
            string, param[0], param[1], param[2], param[3],
            param[4], param[5], param[6], param[7], param[8]);
#endif

    bufptr = buffer;

    while (*string != '\0')
    {
	if (*string != '%')
	    *(bufptr++) = *string;
	else
	{
	    string++;
	    switch (*string)
	    {
	    case '%':
		*(bufptr++) = '%';
		break;

	    case 'd':
		snprintf(bufptr, BUFFER_LEN - (bufptr - buffer), "%d", TW_NPOP());
		bufptr += strlen(bufptr);
		break;

	    case '0':
		string++;
		len = *string;
		if ((len == '2' || len == '3') && *++string == 'd')
		{
		    if (len == '2')
			snprintf(bufptr, BUFFER_LEN - (bufptr - buffer),
		            "%02d", TW_NPOP());
		    else
			snprintf(bufptr, BUFFER_LEN - (bufptr - buffer),
		            "%03d", TW_NPOP());

		    bufptr += strlen(bufptr);
		}
		break;

	    case '2':
		string++;
		if (*string == 'd')
		{
		    snprintf(bufptr, BUFFER_LEN - (bufptr - buffer),
		        "%2d", TW_NPOP());
		    bufptr += strlen(bufptr);
		}
		break;

	    case '3':
		string++;
		if (*string == 'd')
		{
		    snprintf(bufptr, BUFFER_LEN - (bufptr - buffer),
		        "%3d", TW_NPOP());
		    bufptr += strlen(bufptr);
		}
		break;

	    case 'c':
		number = TW_NPOP();
		/*
		 * Escape special chars for tw_traw_print() 
		 */
		if ((number == '$') || (number == '\\') || (number == 0))
		    *(bufptr++) = '\\';
		*(bufptr++) = (char)number;
		break;

	    case 's':
		if ((p = TW_SPOP()) != NULL)
		{
		    strlcpy(bufptr, p, BUFFER_LEN - (bufptr - buffer));
		    bufptr += strlen(bufptr);
		}
		break;

	    case 'p':
		string++;
		if (isdigit(*string))
		{
		    TW_NPUSH(param[*string - '1']);
		}
		break;

	    case 'P':
		string++;
		if (islower(*string))
		    variable[*string - 'a'] = TW_NPOP();
		break;

	    case 'g':
		string++;
		if (islower(*string))
		    TW_NPUSH(variable[*string - 'a']);
		break;

	    case '\'':
		string++;
		TW_NPUSH(*string);
		string++;
		break;

	    case '{':
		number = 0;
		string++;
		while (isdigit(*string))
		{
		    number = number * 10 + *string - '0';
		    string++;
		}
		TW_NPUSH(number);
		break;

	    case '+':
		x = TW_NPOP();
		y = TW_NPOP();
		TW_NPUSH(x + y);
		break;

	    case '-':
		y = TW_NPOP();     /* Order of eval unpredictable */
		x = TW_NPOP();     /* so pop each in separate statement */
		TW_NPUSH(x - y);
		break;

	    case '*':
		x = TW_NPOP();
		y = TW_NPOP();
		TW_NPUSH(x * y);
		break;

	    case '/':
		y = TW_NPOP();
		x = TW_NPOP();
		TW_NPUSH(x / y);
		break;

	    case 'm':
		y = TW_NPOP();
		x = TW_NPOP();
		TW_NPUSH(x % y);
		break;

	    case '&':
		// FIXME: Why was this using *?
		x = TW_NPOP();
		y = TW_NPOP();
		TW_NPUSH(x & y);
		break;

	    case '|':
		x = TW_NPOP();
		y = TW_NPOP();
		TW_NPUSH(x | y);
		break;

	    case '^':
		x = TW_NPOP();
		y = TW_NPOP();
		TW_NPUSH(x ^ y);
		break;

	    case '=':
		y = TW_NPOP();
		x = TW_NPOP();
		TW_NPUSH(x == y);
		break;

	    case '<':
		y = TW_NPOP();
		x = TW_NPOP();
		TW_NPUSH(x < y);
		break;

	    case '>':
		y = TW_NPOP();
		x = TW_NPOP();
		TW_NPUSH(x > y);
		break;

	    case '!':
		number = TW_NPOP();
		TW_NPUSH(!number);
		break;

	    case '~':
		number = TW_NPOP();
		TW_NPUSH(~number);
		break;

	    case 'i':
		param[0]++;
		param[1]++;
		break;

	    case '?':
		break;

	    case 't':
		x = TW_NPOP();
		if (x)
		{
		    /*
		     * do nothing; keep executing 
		     */
		} else
		{
		    /*
		     * scan forward for %e or %; at level zero 
		     */
		    string++;
		    level = 0;
		    while (*string)
		    {
			if (*string == '%')
			{
			    string++;
			    if (*string == '?')
				level++;
			    else if (*string == ';')
			    {
				if (level > 0)
				    level--;
				else
				    break;
			    } else if (*string == 'e' && level == 0)
				break;
			}

			if (*string)
			    string++;
		    }
		}
		break;

	    case 'e':
		/*
		 * scan forward for a %; at level zero 
		 */
		string++;
		level = 0;
		while (*string)
		{
		    if (*string == '%')
		    {
			string++;
			if (*string == '?')
			    level++;
			else if (*string == ';')
			{
			    if (level > 0)
				level--;
			    else
				break;
			}
		    }

		    if (*string)
			string++;
		}
		break;

	    case ';':
		break;

	    default:
		break;


	    }                   /* endswitch (*string) */
	}                       /* endelse (*string == '%') */

	if (*string == '\0')
	    break;

	string++;
    }                           /* endwhile (*string) */

    *bufptr = '\0';
    return (buffer);
}
