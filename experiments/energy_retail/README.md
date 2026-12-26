# Retail energy market: synchronized scheduling agents

An exploratory extension of the main paper to a retail electricity market, where
AI agents schedule a household's flexible load (EV charging, water heater,
dishwasher) across the hours of a day. It illustrates the mechanism discussed in
the repository's top-level README under *Energy markets: a direction to explore*.

This is exploratory: a stylized model, a simplified supplier, and a handful of
samples. Treat the numbers as directional, not as forecasts.

## Model

- The day has `H = 24` hourly slots. There are `N` households.
- Each household has an inflexible base load (morning and evening humps) and one
  flexible load that must be served once during the day, placeable in any slot
  within a flexibility window around its habitual hour.
- The slot price rises with the load in that slot: a marginal cost term
  `c0 + k*L` plus a convex congestion/scarcity term `scarcity*L^2`. So
  synchronization is directly costly.
- A fraction `adopt` of households use an AI agent that places the flexible load
  in the cheapest slot in its window. With noise level `sigma > 0` the agent
  instead samples a slot from a softmax over `-price/sigma`, which desynchronizes
  agents. Non-adopters keep a fixed habitual slot.
- Placements and prices are iterated to a fixed point each day.

## What it shows

1. **The exploration tax is large.** With every household running a synchronized
   agent (`sigma = 0`), all of them pile into the same cheap hour. Peak load
   rises about **7.4x** (from ~104 to ~768) and the mean bill about **57x**
   (from ~223 to ~12,800) relative to no agents. The cheap hour stops being cheap
   once everyone targets it.
2. **A little randomness fixes it.** A tiny noise level (`sigma >= 0.005`) is
   enough to scatter agents across the window: peak and bill fall back to roughly
   the no-agent baseline — about **98% below** the synchronized bill, and slightly
   below the no-agent level. See `fig_noise.png`. Very large noise is worse than
   very small noise, and `sigma` around 0.2 is numerically unstable.
3. **It is a public bad.** Even at partial adoption without desync, peak prices
   rise for everyone. At 50% adoption non-users pay about **1.9x** and users about
   **14.6x**; at 30% adoption the mean bill is about **3.25x** and non-users
   already pay **1.36x**. Unlike the strict price rule in the paper (a public good
   among buyers), uncoordinated scheduling here is a public *bad* until buyers
   desynchronize in time.

## Reproduce

```
bash run.sh
```

Needs `gcc` and Python with `numpy` and `matplotlib`. Outputs `sweep_adopt.txt`,
`sweep_noise_fine.txt`, `fig_adoption.png` and `fig_noise.png`.

Direct call:

```
# seed H N adopt sigma kcost scarcity flexwin days
./sm 1 24 2000 1.0 0.0 0.02 0.03 4 40
```

prints: `adopt sigma peak_load mean_bill supplier_price agent_bill nonagent_bill gini_slots`.

## Caveats

- The supplier is stylized: its price response is folded into a convex function
  of slot load, not solved as an explicit Nash game between suppliers.
- Demand is inelastic but fully shiftable within a window; no network/nodal
  constraints and no negative prices.
- Headline figures rest on three to five random samples.
