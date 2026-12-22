#!/bin/bash
# Repeats the headline experiments on new random samples. Results go to results/seeds/.
{ for s in 2 3 4 5; do for ph in 0 .01 .1 .25 .5 .75 1; do echo "bin/sl $s 5 .3 2.5 $ph 0 > results/seeds/adoption_${ph}_$s.csv"; done; done
for s in 2 3; do for e in collude sponsor fees auction; do echo "bin/ideas $e $s > results/seeds/${e}_$s.csv"; done
for a in "10 0 1" "10 .3 2.5" "10 .1 2" "20 0 1" "20 .3 2.5" "20 .1 2" "50 0 1" "50 .1 2"; do echo "bin/sl $s $a 1 0 > \"results/seeds/scale_${a// /_}_$s.csv\""; done; done
} | xargs -P2 -I{} bash -c '{}'
