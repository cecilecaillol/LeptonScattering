import matplotlib.pyplot as plt
import numpy as np
import mplhep as hep

# Apply CMS style
plt.style.use(hep.style.CMS)

# -----------------------------
# Placeholder input values
# -----------------------------
signals = [r"$e^\pm \mu^\pm$" + "\n(13 TeV)", r"$\mu^\pm \mu^\pm$" + "\n(13 TeV)", r"$e^\pm \mu^\pm$" + "\n(13.6 TeV)", r"$\mu^\pm \mu^\pm$" + "\n(13.6 TeV)"]

# Expected values
expected = np.array([0.291, 0.271, 0.302, 0.292])
expected_unc = np.array([0.106, 0.106, 0.106, 0.106]) * expected #2.5 el, 10 sda, 2 stat, 1.5 SF

# Multiplicative factors relative to expected
observed = np.array([1.0, 1.0, 1.0, 1.0]) * expected
observed_unc_down = np.array([0.69, 0.39, 0.44, 0.28]) * expected
observed_unc_up   = np.array([0.87, 0.46, 0.52, 0.32]) * expected
observed_unc = np.vstack([observed_unc_down, observed_unc_up])

# X positions
x = np.arange(len(signals))

# Small horizontal offset to separate expected/observed
offset = 0.12

# -----------------------------
# Create figure
# -----------------------------
fig, ax = plt.subplots(figsize=(8, 6))

# Expected points with error bars
ax.errorbar(
    x - offset,
    expected,
    yerr=expected_unc,
    fmt="o",
    markersize=8,
    capsize=4,
    linewidth=2,
    label="Theoretical"
)

# Observed points with error bars
ax.errorbar(
    x + offset,
    observed,
    yerr=observed_unc,
    fmt="s",
    markersize=8,
    capsize=4,
    linewidth=2,
    label="Measured"
)

# -----------------------------
# Axis formatting
# -----------------------------
ax.set_xticks(x)
ax.set_xticklabels(signals, fontsize=20)
ax.tick_params(axis="x", length=0)
ax.tick_params(axis="x", which="both", bottom=False, top=False)

ax.set_ylabel(r"Fiducial cross section (fb)", fontsize=16)
ax.set_xlabel("", fontsize=18)

# Optional: log scale if cross sections span orders of magnitude
# ax.set_yscale("log")

# Tick styling
ax.tick_params(axis="both", which="major", labelsize=16)

# Add grid (common in internal plots; optional for paper)
ax.grid(axis="y", linestyle="--", alpha=0.4)

# Legend
ax.legend(fontsize=20, loc="best")

# CMS label
hep.cms.label(
    "Preliminary",
    data=True,
    lumi=446,      # fb^-1 (placeholder)
    com="13-13.6",
    fontsize=24,
    year="",
    ax=ax
)

# Layout
plt.tight_layout()

# Save figure
plt.savefig("fid_xs.pdf")
plt.savefig("fid_xs.png", dpi=300)

