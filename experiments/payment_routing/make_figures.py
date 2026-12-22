"""Figures for the payment-routing experiment."""
import numpy as np, matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

C = {"blue": "#2b6cb0", "grey": "#888888", "red": "#c0504d", "green": "#2e7d32"}

w = np.loadtxt("sweep_weight.txt")
ws = np.unique(w[:, 0])
tc = [w[w[:, 0] == x][:, 1].mean() for x in ws]
dec = [w[w[:, 0] == x][:, 2].mean() for x in ws]
fee = [w[w[:, 0] == x][:, 3].mean() for x in ws]
base = tc[0]

fig, ax = plt.subplots(1, 2, figsize=(10, 3.8))
ax[0].plot(ws, [t / base for t in tc], "o-", color=C["red"])
ax[0].axhline(1, color="k", lw=.8, ls="--")
ax[0].set_xlabel("Commission weight w in routing score")
ax[0].set_ylabel("True customer cost (rel. to value-aware)")
ax[0].set_title("Routing by fee alone backfires")
ax[0].grid(alpha=.25)
ax[1].plot(ws, dec, "o-", color=C["red"], label="Decline rate")
ax[1].plot(ws, fee, "s--", color=C["blue"], label="Avg fee paid")
ax[1].set_xlabel("Commission weight w")
ax[1].set_ylabel("Rate")
ax[1].set_title("Cheaper fee, more declines")
ax[1].legend(fontsize=8); ax[1].grid(alpha=.25)
plt.tight_layout(); plt.savefig("fig_commission_weight.png", dpi=130)

o = np.loadtxt("sweep_ope.txt")
es = np.unique(o[:, 0])
ne = [o[o[:, 0] == x][:, 4].mean() for x in es]
ie = [o[o[:, 0] == x][:, 5].mean() for x in es]
fig, ax = plt.subplots(figsize=(6.2, 4.2))
ax.plot(es * 100, ne, "o-", color=C["grey"], label='Naive "held-fixed" estimate')
ax.plot(es * 100, ie, "s-", color=C["green"], label="Off-policy (IPS) estimate")
ax.set_xlabel("Exploration in routing (% random)")
ax.set_ylabel("Error vs true cost of the new rule")
ax.set_title("A little routing randomness makes\nnew pricing rules evaluable offline")
ax.legend(fontsize=9); ax.grid(alpha=.25)
plt.tight_layout(); plt.savefig("fig_offpolicy.png", dpi=130)
print("figures written")
