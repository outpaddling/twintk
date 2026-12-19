#include <twintk.h>

int     main(int argc,char *argv[])

{
    term_t  *terminal;
    
    if ( (terminal = init_term(stdin, stdout, stderr, NULL, MOUSE_ON)) == NULL )
    {
	fprintf(stderr, "Cannot open terminal.\n");
	return 1;
    }
    
    tset_modes(terminal, TW_MODE_NORMAL);
    tset_foreground(terminal, TW_WHITE);
    tset_background(terminal, TW_BLUE);
    tclear_screen(terminal);
    tgetc(terminal);
    
    tset_foreground(terminal, TW_WHITE);
    tset_background(terminal, TW_GREEN);
    tclear_screen(terminal);
    tgetc(terminal);
    
    tset_foreground(terminal, TW_WHITE);
    tset_background(terminal, TW_BLACK);
    tclear_screen(terminal);
    tputs(terminal, "Hello, world!");
    tgetc(terminal);
    
    tset_foreground(terminal, TW_BLACK);
    tset_background(terminal, TW_WHITE);
    tclear_screen(terminal);
    tputs(terminal, "Hello, world!");
    tgetc(terminal);
    
    return 0;
}

