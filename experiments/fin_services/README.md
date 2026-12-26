# Financial services: a risk-based detection cascade under incomplete labels

An exploratory extension of the repository's themes to a financial-services
setting (anti-money-laundering / fraud detection), where a cheap ensemble of
models screens a stream of transactions and escalates the disputed ones to an
expensive reviewer. It connects two ideas from this project — cost-aware
escalation (as in multi-model orchestration) and the paper's result that
*randomization does not cure correlated failure* — to a market where both the
"buyer" (the screening agent) and the "seller" (the transacting party) are
algorithmic.

This is exploratory: a stylized model and a handful of samples. Treat the
numbers as directional.

## Model

- A stream of `N` transactions; a small fraction `base_rate` are truly illicit.
  Each has a latent signal; illicit items have a higher mean but the two
  distributions overlap heavily (incomplete separability).
- **Tier 1:** an ensemble of `E` cheap screeners score the item. Their scores
  are correlated through a shared component, controlled by `rho`. The item is
  escalated if the ensemble mean exceeds `t1`, or if the ensemble disagreement
  (spread) is high.
- **Tier 2:** escalated items go to one expensive, more accurate reviewer.
- **Tier 3:** a fraction of the hardest escalated items go to a human.
- **Incomplete ground truth:** the Tier-1 gate uses model *consensus* as a proxy
  for truth. When `rho` is high the ensemble agrees even when wrong, so some
  illicit items are scored low by every model and never escalated — a shared
  blind spot.

## What it shows

1. **Correlated ensembles look cheap and miss together.** As `rho` rises from
   0.2 to 0.8, cost per item falls (from ~0.089 to ~0.055) because the ensemble
   escalates less — but the catch rate on truly illicit transactions falls ~11%
   and the blind-spot miss rate roughly **doubles** (~0.066 to ~0.138). Cheap
   agreement is agreement on the wrong answer. See `fig_correlation.png`. This is
   the AML analogue of the paper's finding that randomizing the buyer's rule
   lowers the price level but does not break seller collusion: diversity, not
   noise alone, is what removes the shared failure.
2. **Diversity dominates the cost-catch frontier.** Sweeping the escalation
   threshold traces a cost-vs-catch curve. The diverse ensemble (`rho=0.2`) lies
   above the correlated one (`rho=0.8`) at every cost: for the same spend it
   catches more illicit transactions. See `fig_pareto.png`. Spending more on
   escalation does not buy back what model correlation throws away.

## How it differs from the shopping and energy experiments

- **Shopping (`src/`):** a one-sided market — the agent disciplines sellers by
  walking away. Here demand is a detection problem, not a purchase, and the
  "walk away" lever is replaced by *escalation*. The commission and
  bid-request results of the paper map onto least-cost payment routing, but the
  detection cascade is a different object.
- **Energy (`experiments/energy_retail/`):** there the harm is *synchronization*
  in time, cured by a little noise. Here the harm is *correlation across models*,
  and noise alone does not cure it — only genuine diversity (different data,
  different features) does. Both are "uncoordinated-vs-correlated" stories, but
  the fix differs: desynchronize in energy, decorrelate in detection.
- **New to finance:** incomplete ground truth and near-inelastic, adversarial
  supply (launderers adapt). Consensus-as-truth, which is cheap and works in
  shopping, becomes dangerous here because the rare, costly cases are exactly
  where correlated models agree and are wrong.

## Reproduce

```
bash run.sh
```

Needs `gcc` and Python with `numpy` and `matplotlib`.

Direct call:

```
# seed N base_rate E rho t1 spreadgate c2 c3 human_frac reviewer_acc
./aml 1 200000 0.01 3 0.2 0.55 0.15 0.20 1.0 0.05 0.9
```

prints: `rho t1 cost_per_item catch_rate fpr escalation_rate blindspot_miss`.

## Caveats

- Stylized signal model; the reviewer and human tiers are simple accuracy draws,
  not real classifiers.
- No adaptive adversary (launderers do not learn here), no audit-trail or
  explainability constraints, which dominate real AML deployments.
- Headline figures rest on three random samples.
