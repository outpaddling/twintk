#!/bin/sh -e

cd Prog/Src
rm -rf twintk
git clone https://outpaddling@github.com/outpaddling/twintk
cd twintk
git mv Twin_test Twin-test
for file in */*_*.c */*_*.h; do
    dashed=$(echo $file | tr '_' '-')
    base=$(basename $file)
    dashed_base=$(basename $dashed)
    stem=${base%.*}
    dashed_stem=${dashed_base%.*}
    echo $file $base $dashed $dashed_base $stem $dashed_stem
    sed -i '' -e "s|$base|$dashed_base|g" */*.c */*.h
    sed -i '' -e "s|$stem|$dashed_stem|g" Makefile* */Makefile
    git mv $file $dashed
done
tcsh
