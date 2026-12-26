"""Draw the two figures for the retail-energy experiment."""
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

C = {"blue": "#2b6cb0", "grey": "#888888", "red": "#c0504d"}

# Adoption sweep -------------------------------------------------------------
a = np.loadtxt("sweep_adopt.txt")
ad = np.unique(a[:, 0])
peak = [a[a[:, 0] == x][:, 2].mean() for x in ad]
bill = [a[a[:, 0] == x][:, 3].mean() for x in ad]
ab = [a[a[:, 0] == x][:, 5].mean() for x in ad]
nb = [a[a[:, 0] == x][:, 6].mean() for x in ad]
base = bill[0]

fig, ax = plt.subplots(1, 2, figsize=(10, 3.8))
ax[0].plot(ad * 100, peak, "o-", color=C["red"])
ax[0].set_xlabel("Adoption of synchronized agents, %")
ax[0].set_ylabel("Peak slot load")
ax[0].set_title("Peak grows with adoption")
ax[0].grid(alpha=.25)
ax[1].plot(ad * 100, [x / base for x in bill], "o-", color=C["blue"], label="Everyone (mean bill)")
ax[1].plot(ad[1:] * 100, [ab[i] / base for i in range(1, len(ad))], "s--", color=C["red"], label="Agent users")
ax[1].plot(ad * 100, [x / base for x in nb], "^:", color=C["grey"], label="Non-users")
ax[1].axhline(1, color="k", lw=.8, ls="--")
ax[1].set_xlabel("Adoption of synchronized agents, %")
ax[1].set_ylabel("Bill relative to no agents")
ax[1].set_title("The exploration tax (no desync)")
ax[1].legend(fontsize=8)
ax[1].grid(alpha=.25)
plt.tight_layout()
plt.savefig("fig_adoption.png", dpi=130)

# Noise sweep ----------------------------------------------------------------
n = np.loadtxt("sweep_noise_fine.txt")
sg = sorted(set(n[:, 1]))
npeak = [n[n[:, 1] == x][:, 2].mean() for x in sg]
npk_sd = [n[n[:, 1] == x][:, 2].std() for x in sg]
nbill = [n[n[:, 1] == x][:, 3].mean() for x in sg]

fig, ax = plt.subplots(1, 2, figsize=(10, 3.8))
ax[0].errorbar(sg, npeak, yerr=npk_sd, fmt="o-", color=C["blue"], capsize=3)
ax[0].set_xlabel("Agent noise level sigma")
ax[0].set_ylabel("Peak slot load")
ax[0].set_title("A little noise collapses the peak\n(full adoption)")
ax[0].grid(alpha=.25)
ax[1].plot(sg, nbill, "o-", color=C["blue"])
ax[1].set_xlabel("Agent noise level sigma")
ax[1].set_ylabel("Mean household bill")
ax[1].set_title("Bill vs noise")
ax[1].grid(alpha=.25)
plt.tight_layout()
plt.savefig("fig_noise.png", dpi=130)
print("figures written")
