#!/bin/bash
# Regenerates every result file. Run from the repository root after `make`. Expect about an hour on 2 cores.
set -e
mkdir -p results/seeds
bash scripts/sweep.sh
bash scripts/decomposition.sh > results/decomposition.csv
for a in "50 0 1" "50 .1 2" "20 0 1" "20 .3 2.5" "20 .1 2" "10 0 1" "10 .3 2.5" "10 .1 2" "5 .1 2"; do bin/sl 1 $a 1 0; done > results/scale.csv
for s in 1 2 3; do bin/sl $s 5 .3 2.5 1 1; done > results/learning.csv
for ph in 0 .01 .1 .25 .5 .75 1; do bin/sl 1 5 .3 2.5 $ph 0; done > results/adoption.csv
for ph in .1 .3 .7 .9; do bin/sl 1 5 .3 2.5 $ph 0; done > results/detection.csv
bash scripts/sharing.sh > results/sharing.csv
{ for s in 1 2 3; do for d in .05 .1 .25 .5; do bin/sh $s .002 $d 1 2 .02; bin/sh $s .002 $d 1 0 .02; bin/sh $s .002 $d 1 2 0; done; done; } > results/sharing_check.csv
for l in 1 2.5; do for k in 0 .25 .5 .75 1; do echo "$k,$(bin/sp 1 5 0 $l $k 0)"; done; done > results/sharing_prices.csv
bin/pw 1 > results/price_war.txt
{ bin/ly 1 0 1; bin/ly 1 .3 2.5; } > results/lying.csv
for e in collude fees stock auction sponsor; do bin/ideas $e 1 > results/$e.csv; done
python3 src/behaviour.py > results/behaviour.txt
bash scripts/multiseed.sh
python3 scripts/make_figures.py
