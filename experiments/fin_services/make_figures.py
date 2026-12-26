"""Figures for the financial-services (AML) cascade experiment."""
import numpy as np, matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

C = {"blue": "#2b6cb0", "grey": "#888888", "red": "#c0504d", "green": "#2e7d32"}

r = np.loadtxt("sweep_rho.txt")
rho = np.unique(r[:, 0])
catch = [r[r[:, 0] == x][:, 3].mean() for x in rho]
cost = [r[r[:, 0] == x][:, 2].mean() for x in rho]
blind = [r[r[:, 0] == x][:, 6].mean() for x in rho]
escal = [r[r[:, 0] == x][:, 5].mean() for x in rho]

fig, ax = plt.subplots(1, 2, figsize=(10, 3.8))
ax[0].plot(rho, catch, "o-", color=C["green"], label="Catch rate (recall)")
ax[0].plot(rho, blind, "s--", color=C["red"], label="Blind-spot miss")
ax[0].set_xlabel("Ensemble correlation rho")
ax[0].set_ylabel("Rate")
ax[0].set_title("Correlated models agree - and miss together")
ax[0].legend(fontsize=8); ax[0].grid(alpha=.25)
ax[1].plot(rho, cost, "o-", color=C["blue"], label="Cost per item")
ax[1].plot(rho, escal, "^:", color=C["grey"], label="Escalation rate")
ax[1].set_xlabel("Ensemble correlation rho")
ax[1].set_ylabel("Cost / rate")
ax[1].set_title("...and escalate less, so look cheaper")
ax[1].legend(fontsize=8); ax[1].grid(alpha=.25)
plt.tight_layout(); plt.savefig("fig_correlation.png", dpi=130)

p = np.loadtxt("sweep_pareto.txt")
fig, ax = plt.subplots(figsize=(6, 4.2))
for rr, col, lab in [(0.2, C["green"], "Diverse ensemble (rho=0.2)"),
                     (0.8, C["red"], "Correlated ensemble (rho=0.8)")]:
    pr = p[np.abs(p[:, 0] - rr) < 1e-6]
    t1s = np.unique(pr[:, 1])
    cc = [pr[pr[:, 1] == x][:, 2].mean() for x in t1s]
    ca = [pr[pr[:, 1] == x][:, 3].mean() for x in t1s]
    ax.plot(cc, ca, "o-", color=col, label=lab)
ax.set_xlabel("Cost per item")
ax.set_ylabel("Catch rate (recall on illicit)")
ax.set_title("Cost-catch frontier: diversity dominates")
ax.legend(fontsize=9); ax.grid(alpha=.25)
plt.tight_layout(); plt.savefig("fig_pareto.png", dpi=130)
print("figures written")
