# The Exploration Tax: When Shopping Agents Explore, Who Pays?

[**Read the paper (PDF)**](paper/paper.pdf) · [Plain-language article](docs/article.md) · [Why this matters](#why-this-question-came-up) · [In plain words](#in-plain-words) · [How to cite](#how-to-cite)

**Sergei Aleshkin**

*Working paper, December 2026. Not peer reviewed.*

## Why this question came up

For most of the history of online shopping, a person did the searching. People get tired, open two or three stores and forget prices. Online stores, ads and prices grew up around that behavior.

That is starting to change. AI assistants can now search, compare and even buy for a person, and they shop differently:

| | A person | An AI assistant |
| --- | --- | --- |
| **Search** | Checks a few stores | Can check many, quickly |
| **Rules** | Changes their mind | Follows the same rule every time |
| **Scale** | Decides alone | Thousands may share one rule |
| **Memory** | Forgets prices | Can record and share them |
| **Learning** | Tries things by chance | Can explore on purpose |

When buyers change, sellers change too. A store that faces thousands of assistants with the same rule will set prices, discounts and offers with that rule in mind. So a good strategy for a human shopper, or for a store selling to humans, may no longer be the best one.

The starting point was a December 2026 paper by researchers at Booking.com, [Stochastic Generalised Second-Price Auctions](https://arxiv.org/abs/2612.26479). It shows how an ad platform can add a little randomness to learn more, without changing the incentives of advertisers. That raised a question about the other side of the market: **what happens when the buyer's assistant is the one that experiments, and stores are free to change their prices in response?**

We built simulated markets to find out. The findings are below.

## In plain words

Imagine an AI assistant that shops for you. It compares stores and picks where to buy.

**The main idea.** An assistant sometimes visits a store at random, just to learn. That looks harmless, but stores notice that some visitors come regardless of price, and they raise prices a little. Buyers pay for the learning twice: in wasted visits and in higher prices. That second part is the *exploration tax*.

### For shoppers

- **Actions beat promises.** An assistant does not need to announce that it cares about price. If many assistants walk away from expensive stores, stores see it in their sales and cut prices.
- **One strict assistant is not enough.** Being tough on price pays off when about 4 in 10 buyers do it. Alone, you just miss good products.
- **Sharing prices helps.** Assistants that tell each other what they found cut the total cost of buying by about 11%. They should compare several reports, because a store may quote different prices to different visitors.
- **Do not all run to the cheapest store.** It sells out, and everyone makes extra trips. A little randomness spreads buyers out and saved up to 19% in our test. Knowing the stock in advance works even better.
- **Waiting for a discount works only while few people do it.** When about a third of buyers were assistants waiting for the cheap hour, the saving disappeared.
- **People without an assistant can lose.** If stores can tell assistants from people and charge them differently, assistants gain about 13% and people lose about 14%.

### For stores

- **Cutting prices first pays when many buyers use strict assistants.** With half of buyers using them, the first store to cut earned about 15% more.
- **It is also a trap.** Once every store cuts, all of them earn less, about 27% in the same test.
- **With few such assistants, about 1 in 10, a price war is not worth it.**
- **Lying stops paying when it gets caught.** A false low price brings extra profit only if nobody checks. If 1 visit in 20 exposes the lie and the next 8 buyers skip the store, honesty earns more.
- **Hidden fees survive until almost everyone sees the full price in advance.** Even when 90% of assistants know it, some fees remain.
- **Fake reviews pay off when assistants trust ratings too much.** Giving ratings a small weight, or removing most fakes, makes cheating unprofitable.

### For companies that build assistants

- **Be careful with commissions.** Suppose stores pay you for each sale. As long as that payment counts for less than the shopper's price in your ranking, stores compete on price. If it counts for even 10% more, shoppers lost over 40% of their benefit in our test.
- **Test with real price reactions.** A test that assumes prices stay the same misses more than half of the cost of exploring.
- **Randomness does not stop pricing algorithms from colluding.** Two self-learning sellers still kept prices high. Strict buyers lowered the price level, but not the collusion.
- **Asking stores for bids can beat visiting them.** Two bids are enough for near-identical products. Three to five are needed when products differ.
- **Proof of a good customer has value.** Without proof, everyone claims to be a loyal customer and the discount nearly vanishes. A signed proof brings it back.

These results come from simulated markets, not real stores. Treat the numbers as a guide to direction, not a forecast.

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

## Energy markets: a direction to explore

The model here assumes a homogeneous, non-time-dependent good with *detachable*
demand: the agent's main discipline on price is walking away from an expensive
store. Energy markets break all three assumptions, so the results transfer only
in part. This is a separate study, not a reparameterization. The differences
worth investigating:

1. **The good is tied to a moment.** A kilowatt-hour at 18:00 and at 03:00 are
   different goods. Weitzman search with static prices does not capture this.
   Exploration becomes a choice of *when* to consume, not *where* to buy — closer
   to the waiting-for-a-discount model in `src/behaviour.py` than to the store
   choice in the main model.
2. **Demand is near-inelastic.** A shopper can leave an expensive store; a
   household cannot stop consuming electricity. This removes the paper's main
   protective mechanism (walking away disciplines price) and replaces it with
   demand *shifting*, which is weaker.
3. **Network constraints.** Line capacity, nodal/locational marginal prices and
   reserves have no analogue in the retail model. The limited-stock experiment
   (`src/ideas.c`), where identical agents rush the cheapest of ten stores, is
   the closest existing result — and there a little noise helps (up to 19%),
   which maps onto desynchronizing agent-driven demand response.
4. **Two-sided market and negative prices.** On wholesale markets the "buyer" is
   often a producer or a battery, and prices can go negative. The assumptions
   `p_i >= cost` and non-negative utility do not hold.

How specific conclusions are expected to change:

| Retail result (this paper) | Expected on an energy market |
| --- | --- |
| Exploration raises prices by 3.4% | Likely larger: inelastic demand, no walk-away discipline |
| Price weight ~2.5 helps above ~40% adoption | Replaced by "shift consumption"; adoption threshold differs |
| A little noise unloads a scarce store (up to 19%) | Directly relevant: noise against synchronized demand-response peaks |
| Commission threshold theta < lambda | Carries over to switching aggregators almost unchanged |
| Randomization does not cure collusion | Expected to strengthen; already a live regulatory concern in electricity |

Related work on agent-mediated markets that frames these questions: the collapse
of transaction costs and the risk of congestion and price obfuscation when agents
transact,[^coasean] and whether a consumer's preferences survive delegation to an
agent at all.[^transmission]

[^coasean]: Peyman Shahidi, Gili Rusak, Benjamin S. Manning, Andrey Fradkin and
    John J. Horton. *The Coasean Singularity? Demand, Supply, and Market Design
    with AI Agents.* NBER Working Paper 34468, 2025 (chapter in *The Economics of
    Transformative AI*).
[^transmission]: *Consumer Preference Transmission in Agentic Markets.* Center for
    Applied AI, Chicago Booth, 2026. On delegated preference transmission —
    whether consumer preferences are preserved when an AI agent chooses on their
    behalf (conjoint experiment and an incentivized bookstore task).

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
