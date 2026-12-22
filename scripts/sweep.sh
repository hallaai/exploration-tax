#!/bin/bash
# columns: tag,seed,n,s,sv,het, sigma,lam,cs,se,markup,opened,sold,ess,iters,devgain,profit
run(){ echo "$1,$2,$3,$4,$5,$6,$(bin/sm $2 $3 $4 $5 $6 $7 $8)"; }
export -f run
{
for sg in 0 .05 .1 .15 .2 .3 .5 1; do for l in 1 1.25 1.5 2 2.5 3 4 6; do echo base 1 5 .02 .2 .4 $sg $l; done; done
for sd in 2 3 4 5; do for sg in 0 .2; do for l in 1 2 2.5 3 4; do echo seed $sd 5 .02 .2 .4 $sg $l; done; done; done
for cfg in "3 .02 .2 .4" "8 .02 .2 .4" "5 .005 .2 .4" "5 .06 .2 .4" "5 .02 .1 .4" "5 .02 .4 .4" "5 .02 .2 .8"; do for sg in 0 .2; do for l in 1 1.5 2 3 4 6; do echo rob 1 $cfg $sg $l; done; done; done
} | xargs -P2 -L1 bash -c 'run "$@"' _ > results/sweep.csv
