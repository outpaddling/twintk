#!/bin/sh -e

sym='x'
while [ -n "$sym" ]; do
    read -p "Sym? " sym
    if [ -n "$sym" ]; then
	if echo $sym | cut -c 1,1 | grep -q '[a-z]'; then
	    prefix="tw_"
	else
	    prefix="TW_"
	fi
	prefixed_sym=${prefix}$sym
	read -p "Replace with? [$prefixed_sym] " new_sym
	if [ -n "$new_sym" ]; then
	    prefixed_sym=$new_sym
	fi
	sed -i '' -E "s|\<$sym\>|$prefixed_sym|g" */*.c */*.h
	# sed       -E "s|\<$sym\>|$prefixed_sym|g" */*.c */*.h | grep $sym
	make
	echo "Finished $sym -> $prefixed_sym"
    fi
done
