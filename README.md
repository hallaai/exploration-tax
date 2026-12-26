# The Exploration Tax: When Shopping Agents Explore, Who Pays?

[**Read the paper (PDF)**](paper/paper.pdf) · [Plain-language article](docs/article.md) · [Why this matters](#why-this-question-came-up) · [In plain words](#in-plain-words) · [The economics in full](#the-economics-in-full) · [How to cite](#how-to-cite)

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

AI shopping agents can randomize which stores they visit. This makes their logs usable for off-policy evaluation, but it also changes the demand that sellers face. We study a market in which an agent follows a randomized version of Weitzman's search rule and sellers with posted prices best-respond. In simulations with five sellers, moderate exploration lowers buyer surplus by 3.4%, and 56% of that loss comes from higher equilibrium prices. We call this the **exploration tax**: an evaluation that holds prices fixed misses it. Over-weighting price in the agent's rule more than offsets the tax, but only when about 42% of buyers or more use such a rule, and the advantage fades as the number of sellers grows. We also prove a sharp threshold above which commissions displace price competition.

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

## The economics in full

This section walks through the whole model, every experiment and what each one means. Numbers come from the simulators in `src/`. Most results rest on one to five random samples, so read them as direction and rough size, not precision. The [plain-language article](docs/article.md) and the [paper](paper/paper.pdf) hold the same material with more detail.

### 1. The setting

- Several sellers each post one visible price for the same kind of product. How well a product fits the buyer stays hidden until the agent opens that store, and opening costs a search fee `s`.
- The agent ranks stores by `a_i = q_i + v_i + r − λ·p_i`. Here `q_i` is known quality, `v_i` is the user's visible taste, and `r` is the search threshold set by `s`. Visits are ordered by `a_i` plus Gumbel noise with scale `σ`.
- Two knobs matter. `σ` sets how randomly the agent explores. `λ` sets how much the agent cares about price compared with the user's true preferences.
- With `σ = 0` and `λ = 1` the agent follows Weitzman's rule, which is optimal when all prices are known in advance.
- Sellers best-respond to the agent's rule. They either know the rule or learn it from their own sales. Section 4 tests the second case.

Buyer surplus is the value a buyer gets per session after the price and search costs. In the baseline market with five sellers it is about 0.647.

### 2. Why exploration is a tax

When an agent visits a store at random, the store sees customers who come regardless of price. A profit-seeking seller answers by raising its markup. The buyer pays twice: once in extra visits and once in higher prices.

- At noise `σ = 0.2` and true price weight, surplus falls 3.42% (standard error 0.08, five samples). Holding prices fixed, the fall is 1.50%.
- The rest comes from the average markup rising by about 0.0125. The price response accounts for 56% of the loss, so a test that keeps prices fixed misses about half of the cost.
- The claim that exploration always raises prices is a conjecture. The simulations support it in every market tested, but there is no proof.

### 3. A stricter price rule pays for the exploration

The agent can be committed to weighing price more heavily than the user does, so that the sellers' response works in the buyer's favour.

- Across the noise levels tested, the best price weight is about 2.5 times the user's own. A noise of 0.3 is a reasonable compromise.
- At weight 2.5 and noise 0.2, buyer surplus is 0.758 against 0.647 without exploration, a gain of 17% (five samples).
- At noise 0.3, about 65% of the logs become usable for testing other first visits. Without noise, none are.
- Too much price weight backfires. At weight 6 the agent rejects good products, only 74% of sessions end in a purchase, and surplus falls below the baseline.
- Most of the gain goes to buyers at sellers' expense. Seller profit falls from 0.271 to 0.120 per session. Buyer surplus plus seller profit falls by about 5%, so the policy helps buyers, not the market as a whole.

**Checks.**

- *Off-policy estimates.* Across six random seeds, estimates from the randomized logs average 0.767 against a true value of 0.766. The uncorrected log average is 0.758.
- *Other markets.* In seven variants (different numbers of sellers, search costs, tastes and quality spreads), the best weight tested was between 1.5 and 3. Gains over the true weight at the same noise were 11% to 38%.
- *Equilibrium.* At weight 2.5, no seller could gain more than about 0.1% of profit by changing its price. Some runs at weight 4 or higher failed this check, so they do not inform the optimum.

### 4. Sellers learn the rule without being told

Sellers receive no information about the agent. Each one tests slightly higher and lower prices and watches only its own sales. The buyers' rule changes quietly at the start.

- The average markup falls from about 0.26 to 0.12 within 25 rounds of 2,000 shopping sessions.
- That is the same level reached when sellers know the rule in advance.
- The result held in three random runs.

Commitment, then, works through behaviour rather than announcements. Sellers do not need to believe an agent's claims. If enough buyers reliably walk away from high prices, each seller sees it in its own sales and cuts its price.

### 5. One agent alone loses, and the rule needs about 40% of buyers

- With 1% of buyers using the strict rule, they do about 31% worse than ordinary buyers, because prices barely move.
- They break even at about 42% adoption. Above that they gain.
- Even at break-even, everyone else gains more, because they get the lower prices without rejecting good products.
- The rule suits a large shopping service or a group of agents, not a lone buyer. A single user gets the cost and none of the benefit.

### 6. More sellers reduce the advantage

More sellers lower prices by themselves, so the strict rule matters less. Exploration also gets more expensive, because the agent opens more stores.

| Sellers | Ordinary rule, no noise | Weight 2.5, noise 0.3 | Weight 2, noise 0.1 |
| --- | --- | --- | --- |
| 5 | 0.645 | 0.754 | 0.754 |
| 10 | 0.837 | 0.866 | 0.895 |
| 20 | 0.965 | 0.916 | 0.985 |
| 50 | 1.091 | 0.890 | 1.066 |

The values are buyer surplus per session when every buyer uses the rule. With 50 sellers, neither exploring rule beats the ordinary one. The noise should shrink as the number of sellers grows.

### 7. Sharing price reports

In a market with 20 stores and hidden prices, agents that share what they find cut the total cost of a purchase by about 11%. They pay the same prices but visit about one store instead of five.

| Situation | Average total cost |
| --- | --- |
| No sharing | 0.70 |
| Sharing, prices change rarely | 0.62 |
| Sharing, 30% chance of change between buyers | 0.65 |
| Sharing plus a little random exploration | 0.59 |

Total cost is the price paid plus 0.02 per visit. Reports lose weight with age, so stale ones count for little.

- **Small groups benefit too.** A sharing group with 1% of buyers already cuts its members' cost by about 9%.
- **Exploration is a public good.** One agent's random visit helps the agents that come after it. Without it, agents settle on the first acceptable store.
- **Sharing makes sellers compete.** In the five-seller market, the average markup falls from 0.43 to 0.27 when prices are known through reports. Combined with the strict rule, it reaches 0.12.

**When stores quote different prices to different agents.** A store may give one visitor a private price, so one agent's report can mislead another.

| Private quotes | Trust every report | Discount the latest report | Cross-check the last 8 reports |
| --- | --- | --- | --- |
| 10% | 0.75 | 0.71 | 0.60 |
| 25% | 0.80 | 0.68 | 0.61 |

Not sharing costs 0.70. Blind trust is therefore worse than sharing nothing. Cross-checking looks for a price that several reports agree on, and it restores the gain.

### 8. Lying pays until someone checks

Without verification, a store announces a low price and charges a higher one on arrival. In this test all five stores lie and earn 8% to 15% more.

Lying stops paying when this holds:

```math
v \cdot T \gt \frac{\text{profit when lying} / \text{profit when honest} - 1}{\text{chance that a buyer visits the store}}
```

Here `v` is the chance that a visit exposes the lie and `T` is how many later buyers skip the store. In the simulation every store became honest once `v × T` reached about 0.4. With a 5% chance of exposure, skipping the store for eight buyers is enough.

A verification scheme could work like this:

1. The store signs each quoted price with a time and a validity period.
2. The agent attaches the signed quote or receipt to its report.
3. Other agents recheck a small random share of reports.
4. A store whose signed quote and final price differ is skipped for a set period.

The threshold assumes proof is reliable, agents act together, and a store cannot return under a new name. Fake reports from rivals were not simulated.

### 9. When should a store compete on price?

A store should cut its price when the extra sales outweigh the lost margin:

```math
\text{required sales growth} = \frac{\text{price cut}}{\text{markup} - \text{price cut}}
```

The share of strict agents decides whether that growth arrives. All figures compare with profit at the old prices.

| Strict agents | One store cuts alone | All stores cut | Store holds while rivals cut |
| --- | --- | --- | --- |
| 10% | +1% | −11% | −12% |
| 25% | +4% | −19% | −24% |
| 50% | +15% | −27% | −41% |
| 100% | +62% | −31% | −71% |

- **Worth fighting** when strict agents are common, or when the store's costs are lower than its rivals'.
- **Not worth it** when strict agents are about 10% or fewer, or when the store's costs are clearly higher. With a cost disadvantage of 0.10, its best profit falls by about 60%.
- **A trap for sellers.** Each store gains by cutting first, but all of them earn less once everyone follows.
- **A separate price for agents helps the store.** At 25% to 50% strict agents, a store earns 6% to 7% more by discounting only for them. This requires telling agents apart from other buyers.

### 10. Nine more hypotheses

Randomness helps when identical agents crowd the same store, but it does not break algorithmic collusion. Several tricks against agents stop paying once facts can be checked before the visit.

| Hypothesis | Result |
| --- | --- |
| Random search breaks tacit collusion between pricing algorithms | Not supported |
| Stores that detect agents make ordinary people pay more | Supported: people lose 14% |
| Hidden checkout fees fool agents | Supported unless nearly all agents know the full price in advance |
| Randomness helps when stock is limited | Supported, but live stock data works better |
| Relying on ratings invites fake reviews | Supported above a low rating weight |
| Waiting for the cheapest hour saves money | Only while few agents do it |
| Collecting bids beats visiting stores | Supported with enough bids and cheap bidding |
| An agent can take commissions without harming its user | Only below a sharp threshold |
| Buyers gain by proving they are valuable | Supported, most of all when such buyers are rare |

**Collusion.** Two Q-learning sellers captured 78% to 91% of the possible gain from colluding under every search rule tested. Randomness did not help. The strict price rule cut the learned markup from 0.77 to about 0.31, but the sellers still colluded within that lower range.

**Agents and people in one market.** With half the buyers using strict agents, a single shared price helps everyone. If stores detect agents perfectly and price separately, agents gain 13% and people lose 14%. People then have a reason to pose as agents, which is why proof of agent identity matters.

**Hidden fees.** When fees cannot be hidden, buyer surplus falls by about half, from 0.66 to 0.31. Fees disappear only when every agent knows the full price before visiting. At 90% informed agents they still reduce surplus to 0.28.

**Limited stock.** Ten stores each had 15 items for 100 buyers. With a trip cost of 0.10, moderate randomness cut the total cost by 19%, from 1.33 to 1.07. Sharing live stock data did better still, at 1.04 with no randomness.

**Fake reviews.** At a rating weight of 0.1 no store bought fake reviews. At 0.2 one of five did, and that wiped out the buyers' gain. Removing 70% of fakes made a weight of 0.3 safe. Results at weights of 0.5 and above were numerically unstable and are not used.

**Waiting for discounts.** When 1% of buyers are agents that wait, they pay a markup of 0.08 against 0.14 for people. At 30% the advantage disappears, because the crowd raises prices in the cheap hour. Agents that are also strict on price keep the saving. In this model agents react to yesterday's prices.

**Auctions and agents together.** The two can coexist. An agent can ask several stores for bids and then choose, or visit them one by one.

- For near-identical products, two bids already bring prices close to cost.
- For products where fit matters, the agent needs three to five bids to beat visiting eight stores.
- Bidding wins only if handling one bid costs less than about 0.015 to 0.02. A store visit costs 0.02.
- Sellers prefer visits. For moderately different products, their profit drops from 0.13 to 0.04 when five of them bid.

**Commissions.** If the agent weighs one unit of commission less than one unit of price, stores pay no commission and a price cut works better. Just above that point, stores switch to commissions and raise prices. Buyer surplus falls by 42% to 44% when commission outweighs price by only 10%. A simple rule follows: commission must never count for more than price in the ranking.

**Proof of buyer value.** Suppose a loyal buyer is worth 0.20 to a store, competition passes that on as a discount, and 10% of buyers are loyal.

- With no proof and no checks, everyone claims to be loyal and the discount shrinks to 0.02.
- With 30% of claims checked, about one in five ordinary buyers still lies, and the discount is 0.09.
- With signed proof, or with half of claims checked, loyal buyers get the full 0.20.

Proof is worth up to 0.18 per purchase here. That is an upper limit on what a certificate could charge. It is a small calculated model, not a market simulation.

### 11. Limits of what is shown

- All markets are synthetic. No real price or sales data is used.
- Equilibria are computed numerically. Existence and uniqueness are not proved.
- Most extensions rest on one to three random samples.
- Fake-review results at high rating weights are unstable, and the paper excludes them.
- The literature check is a handful of searches on 22 December 2026, not a full review.

### 12. Open problems

1. **Prove the tax.** Under what conditions on tastes and noise does buyer-side randomization always raise equilibrium prices?
2. **Characterize the best price weight.** Find λ as a function of noise, search cost and number of sellers. In the main setup it barely moves with noise.
3. **Design the noise.** Which noise distribution gives the most usable data for the smallest price increase?
4. **Sustain the commitment.** Each user is better off if others follow the strict rule and they do not. What keeps a group together: a shared service, membership rules or access to shared prices?
5. **Resist manipulation.** How should reports be verified when rivals plant fake ones or a store returns under a new name?

### 13. Where it might apply

- **Sales events.** Prices change daily, so old logs go stale. Waiting for discounts is tested above. Sellers who randomize their discounts have not been simulated.
- **Travel search.** An agent compares hotels with visible prices, while fit is learned only by reading the details.
- **Choosing API or model providers.** Prices are public, and quality is learned by testing.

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

## What comes next

A follow-up asks what happens to prices when agents favour the top of a list and platforms shuffle it. [Position tax: next steps to a realistic conclusion](docs/position-tax-next-steps.md) sets out the experiments, sample sizes and decision rules.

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
