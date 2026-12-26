#!/usr/bin/env bash
# Build and reproduce the retail-energy experiment.
# Usage: bash run.sh
set -euo pipefail
cd "$(dirname "$0")"

gcc -O3 -o sm retail_energy.c -lm

# Adoption sweep (synchronized agents, no desync): the exploration tax.
echo "# adopt sigma peak bill price abill nbill gini" > sweep_adopt.txt
for a in 0.0 0.1 0.2 0.3 0.4 0.5 0.7 1.0; do
  for seed in 1 2 3; do ./sm "$seed" 24 2000 "$a" 0.0 0.02 0.03 4 40; done
done >> sweep_adopt.txt

# Fine low-noise sweep at full adoption: desynchronization collapses the peak.
echo "# adopt sigma peak bill price abill nbill gini" > sweep_noise_fine.txt
for s in 0.0 0.005 0.01 0.015 0.02 0.03 0.04 0.06 0.08 0.10 0.12; do
  for seed in 1 2 3 4 5; do ./sm "$seed" 24 2000 1.0 "$s" 0.02 0.03 4 40; done
done >> sweep_noise_fine.txt

# Figures (needs python with numpy + matplotlib).
python3 make_figures.py

echo "done: sweep_adopt.txt, sweep_noise_fine.txt, fig_adoption.png, fig_noise.png"
