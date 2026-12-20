#!/bin/sh -e

mouse_src=$(ls Mouse/*.c | fgrep -v tmouse.c)
cproto -ICommon -IImage -ITerminal -IWin -IPanel -IMouse \
    -I/usr/local/include $mouse_src > Mouse/twintk-mouse-protos.h

for dir in Image Terminal Win Panel; do
    header=twintk-$(echo $dir | tr [:upper:] [:lower:])-protos.h
    cproto -ICommon -IImage -ITerminal -IWin -IPanel -IMouse \
	-I/usr/local/include $dir/*.c > $dir/$header
done

