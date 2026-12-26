#!/bin/sh -e

usage()
{
    printf "Usage: $0 [prefix]\n"
    exit 64     # sysexits(3) EX_USAGE
}


##########################################################################
#   Main
##########################################################################

if [ $# = 1 ]; then
    prefix="$1"
elif [ $# = 0 ]; then
    prefix="tw_"
else
    usage
fi

sym='x'
while [ -n "$sym" ]; do
    read -p "Sym? " sym
    if [ -n "$sym" ]; then
	fgrep -rl $sym .
	if echo $sym | cut -c 1,1 | grep -q '[a-z]'; then
	    prefix=$(echo $prefix | tr "[:upper:]" "[:lower:]")
	else
	    prefix=$(echo $prefix | tr "[:lower:]" "[:upper:]")
	fi
	trimmed_prefix=$(echo $prefix | sed -e 's|.$||')
	if echo $trimmed_prefix | fgrep -v '_'; then
	    # Last char of prefix is '_': Add prefix
	    prefixed_sym=${prefix}$sym
	else
	    # Last char of prefix is not '_': Replace prefix
	    prefixed_sym=${prefix}${sym#*_}
	fi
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
