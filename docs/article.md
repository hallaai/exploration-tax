# The Exploration Tax: When Shopping Agents Explore, Who Pays?

*Simulations of pricing and search in a multi-agent economy*

**Sergei Aleshkin**, December 2026. This is the plain-language version. The [paper](../paper/paper.pdf) has the proofs, repeated samples and limitations. The headline figures match the paper.

**Main conclusion: commitment is behavior, not an announcement.** Sellers do not need to believe anything an agent says. If enough buyers reliably walk away from high prices, each seller sees it in its own sales and cuts its price.

The simulations support four findings:

1. Exploring at random raises prices. A stricter price rule can more than offset this when there are few sellers.
2. The strict rule only pays when close to half of buyers use it. One agent alone just loses good purchases.
3. Agents gain by sharing prices, as long as they cross-check reports.
4. Stores tell the truth when lies are exposed often enough and cost them enough visits.

Status: simulation results on synthetic markets, plus four short proofs in the paper. Whether exploration always raises prices is open.

**Contents**

- [What differs from the original paper](#what-differs-from-the-original-paper)
- [The model](#the-model)
- [Two things that can be shown directly](#two-things-that-can-be-shown-directly)
- [Simulation results](#simulation-results)
- [How sellers learn the rule without being told](#how-sellers-learn-the-rule-without-being-told)
- [More sellers](#more-sellers)
- [Should agents share what they find?](#should-agents-share-what-they-find)
- [When does lying pay, and how to verify](#when-does-lying-pay-and-how-to-verify)
- [When should a store compete on price?](#when-should-a-store-compete-on-price)
- [Nine more hypotheses](#nine-more-hypotheses)
- [What is new and what is not](#what-is-new-and-what-is-not)
- [Open problems](#open-problems)
- [Where to apply it](#where-to-apply-it)
- [Sources](#sources)

## What differs from the original paper

[Stochastic Generalised Second-Price Auctions](https://arxiv.org/abs/2612.26479) (Jeunen, Koepke, Wang, December 2026) randomizes how a platform ranks ads. This note randomizes how a buyer searches stores. It borrows the noise trick and does not claim it as new. The comparison uses that paper's abstract, not its full text.

|  | Original paper | This note |
| --- | --- | --- |
| Who randomizes | The ad platform | The buyer's agent |
| What is decided | One ranking of ads | A sequence: which store next, and when to stop |
| Who sets the price | The auction, through a critical price | Sellers, who post their own prices |
| Effect on incentives | Unchanged for value-maximizing advertisers | Changed: sellers raise prices |
| Main question | How to explore at little revenue cost | How to explore without paying higher prices |
| Remedy | Scale-invariant Fréchet noise | A committed extra weight on price |
| Evidence | Replay of 100M production auctions | Simulated market equilibrium |

The key difference is the price. An auction can recompute its price to protect incentives. A buyer facing posted prices has no such lever, so exploration changes the market it is measuring.

## The model

Each of n sellers posts a visible price. How well a product fits is hidden until the agent opens the store, at cost s. With known prices this is Weitzman's Pandora's Box problem ([survey](https://arxiv.org/abs/2308.12242)): rank stores by an index and stop when nothing unopened looks better.

The agent follows a stable rule with two settings:

```math
a_i = q_i + v_i + r - \lambda p_i, \qquad \text{visit order} = \text{sort by } a_i + \sigma \cdot \text{Gumbel noise}
```

- **σ, exploration.** Zero gives a fixed order. Higher values shuffle it, mostly among near-ties.
- **λ, price weight.** One matches the user's true preferences. Above one, the agent acts more price-sensitive than the user.

Here q is known quality, v is the user's visible taste and r is the search threshold set by s. The agent stops when its best find beats every unopened a. With σ = 0 and λ = 1 this is exactly Weitzman's rule. Sellers set their best prices against the rule. They can be told it or learn it from their sales, as tested below.

## Two things that can be shown directly

**The logs give exact probabilities, even with early stopping.** Given what the agent has already seen, stopping involves no chance. The probability of a visit sequence is therefore a product of softmax terms:

```math
P(i_1,\dots,i_K \mid \text{log}) = \prod_{k=1}^{K} \frac{e^{a_{i_k}/\sigma}}{\sum_{j \text{ unopened}} e^{a_j/\sigma}}
```

A different search rule can then be evaluated from old logs, as long as the logged rule could have produced its visits.

**Shuffling the order does not cure Diamond's paradox.** Suppose prices are hidden until a store is opened and products are identical. The visit order cannot react to a price nobody has seen. A seller can still add slightly less than the search cost without losing a visitor, so prices climb to the monopoly level. The results below therefore need visible prices, such as a feed or an API.

## Simulation results

With 5 sellers and every buyer using the rule, the best price weight found is about 2.5 times the user's own, at every noise level tested. There is no single best noise level without putting a value on data. Noise of 0.3 is a reasonable compromise.

![Committing to weigh price more pays for exploration](../figures/exploration.png)

*5 sellers, search cost 0.02, 600,000 sessions per point. Points run from noise 0 (left) to 1 (right).*

Average buyer surplus per session, after sellers adjust prices\
Usable share of the logs for testing other first visits

**Exploration alone costs the buyer twice.** At noise 0.2 and true price weight, surplus falls 3.42% (standard error 0.08, five samples). Holding prices fixed, the fall is 1.50%. The rest comes from sellers raising their average markup by about 0.0125. The price response accounts for 56% of the loss, so a test that keeps prices fixed misses about half the cost.

**A committed price weight more than covers it.** With weight 2.5 and noise 0.2, surplus is 0.758 against 0.647 without exploration, a gain of 17% (five samples). With noise 0.3, about 65% of the logs become usable for testing other first visits, against none without noise.

**Too much price weight backfires.** At weight 6 the agent rejects good products, only 74% of sessions end in a purchase, and surplus drops below the baseline.

**The gain comes mostly from sellers.** Their profit falls from 0.271 to 0.120 per session at the recommended settings. Buyer surplus and profit combined fall about 5%, so this helps the buyer, not the market as a whole.

### Checks

- **Off-policy estimates:** across six random seeds, estimates built from the randomized logs average 0.767 against a true value of 0.766. The uncorrected log average is 0.758.
- **Other markets:** in seven market variants, each with noise 0 and 0.2, varying sellers, search cost, tastes and quality spread, the best weight tested was 1.5 to 3. Gains over true weight at the same noise were 11% to 38%.
- **Equilibrium:** at weight 2.5 no seller could gain more than about 0.1% profit by changing price. Some runs at weight 4 or more failed this check and are not used for conclusions about the optimum.

## How sellers learn the rule without being told

Sellers were given no information about the agent. Each one tested slightly higher and lower prices and watched only its own sales. The buyers' rule changed silently at the start.

The average markup fell from about 0.26 to 0.12 within 25 rounds of 2,000 shopping sessions. That matches the level reached when sellers know the rule. The result held in three random runs.

### One agent is not enough

![The strict rule pays off only when close to half of buyers use it](../figures/adoption.png)

*5 sellers, noise 0.3, price weight 2.5, 200,000 sessions per point. Sellers charge everyone the same price.*

Average buyer surplus per session, after sellers adjust prices\
Share of buyers using the strict rule

When 1% of buyers use the strict rule, they do about 31% worse than ordinary buyers, because prices barely move. They break even at about 42% adoption. Even then, everyone else gains more, since they enjoy the lower prices without rejecting good products.

The rule therefore suits a large shopping service or a group of agents, not a lone buyer.

## More sellers

More competition lowers prices by itself, so the strict rule matters less. Exploration also gets more expensive, because the agent opens many more stores.

| Sellers | Ordinary rule, no noise | Weight 2.5, noise 0.3 | Weight 2, noise 0.1 |
| --- | --- | --- | --- |
| 5 | 0.645 | 0.754 | 0.754 |
| 10 | 0.837 | 0.866 | 0.895 |
| 20 | 0.965 | 0.916 | 0.985 |
| 50 | 1.091 | 0.890 | 1.066 |

The values are buyer surplus per session when all buyers use the rule. With 50 sellers, neither exploring rule beats the ordinary one. Noise should shrink as the number of sellers grows.

## Should agents share what they find?

Yes. In a market with 20 stores and hidden prices, sharing cut the total cost of a purchase by about 11%. Agents paid the same price but visited one store instead of about five.

| Situation | Average total cost |
| --- | --- |
| No sharing | 0.70 |
| Sharing, prices change rarely | 0.62 |
| Sharing, 30% chance of change between buyers | 0.65 |
| Sharing plus a little random exploration | 0.59 |

Total cost is the price paid plus 0.02 per visit. Reports are discounted by age, so stale ones carry little weight.

- **Small groups benefit too.** A sharing group with 1% of buyers already cuts its members' cost by about 9%.
- **Exploration becomes a public good.** One agent's random visit helps the next ones. Without it, agents settle on the first acceptable store.
- **Sharing makes sellers compete.** In the 5-seller market, sellers lower their average markup from 0.43 to 0.27 when all prices are known through reports. Combined with the strict rule it reaches 0.12.

### When stores quote different prices to different agents

Here a store sometimes gives a visitor a private price, so one agent's report can mislead another.

| Private quotes | Trust every report | Discount the latest report | Cross-check the last 8 reports |
| --- | --- | --- | --- |
| 10% | 0.75 | 0.71 | 0.60 |
| 25% | 0.80 | 0.68 | 0.61 |

Not sharing costs 0.70. Blind trust is therefore worse than not sharing at all. Cross-checking looks for a price that several reports agree on, and it restores the gain.

## When does lying pay, and how to verify

A store says whatever earns more. In this test it announces a low price and charges a higher one on arrival. Without verification, all five stores lie and earn 8% to 15% more.

Lying stops paying when this holds:

```math
v \cdot T \gt \frac{\text{profit when lying} / \text{profit when honest} - 1}{\text{chance that a buyer visits the store}}
```

Here v is the chance that a visit exposes the lie, and T is how many later buyers skip the store. In the simulation, every store became honest once v × T reached about 0.4. With a 5% chance of exposure, skipping the store for eight buyers is enough.

Verification could work like this:

1. The store signs each quoted price with a time and a validity period.
2. The agent attaches the signed quote or receipt to its report.
3. Other agents recheck a small random share of reports.
4. A store whose signed quote and final price differ is skipped for a set period.

The threshold assumes proof is reliable, agents act together, and a store cannot return under a new name. Fake reports from rivals were not simulated.

## When should a store compete on price?

A store should cut its price when the extra sales outweigh the lost margin:

```math
\text{required sales growth} = \frac{\text{price cut}}{\text{markup} - \text{price cut}}
```

The share of price-strict agents decides whether that growth arrives. All figures compare with profit at the old prices.

| Strict agents | One store cuts alone | All stores cut | Store holds while rivals cut |
| --- | --- | --- | --- |
| 10% | +1% | −11% | −12% |
| 25% | +4% | −19% | −24% |
| 50% | +15% | −27% | −41% |
| 100% | +62% | −31% | −71% |

- **Worth fighting:** when strict agents are common, or when the store has lower costs than its rivals.
- **Not worth it:** when strict agents are about 10% or fewer, or when the store's costs are clearly higher. With a cost disadvantage of 0.10, its best profit falls by about 60%.
- **It is a trap for sellers.** Each store gains by cutting first, but all of them earn less once everyone follows.
- **A separate price for agents helps the store.** At 25% to 50% strict agents, it earns 6% to 7% more by discounting only to them. This requires telling agents apart from other buyers.

## Nine more hypotheses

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

### Collusion

Two sellers used Q-learning, a standard self-learning pricing algorithm. They captured 78% to 91% of the possible gain from colluding under every search rule tested. Randomness did not help. The strict price rule cut the learned markup from 0.77 to about 0.31, but the sellers still colluded within that lower range.

### Agents and people in the same market

With half the buyers using strict agents, everyone benefits from one shared price. If stores detect agents perfectly and price separately, agents gain 13% and people lose 14%. People also gain a reason to pose as agents, which is why proof of agent identity matters.

### Hidden fees

When stores can advertise below cost, fees do no net harm here: they are offset by lower list prices. When they cannot, buyer surplus falls by about half, from 0.66 to 0.31. Fees disappear only when every agent knows the full price before visiting. At 90% informed, they are still 0.28.

### Limited stock

Ten stores each had 15 items for 100 buyers. With a trip cost of 0.10, moderate randomness cut the total cost by 19%, from 1.33 to 1.07. Sharing live stock data did better still, at 1.04 with no randomness.

### Fake reviews

At a rating weight of 0.1 no store bought fake reviews. At 0.2 one of five did, and it wiped out the buyers' gain. Removing 70% of fakes made a weight of 0.3 safe. Results for weights of 0.5 and above were numerically unstable and are not used.

### Waiting for discounts

When 1% of buyers are agents that wait, they pay a markup of 0.08 against 0.14 for people. At 30% the advantage is gone, because the crowd raises prices in the cheap hour. Agents that are also strict on price keep the saving. In this model agents react to yesterday's prices.

### Auctions and agents together

The two can coexist. An agent can ask several stores for bids and then choose, or visit stores one by one.

- **Near-identical products:** two bids already bring prices close to cost. With visits, prices settle wherever buyers expect them to, from 0.06 to 0.55 in the runs.
- **Products where fit matters:** the agent needs three to five bids to beat visiting eight stores.
- **Cost limit:** bidding wins only if handling one bid costs less than about 0.015 to 0.02. A store visit costs 0.02.
- **Sellers prefer visits.** For moderately different products, their profit drops from 0.13 to 0.04 when five of them bid.

### Agents that take commissions

If the agent weighs one unit of commission less than one unit of price, stores pay no commission: a price cut works better. Just above that point, stores switch to commissions and raise prices. Buyer surplus falls by 42% to 44% when commission outweighs price by only 10%.

A simple rule follows: commission must never count for more than price in the ranking.

### Proving a buyer's value

Suppose a loyal buyer is worth 0.20 to a store, competition passes that on as a discount, and 10% of buyers are loyal.

- **No proof and no checks:** everyone claims to be loyal, so the discount shrinks to 0.02.
- **30% of claims checked:** about one in five ordinary buyers still lies, and the discount is 0.09.
- **Signed proof, or half of claims checked:** loyal buyers get the full 0.20.

Proof is worth up to 0.18 per purchase here. That is an upper limit on what a certificate could charge. This is a small calculated model, not a market simulation.

## What is new and what is not

The candidate contribution is the exploration tax: how much of the cost of buyer-side exploration comes from the price response of sellers, with sequential search and partial adoption. A handful of searches on 22 December 2026 found no paper with this combination. That is not a full literature review.

| Ingredient | Already known from |
| --- | --- |
| Multiplicative noise and Plackett–Luce propensities | [Jeunen, Koepke, Wang 2026](https://arxiv.org/abs/2612.26479) |
| Price competition against Weitzman search with visible prices | [Choi, Dai, Kim 2018](https://doi.org/10.3982/ECTA14837) |
| Better agent search can weaken competition | [Lucier et al. 2026](https://arxiv.org/abs/2603.25893) |
| A buyer-optimal algorithm amplifies price sensitivity to lower prices | [Ichihashi, Smolin 2025](https://arxiv.org/abs/2309.12122) |
| Steering demand toward price cutters lowers prices | [Johnson, Rhodes, Wildenbeest 2023](https://doi.org/10.3982/ECTA19978) |
| One seller pricing access to Pandora's boxes | [Chawla et al. 2026](https://arxiv.org/abs/2607.23359) |

The strict price weight is therefore an instance of the principle in Ichihashi and Smolin, not a new idea. What this note adds is costly sequential search, exploration and partial adoption.

Price sharing among consumers is also an established topic, for example in [Information Acquisition and Diffusion in Markets](https://arxiv.org/abs/2109.15288). The sharing, lying and price-cutting results here illustrate the model and are not claimed as new theory.

## Open problems

1. **Prove the tax.** Under what conditions on tastes and noise does buyer-side randomization always raise equilibrium prices?
2. **Characterize the best price weight.** Find λ as a function of noise, search cost and number of sellers. In the main setup it barely moves with noise.
3. **Design the noise.** Which noise distribution gives the most usable data for the smallest price increase?
4. **Sustain the commitment.** Each user is better off if others follow the strict rule and they do not. What keeps a group together: a shared service, membership rules or access to shared prices?
5. **Resist manipulation.** How should reports be verified when rivals plant fake ones or a store returns under a new name?

## Where to apply it

- **Sales events.** Prices change daily, so old logs go stale. Waiting for discounts is tested above. Sellers who randomize their discounts have not been simulated.
- **Travel search.** An agent compares hotels with visible prices, while fit is learned only by reading the details.
- **Choosing API or model providers.** Prices are public, and quality is learned by testing.

## Sources

These were consulted as abstracts or search extracts, not read in full.

- [Stochastic Generalised Second-Price Auctions](https://arxiv.org/abs/2612.26479), Jeunen, Koepke, Wang, 2026
- [Recent Developments in Pandora's Box Problem](https://arxiv.org/abs/2308.12242), Beyhaghi, Cai, 2023
- [Consumer Search and Price Competition](https://doi.org/10.3982/ECTA14837), Choi, Dai, Kim, 2018
- [Agentic Markets: Equilibrium Effects of Improving Consumer Search](https://arxiv.org/abs/2603.25893), Lucier et al., 2026
- [Platform Design When Sellers Use Pricing Algorithms](https://doi.org/10.3982/ECTA19978), Johnson, Rhodes, Wildenbeest, 2023
- [Pricing Pandora's Boxes](https://arxiv.org/abs/2607.23359), Chawla, Christou, Dang, Huang, 2026
- [Persuasion Produces the (Diamond) Paradox](https://arxiv.org/abs/2011.13900), Whitmeyer, 2021, for a summary of Diamond's result
- [Buyer-Optimal Algorithmic Recommendations](https://arxiv.org/abs/2309.12122), Ichihashi, Smolin, 2025
- [Information Acquisition and Diffusion in Markets](https://arxiv.org/abs/2109.15288), 2021
