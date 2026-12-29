#!/bin/sh -e

usage()
{
    printf "Usage: $0 string\n"
    exit 64     # sysexits(3) EX_USAGE
}


##########################################################################
#   Main
##########################################################################

if [ $# != 1 ]; then
    usage
fi

if [ -e ../old-twintk ]; then
    printf '=================================\n'
    grep $1 ../old-twintk/*/*.h ../old-twintk/*/*.c
    printf '=================================\n'
fi
grep $1 */*.h

