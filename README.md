# The Exploration Tax: When Shopping Agents Explore, Who Pays?

[**Read the paper (PDF)**](paper/paper.pdf) · [Plain-language article](docs/article.md) · [How to cite](#how-to-cite)

**Sergei Aleshkin**

*Working paper, December 2026. Not peer reviewed.*

## Abstract

AI shopping agents can randomize which stores they visit. This makes their logs usable for off-policy evaluation, but it also changes the demand that sellers face. We study a market in which an agent follows a randomized version of Weitzman's search rule and sellers with posted prices best-respond. In simulations with five sellers, moderate exploration lowers buyer surplus by 3.4%, and 56% of that loss comes from higher equilibrium prices. We call this the **exploration tax**: an evaluation that holds prices fixed misses it. Over-weighting price in the agent's rule more than offsets the tax, but only when roughly 40% or more of buyers use such a rule, and the advantage fades as the number of sellers grows. We also prove a sharp threshold above which commissions displace price competition.

**Keywords:** agentic commerce, AI shopping agents, consumer search, Pandora's box, off-policy evaluation, algorithmic pricing, commissions, multi-agent economy

## Main results

| Result | Evidence |
| --- | --- |
| Exploration costs buyers 3.4%, and 56% of that is a price increase | Simulation, 5 samples |
| Weighing price 2.5 times more than the user does raises surplus by 17% with 5 sellers | Simulation, 5 samples |
| That rule breaks even at about 42% adoption, and non-users gain more than users | Simulation, 5 samples |
| Sellers learn the rule from their own sales, without an announcement | Simulation, 3 samples |
| With 50 sellers the tested exploring rules no longer beat ordinary search | Simulation, 1 to 3 samples |
| Commissions stay at zero while they count for less than price, and displace price cuts once they count for more | Proof |
| Exact visit probabilities hold even with early stopping | Proof |
| Random visit order does not undo Diamond's paradox | Proof |
| False price announcements stop paying once exposure and skipped visits pass a threshold | Proof |

![Buyer surplus against the usable share of the logs](figures/exploration.png)

![Buyer surplus by adoption of the strict rule](figures/adoption.png)

## What is new and what is not

The candidate contribution is the exploration tax itself: measuring how much of the cost of buyer-side exploration comes from sellers' price response, with sequential search and partial adoption.

Two ingredients come from earlier work. [Ichihashi and Smolin](https://arxiv.org/abs/2309.12122) show that a buyer-optimal algorithm amplifies price sensitivity to lower prices. [Jeunen, Koepke and Wang](https://arxiv.org/abs/2612.26479) introduce multiplicative noise with tractable propensities for ad auctions. The paper discusses other related work and lists the limits of the literature search.

## Reproduce

You need gcc, make, bash, and Python with numpy and matplotlib. LaTeX is needed only for the PDF.

```bash
make            # build the simulators into bin/
make results    # regenerate every result file (about an hour on 2 cores)
make figures    # redraw the figures
make paper      # rebuild the PDF
```

A quick check that takes a few seconds:

```bash
# seed, sellers, search cost, taste spread, quality spread, noise, price weight
bin/sm 1 5 0.02 0.2 0.4 0.3 2.5
```

It prints noise, price weight, buyer surplus, standard error, average markup, stores opened, share of sessions with a purchase, usable share of logs, iterations, largest gain from a price deviation, and seller profit.

| File | Question |
| --- | --- |
| `src/search_market.c` | Main model, exploration tax, off-policy check |
| `src/scale_and_learning.c` | More sellers, sellers who learn from sales, partial adoption |
| `src/sharing.c`, `src/sharing_prices.c` | Agents that share price reports, and sellers' response |
| `src/lying.c` | False price announcements and verification |
| `src/price_war.c` | When a store gains by cutting its price |
| `src/ideas.c` | Collusion, hidden fees, limited stock, bids, commissions |
| `src/behaviour.py` | Small models of fake reviews, waiting and proof of buyer value |

## Limitations

- All markets are synthetic. No real price data is used.
- Equilibria are computed numerically. Existence and uniqueness are not proved.
- That exploration always raises prices is a conjecture, not a theorem.
- Many extensions rest on one to three random samples.
- Fake-review results for rating weights of 0.5 and above are numerically unstable.

## How to cite

Use GitHub's "Cite this repository" button, or:

```bibtex
@misc{aleshkin2026exploration,
  author       = {Aleshkin, Sergei},
  title        = {The Exploration Tax: When Shopping Agents Explore, Who Pays?},
  year         = {2026},
  howpublished = {\url{https://github.com/hallaai/exploration-tax}},
  note         = {Working paper}
}
```

## License and AI use

Code is under the MIT License. The paper, article and figures are under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

The simulations, proofs and text were prepared with substantial help from Claude (Anthropic). The author directed the work and is responsible for its content.
