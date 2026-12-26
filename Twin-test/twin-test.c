#include <twintk.h>

int     main(int argc,char *argv[])

{
    twt_term_t  *terminal;
    
    if ( (terminal = twt_init_term(stdin, stdout, stderr, NULL, TWT_MOUSE_ON)) == NULL )
    {
	fprintf(stderr, "Cannot open terminal.\n");
	return 1;
    }
    
    twt_set_modes(terminal, TWC_MODE_NORMAL);
    twt_set_foreground(terminal, TWC_WHITE);
    twt_set_background(terminal, TWC_BLUE);
    twt_clear_screen(terminal);
    twt_getc(terminal);
    
    twt_set_foreground(terminal, TWC_WHITE);
    twt_set_background(terminal, TWC_GREEN);
    twt_clear_screen(terminal);
    twt_getc(terminal);
    
    twt_set_foreground(terminal, TWC_WHITE);
    twt_set_background(terminal, TWC_BLACK);
    twt_clear_screen(terminal);
    twt_puts(terminal, "Hello, world!");
    twt_getc(terminal);
    
    twt_set_foreground(terminal, TWC_BLACK);
    twt_set_background(terminal, TWC_WHITE);
    twt_clear_screen(terminal);
    twt_puts(terminal, "Hello, world!");
    twt_getc(terminal);
    
    return 0;
}

