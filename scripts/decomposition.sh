#!/bin/bash
# Splits the cost of exploration into search waste (prices fixed) and price response, for five samples.
echo "seed,surplus_base,markup_base,surplus_fixed_prices,surplus_equilibrium,markup_equilibrium"
for s in 1 2 3 4 5; do
  out=$(bin/sm $s 5 .02 .2 .4 0 1 3); p=$(echo "$out" | tail -1); b=$(echo "$out" | head -1)
  f=$(bin/sm $s 5 .02 .2 .4 .2 1 2 $p | tail -1 | awk '{print $NF}'); e=$(bin/sm $s 5 .02 .2 .4 .2 1 | head -1)
  echo "$s,$(echo $b|cut -d, -f3),$(echo $b|cut -d, -f5),$f,$(echo $e|cut -d, -f3),$(echo $e|cut -d, -f5)"
done
