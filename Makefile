
LIB     = twintk
SLIB    = lib${LIB}.a
DLIB    = lib${LIB}.so.1

OBJ     =   Image/del-image.o Image/iaddc.o Image/ichange-sreg.o \
	    Image/iclear-eol.o Image/iclear-eos.o Image/iclr-image.o \
	    Image/idelete-ch.o Image/idump.o Image/iinsert-ch.o \
	    Image/imove-down.o Image/imove-left.o Image/imove-right.o \
	    Image/imove-to.o Image/imove-up.o Image/inext-line.o \
	    Image/init-image.o Image/iputc.o Image/iputs.o \
	    Image/iscroll-for.o Image/iscroll-rev.o Image/new-image.o \
	    Image/sub-image.o \
	    Terminal/addseq.o Terminal/del-term.o Terminal/getseq.o \
	    Terminal/init-keymap.o Terminal/init-names.o Terminal/init-term.o \
	    Terminal/load-tinfo.o Terminal/raw-print.o Terminal/tadd-kmous.o \
	    Terminal/taddc.o Terminal/taddseq.o Terminal/tcbreak-mode.o \
	    Terminal/tchange-sreg.o Terminal/tclear-eol.o Terminal/tclear-eos.o \
	    Terminal/tclr-screen.o Terminal/tdelete-ch.o Terminal/tdelete-line.o \
	    Terminal/tdump.o Terminal/tget-resp.o Terminal/tgetc.o \
	    Terminal/tgetevent.o Terminal/tgetmouse.o Terminal/tgets.o \
	    Terminal/tgetseq.o Terminal/thome.o Terminal/tinsert-ch.o \
	    Terminal/tinsert-line.o Terminal/tinsert-mode.o Terminal/tmousesrvr.o \
	    Terminal/tmove-down.o Terminal/tmove-left.o Terminal/tmove-right.o \
	    Terminal/tmove-to.o Terminal/tmove-up.o Terminal/tparm.o \
	    Terminal/tpop-tty.o Terminal/tprintf.o Terminal/tpush-event.o \
	    Terminal/tpush-tty.o Terminal/tputc.o Terminal/tputs.o \
	    Terminal/traw-mode.o Terminal/tredraw-line.o Terminal/tredraw.o \
	    Terminal/tscroll-for.o Terminal/tscroll-rev.o Terminal/tset-bg.o \
	    Terminal/tset-dim.o Terminal/tset-fg.o Terminal/tset-modes.o \
	    Terminal/tset-start.o Terminal/tset-tty.o Terminal/tunset-tty.o \
	    Terminal/response-win.o Terminal/redraw-all.o \
	    Win/del-win.o \
	    Win/sub-win.o Win/waddstr.o Win/wblank.o \
	    Win/wbut-resp.o Win/wclear-eol.o Win/wclear-eow.o Win/wclear.o \
	    Win/wdelete-ch.o Win/wdelete-line.o Win/wdump.o Win/wget-item.o \
	    Win/wget-resp.o Win/wgetc.o Win/wgetenum.o \
	    Win/wgetevent.o Win/wgetfloat.o Win/wgetint.o Win/wgetmenu.o \
	    Win/wgetseq.o Win/wgetstring.o Win/whigh-print.o Win/whl-menu.o \
	    Win/whome.o Win/winn-border.o Win/winsert-ch.o \
	    Win/winsert-line.o Win/wlist-win.o Win/wmenu.o Win/wmouseinwin.o \
	    Win/wmove-down.o Win/wmove-left.o Win/wmove-right.o Win/wmove-to.o \
	    Win/wmove-up.o Win/wmsg-win.o Win/wout-border.o Win/wprint-cen.o \
	    Win/wprintat.o Win/wprintf.o Win/wputc.o Win/wputs.o \
	    Win/wredraw-line.o Win/wredraw.o \
	    Win/wrestore-lin.o Win/wrestore.o \
	    Win/wscroll-bar.o Win/wscroll-for.o Win/wscroll-rev.o \
	    Win/wset-bg.o Win/wset-fg.o Win/wset-wattr.o Win/wshadow.o \
	    Win/wsync-modes.o Win/wunlist-win.o \
	    Panel/init-ldouble.o Panel/init-llong.o Panel/init-long.o \
	    Panel/init-menu.o Panel/init-string.o Win/new-win.o \
	    Panel/panel-check.o Panel/wget-path.o Panel/winput-pan.o \
	    Panel/init-enum.o Panel/init-int.o Panel/init-double.o \
	    Panel/print-cur.o 

# Install in ../local, unless defined by the parent Makefile, the
# environment, or a command line option such as PREFIX=/opt/local.
# FreeBSD ports sets this to /usr/local, MacPorts to /opt/local, etc.
PREFIX      ?= ../local

# Where to find local libraries and headers.  If you want to use libraries
# from outside ${PREFIX} (not usually recommended), you can set this
# independently.
LOCALBASE   ?= ${PREFIX}

# Allow caller to override either MANPREFIX or MANDIR
MANPREFIX   ?= ${PREFIX}
MANDIR      ?= ${MANPREFIX}/man

INSTALL     ?= install
RM          ?= /bin/rm
CP          ?= /bin/cp
MKDIR       ?= /bin/mkdir
PRINTF      ?= printf

CFLAGS      ?= -Wall -O -g
CFLAGS      += -Wno-char-subscripts
INCLUDES    += -ICommon -IImage -ITerminal -IWin -IPanel -IMouse -isystem ${PREFIX}/include -isystem ${LOCALBASE}/include
CFLAGS      += ${INCLUDES} -DPREFIX="\"${PREFIX}\""

all:    ${SLIB}

${SLIB}: ${OBJ}
	ar r ${SLIB} ${OBJ}
	ranlib ${SLIB}

include Makefile.depend

depend:
	rm -f Makefile.depend
	for file in Image/*.c Terminal/*.c Win/*.c Panel/*.c; do \
	    ${CPP} ${INCLUDES} -MM $${file} >> Makefile.depend; \
	    ${PRINTF} "\t\$${CC} -c \$${CFLAGS} $${file} -o $${file%.c}.o\n\n" >> Makefile.depend; \
	done

install:        all
	${MKDIR} -p ${DESTDIR}${PREFIX}/share/twintk
	${MKDIR} -p ${DESTDIR}${PREFIX}/lib
	${MKDIR} -p ${DESTDIR}${PREFIX}/include
	${INSTALL} ${SLIB} ${DESTDIR}${PREFIX}/lib
	${INSTALL} \
	    Common/*.h Image/*.h Terminal/*.h Win/*.h Panel/*.h Mouse/*.h \
	    ${DESTDIR}${PREFIX}/include
	${RM} -rf ${DESTDIR}${PREFIX}/share/twintk/terminfo
	${CP} -R terminfo ${DESTDIR}${PREFIX}/share/twintk

clean:
	rm -f ${OBJ} ${SLIB} ${DLIB}

realclean: clean
	rm -f .*.bak
