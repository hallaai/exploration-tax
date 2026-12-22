#!/bin/bash
# columns: price-change rate, private-quote rate, club share, naive, noise, then total cost / price paid / visits for members, then the same for non-members
{ echo 1 .01 0 0 0 0
for h in 0.0005 0.002 0.01 0.03 0.1 0.3; do echo 1 $h 0 1 0 0; done
for d in .1 .25 .5 .75 1; do echo 1 .002 $d 1 0 0; echo 1 .002 $d 1 1 0; done
for f in .01 .05 .2 .5; do echo 1 .002 0 $f 0 0; done
for h in .0005 .002 .01; do for g in .005 .01 .02 .03 .05 .1; do echo 1 $h 0 1 0 $g; done; done
for sd in 2 3; do for g in 0 .01 .02; do echo $sd .002 0 1 0 $g; done; done
} | xargs -P2 -L1 bin/sh
