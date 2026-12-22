"""Draw the paper's figures from results/ (needs matplotlib). Run from the repository root."""
import csv, glob
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

plt.rcParams.update({"font.size": 11, "axes.spines.top": False, "axes.spines.right": False,
                     "axes.grid": True, "axes.grid.axis": "y", "grid.color": "#e5e5e5"})
GREY, BLUE = "#8a8a84", "#2a78d6"

def save(fig, name):
    fig.tight_layout()
    fig.savefig(f"figures/{name}.png", dpi=160, facecolor="white")
    fig.savefig(f"paper/{name}.pdf")

rows = [r for r in csv.reader(open("results/sweep.csv")) if r[0] == "base"]
def line(weight):
    pts = sorted((float(r[6]), float(r[13]), float(r[8])) for r in rows if float(r[7]) == weight and float(r[6]) != .05)
    return [100 * p[1] for p in pts], [p[2] for p in pts]
fig, ax = plt.subplots(figsize=(8, 4.5))
for w, c, label, dy in ((1, GREY, "True price weight (λ = 1)", -.022), (2.5, BLUE, "Committed price weight (λ = 2.5)", .012)):
    x, y = line(w)
    ax.plot(x, y, "o-", color=c, lw=2)
    ax.text(25, y[3] + dy, label, color=c, weight="bold")
base = line(1)[1][0]
ax.axhline(base, color=GREY, ls="--", lw=1)
ax.text(100, base + .006, f"No exploration, λ = 1: {base:.3f}", ha="right", color="#555")
ax.set(ylim=(.58, .8), xlabel="Effective sample size for testing other first visits, % of logs", ylabel="Buyer surplus per session")
save(fig, "exploration")

d = {}
for f in ["results/adoption.csv"] + glob.glob("results/seeds/adoption_*.csv"):
    for r in csv.reader(open(f)):
        d.setdefault(float(r[3]), []).append((float(r[4]), float(r[5])))
ph = sorted(d)
fig, ax = plt.subplots(figsize=(8, 4.5))
for k, c, sel in ((1, GREY, [p for p in ph if p < 1]), (0, BLUE, [p for p in ph if p > 0])):
    m = [sum(v[k] for v in d[p]) / len(d[p]) for p in sel]
    ax.fill_between([100 * p for p in sel], [min(v[k] for v in d[p]) for p in sel], [max(v[k] for v in d[p]) for p in sel], color=c, alpha=.25, lw=0)
    ax.plot([100 * p for p in sel], m, "o-", color=c, lw=2, ms=4)
b = sum(v[1] for v in d[0]) / len(d[0])
ax.axhline(b, color=GREY, ls="--", lw=1)
ax.text(100, b - .022, f"Nobody uses it: {b:.3f}", ha="right", color="#555")
ax.text(14, .72, "Everyone else", color=GREY, weight="bold")
ax.text(29, .555, "Buyers using the strict rule", color=BLUE, weight="bold")
ax.set(ylim=(.4, .82), xlabel="Share of buyers using the strict rule, %", ylabel="Buyer surplus per session")
save(fig, "adoption")
