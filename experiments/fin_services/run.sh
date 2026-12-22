#!/usr/bin/env bash
# Build and reproduce the financial-services (AML) cascade experiment.
set -euo pipefail
cd "$(dirname "$0")"
gcc -O3 -o aml aml_cascade.c -lm

# Correlation sweep: diverse vs correlated cheap-model ensemble.
echo "# rho t1 cost catch fpr escal blind" > sweep_rho.txt
for rho in 0.0 0.1 0.2 0.3 0.4 0.5 0.6 0.7 0.8 0.9; do
  for seed in 1 2 3; do ./aml "$seed" 200000 0.01 3 "$rho" 0.55 0.15 0.20 1.0 0.05 0.9; done
done >> sweep_rho.txt

# Cost-vs-catch frontier at low vs high correlation.
echo "# rho t1 cost catch fpr escal blind" > sweep_pareto.txt
for rho in 0.2 0.8; do
 for t1 in 0.42 0.46 0.50 0.54 0.58 0.62 0.66; do
  for seed in 1 2 3; do ./aml "$seed" 200000 0.01 3 "$rho" "$t1" 0.15 0.20 1.0 0.05 0.9; done
 done
done >> sweep_pareto.txt

python3 make_figures.py
echo "done"
