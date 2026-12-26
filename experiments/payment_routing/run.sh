#!/usr/bin/env bash
# Build and reproduce the payment-routing experiment.
set -euo pipefail
cd "$(dirname "$0")"
gcc -O3 -o pay payment_routing.c -lm

# Part A: commission-weight threshold.
echo "# w true_cost decline avg_fee" > sweep_weight.txt
for w in 0.0 0.1 0.2 0.3 0.4 0.5 0.6 0.7 0.8 0.85 0.9 0.95 1.0; do
  for s in 1 2 3 4 5; do ./pay "$s" 200000 4 0.5 weight "$w" 0.0; done
done >> sweep_weight.txt

# Part B: off-policy evaluation vs exploration rate.
echo "# eps true naive ips naive_err ips_err" > sweep_ope.txt
for e in 0.01 0.02 0.05 0.1 0.15 0.2 0.3 0.4 0.5; do
  for s in 1 2 3 4 5; do ./pay "$s" 200000 4 0.5 ope 0.0 "$e"; done
done >> sweep_ope.txt

python3 make_figures.py
echo "done"
