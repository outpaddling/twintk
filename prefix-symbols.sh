#!/bin/sh -e

sym='x'
while [ -n "$sym" ]; do
    read -p "Sym? " sym
    if [ -n "$sym" ]; then
	fgrep -rl $sym .
	if echo $sym | cut -c 1,1 | grep -q '[a-z]'; then
	    # prefix="tw_"
	    prefix="tw_w"
	else
	    # prefix="TW_"
	    prefix="TW_W"
	fi
	# prefixed_sym=${prefix}$sym
	prefixed_sym=${prefix}${sym#*_}
	read -p "Replace with? [$prefixed_sym] " new_sym
	if [ -n "$new_sym" ]; then
	    prefixed_sym=$new_sym
	    echo "$sym -> $new_sym" >> prefix-migration.txt
	fi
	sed -i '' -E "s|\<$sym\>|$prefixed_sym|g" */*.c */*.h
	# sed       -E "s|\<$sym\>|$prefixed_sym|g" */*.c */*.h | grep $sym
	read -p 'Rebuild? y/[n] ' rebuild
	if [ 0$rebuild = 0y ]; then
	    make
	fi
	echo "Finished $sym -> $prefixed_sym"
    fi
done
