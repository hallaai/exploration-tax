# Position tax: next steps to a realistic conclusion

*A research plan, December 2026. Preliminary: the simulation code behind the numbers below is not published yet, and nothing here is peer reviewed.*

**The question.** AI shopping agents tend to favour products by their place in a list. The usual fix is to shuffle the list. What happens to prices when sellers respond?

**What a first simulation suggests.** With five sellers and an assumed bias, shuffling does not neutralise the bias. When the top slot is worth more than about 120% of the price to the agent, buyers did worse under a shuffle than with the best product on top, in all 12 test markets with moderate quality differences. Making cheaper products more likely to appear on top helped buyers at every bias tested, and cut sellers' revenue.

This plan lists what has to be done before that can be said about real markets. It follows on from [The Exploration Tax](../README.md).

## What can be claimed, and when

Each step allows one stronger sentence. No sentence is written before its evidence exists.

| Evidence | The sentence it allows |
| --- | --- |
| Have now: model with assumed bias | A strong enough position bias would make shuffling worse for buyers than a fixed order |
| Step 1: bias measured in current models | Models X and Y are biased enough for this to matter, and model Z is not |
| Step 2: market built from real data | In a market like hotel search, the tax would be about N%, with an interval |
| Step 3: sellers who react on their own | Sellers find the higher prices themselves, without being told the rule |
| Step 4: a trial on a live marketplace | Shuffling for agents raised prices by N% on this marketplace |

## Step 1. Measure the bias in real models

Plan for about 4,000 choices per model and list length. Fewer are not enough when a model is not very sensitive to price, and [published estimates](https://arxiv.org/html/2508.02630v3) suggest that most are not.

| Choices per model | If the true premium is 20% | If the true premium is 80% |
| --- | --- | --- |
| 400 | 0% to 43% | 46% to 144% |
| 1,000 | 9% to 37% | 57% to 113% |
| 2,000 | 12% to 29% | 65% to 101% |
| 4,000 | 15% to 26% | 68% to 94% |

*Where 95% of estimates fall, in simulated agents with a price coefficient of -2.*

- [ ] **Models.** Four current ones from at least three companies, including one small model. Record the exact version and date.
- [ ] **Products.** Five categories, from cheap and simple to expensive and complex. Randomise order, price, rating and brand name.
- [ ] **List length.** 5 and 10 products. The slot bonus may change with length.
- [ ] **Format.** Text, and the JSON that a shopping tool returns.
- [ ] **Instructions.** Three wordings, including one that tells the model to ignore the order.
- [ ] **Fixes on the agent's side.** Ask the same question in several orders and take the majority. Record the cost in extra calls.
- [ ] **Preregistration.** Fix the models, sample sizes and main measure before the first call, and publish that file with a date.

## Step 2. Build the market from real data

The Expedia hotel search data is a good public start, because part of its searches were shown in random order. That separates the effect of position from the quality of the hotel.

- **Size.** One study uses [51,510 sessions](https://arxiv.org/pdf/2210.16408) with the random order.
- **A human yardstick.** [Ursu](https://knowledge.uchicago.edu/record/1646/export/btex) finds an average position effect of $2.64 for people.
- **Access.** The data is [on Kaggle](https://www.kaggle.com/c/expedia-personalized-sort/data), under its own terms.

| Assumption now | Replace with |
| --- | --- |
| Every buyer uses the same biased agent | A mix of people and several models, with the agent share from 0% to 100% |
| The same bonus for every product | A bonus that varies by product and request, as measured in step 1 |
| Quality drawn at random | Hotel ratings, stars and prices from the data |
| Zero costs | Costs that make the model reproduce the observed prices |
| Five sellers | Lists of 10 to 30, as shoppers see them |
| No paid placement | A slot sold by auction, and a commission on sales |

Change one assumption at a time and report the effect of each.

## Step 3. Let sellers react on their own

- [ ] **Sellers who learn from sales.** Reuse the learning sellers in [`src/scale_and_learning.c`](../src/scale_and_learning.c). Check whether they reach the predicted prices, and how long it takes.
- [ ] **Language models as sellers.** [Magentic Marketplace](https://arxiv.org/html/2510.25779v1) is an open starting point. Its prices are static, so repricing has to be added.
- [ ] **Compare four rules.** Best on top, shuffled, cheaper products more likely on top, and an agent that takes a majority over several orders.
- [ ] **Try to break the cheaper-first rule.** Let sellers cut quality, hide fees or split one product into several listings.
- [ ] **Report who pays.** Buyers, sellers, the platform's commission, and people without an agent, separately.

## Step 4. Test on a live marketplace

A partner switches the order rule for agent traffic by week or by region, and prices are followed long enough for sellers to notice. An ordinary A/B test between shoppers would miss the effect, because both groups face the same prices.

## Decision rules

Set in advance, so that the data decides.

| If step 1 shows | Then |
| --- | --- |
| At least one widely used model values the top slot above 60% of the price, interval included | Continue as planned |
| All models fall between 10% and 60% | Drop the claim that shuffling backfires, and lead with the cheaper-first rule |
| All models fall below 10% | Publish a short note: the bias is too small to move prices |
| Models lean towards different slots | Study the mix, since opposite biases may cancel out |

The 60% line comes from the simulation, where the switch happened between about 60% and 110% of the price. Recompute it after step 2.

## Get involved

Comments, related work and offers of marketplace data are welcome in the [issues](https://github.com/hallaai/exploration-tax/issues).
