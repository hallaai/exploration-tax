# Payment routing: the commission threshold and off-policy evaluation

An exploratory extension of the paper to **payment routing** (least-cost
routing), where an agent sends each payment through one of several networks,
each with its own fee and approval probability. It is the closest financial
analogue of the paper: the router is a buyer-side agent choosing among sellers,
and the two headline ideas of the paper — the commission threshold and
randomized logs for off-policy evaluation — both appear directly.

This is exploratory: a stylized model and five samples. Treat the numbers as
directional.

## How the model works

```mermaid
flowchart LR
    P["Payment<br/><i>one transaction</i>"] --> R["Router (agent)<br/><i>scores each network</i>"]
    R --> A["Network A<br/>low fee, more declines"]
    R --> B["Network B<br/>higher fee, approves"]
    A --> O["Outcome<br/>approved or declined"]
    B --> O
    O --> PA["Part A — commission weight<br/>weight fee over decline cost too much,<br/>router chases cheap networks,<br/>declines rise, true cost up ~1.5x"]
    O --> PB["Part B — off-policy evaluation<br/>randomize ~10% of routing,<br/>logs score a new fee rule offline,<br/>naive estimate stays biased"]
```

The true cost of a route is `fee + (1 - approve) * V_decline`, so a cheap route
that declines often can cost the customer more than an expensive one that
approves.

## Model

Each payment can take one of `R` routes. Route `j` has a fee `fee[j]` and an
approval probability `approve[j]`; cheaper routes tend to approve less. A
declined payment costs the customer `V_decline` (lost sale or retry), so the
true expected cost of a route is `fee[j] + (1-approve[j])*V_decline`.

## Part A — the commission threshold on routing

A router ranks routes by `score = w*fee + (1-w)*(1-approve)*V_decline` and picks
the minimum. `w` is how much weight the fee (the commission) gets relative to the
cost of a decline (the customer's price of a failed payment).

**Result.** Routing by true value (`w=0`) gives a true customer cost of ~0.039
with a 3.8% decline rate. As `w` rises toward 1 (route by cheap fee alone), the
average fee paid falls (~0.020 to ~0.008) but the decline rate jumps to ~10% and
the **true customer cost rises ~1.5x** (~0.039 to ~0.057). See
`fig_commission_weight.png`. This is the paper's Proposition 3 on payment
routing: once the commission weighs more than the customer's price in the
ranking, the choice stops serving the customer. It is also the economic argument
for Interchange++ style cost-plus pricing, where the fee is passed through
transparently rather than optimized as a hidden margin.

## Part B — randomized routing for off-policy evaluation

Suppose a network changes its scheme fees and we want to estimate the cost of the
new fee schedule **before** deploying it. Two estimators run on logs of the
current policy:

- **naive** — assume approval behaviour is unchanged and just re-price the routes
  actually taken (the "held-prices-fixed" estimate — the exploration-tax mistake
  the paper warns about).
- **IPS** — an inverse-propensity-score off-policy estimate, valid because the
  logging policy is randomized with known propensities.

The logging policy explores: with probability `eps` it routes at random, else
greedily.

**Result.** With about 10% exploration the IPS estimate tracks the true cost of
the new rule closely, while the naive held-fixed estimate stays biased — roughly
2x the error on average across seeds, and larger on individual runs. See
`fig_offpolicy.png`. A small, deliberate amount of routing randomness turns the
transaction logs into something you can evaluate new pricing rules on offline,
without an A/B test on live money. This is exactly the paper's abstract claim
("logs usable for off-policy evaluation"), made concrete for payments.

## How it differs from the other experiments

- **Shopping (`src/`):** same buyer-agent-vs-sellers structure, but here the
  "sellers" are payment networks and the product is one transaction. The
  commission result is the same object; the approval/decline trade-off is new.
- **Energy (`experiments/energy_retail/`):** there randomness helps by
  desynchronizing agents in time. Here randomness helps for a different reason —
  it makes logs informative for off-policy evaluation, not to spread load.
- **Fraud (`experiments/fin_services/`):** that experiment is about correlated
  models missing together; this one is about pricing and evaluation. Together
  they cover the two sides of a payments business: detection and pricing.

## Reproduce

```
bash run.sh
```

Needs `gcc` and Python with `numpy` and `matplotlib`.

Direct calls:

```
# seed N R Vdecline mode w eps
./pay 1 200000 4 0.5 weight 0.9 0.0   # Part A, one weight
./pay 1 200000 4 0.5 ope    0.0 0.1   # Part B, one exploration rate
```

## Caveats

- Stylized fee/approval draws; real networks have structured, correlated
  approval behaviour and merchant-specific rules.
- The new-rule "ground truth" is computed by an oracle run; the IPS estimator
  evaluates a deterministic target policy via self-normalized weights.
- No adaptive networks or merchants; five samples per point.
