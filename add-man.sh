#!/bin/sh -e

today=$(date +%Y-%m-%d)
echo $today

git pull

for file in Image/*.c Terminal/*.c Win/*.c; do
    # Don't generate man pages for symlinks
    if [ ! -L $file ] && ! fgrep -q 'Add man page template' $file; then
	printf "Next up: $file\n"
	printf "Edit another file? [y]/n "
	read again
	if [ 0$again = 0n ]; then
	    exit
	fi

	base=$(basename $file)
	sed -e "s|yyyy-mm-dd|$today|g" \
	    -e "s|%%filename%%|$base|g" \
	    man-template > man-template.today
	cat man-template.today $file > temp
	rm -f man-template.today
	mv temp $file
	action=e
	while [ $action = e ]; do
	    ape $file
	    auto-c2man $file
	    action=x
	    while [ 0"$action" != 0e ] && [ 0"$action" != 0i ] && [ 0"$action" != 0q ]; do
		printf "E)dit again  I)nstall  Q)uit\n"
		read action
	    done
	    case $action in
	    i)
		mv Temp-man/$base.3 Man
		git add Man/$base.3
		git status
		;;
	    
	    q)
		exit
		;;
	    esac
	done
    fi
done
