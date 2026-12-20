#include <twintk.h>

int     main(int argc,char *argv[])

{
    tw_term_t  *terminal;
    
    if ( (terminal = tw_init_term(stdin, stdout, stderr, NULL, MOUSE_ON)) == NULL )
    {
	fprintf(stderr, "Cannot open terminal.\n");
	return 1;
    }
    
    tw_tset_modes(terminal, TW_MODE_NORMAL);
    tw_tset_foreground(terminal, TW_WHITE);
    tw_tset_background(terminal, TW_BLUE);
    tw_tclear_screen(terminal);
    tw_tgetc(terminal);
    
    tw_tset_foreground(terminal, TW_WHITE);
    tw_tset_background(terminal, TW_GREEN);
    tw_tclear_screen(terminal);
    tw_tgetc(terminal);
    
    tw_tset_foreground(terminal, TW_WHITE);
    tw_tset_background(terminal, TW_BLACK);
    tw_tclear_screen(terminal);
    tw_tputs(terminal, "Hello, world!");
    tw_tgetc(terminal);
    
    tw_tset_foreground(terminal, TW_BLACK);
    tw_tset_background(terminal, TW_WHITE);
    tw_tclear_screen(terminal);
    tw_tputs(terminal, "Hello, world!");
    tw_tgetc(terminal);
    
    return 0;
}

