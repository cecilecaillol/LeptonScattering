import ROOT
import uproot
import numpy as np
import matplotlib
matplotlib.use("Agg")  # batch mode
import matplotlib.pyplot as plt
import mplhep as hep

hep.style.use("CMS")

# -------------------------
# Configuration
# -------------------------
root_file = "output/output_feasibility_mumuSS_2024/Muon.root"
hist_names = [f"h_ptbalance_{i}" for i in range(11)]
hist_names.append("h_ptbalance_3to10")

# -------------------------
# Read histograms with ROOT
# -------------------------
f = ROOT.TFile.Open(root_file)

root_hists = {}
for name in hist_names:
    h = f.Get(name)
    if not h:
        raise RuntimeError(f"Histogram {name} not found")

    h = h.Clone(f"{name}_clone")
    h.SetDirectory(0)

    # Normalize to unity (required!)
    integral = h.Integral()
    if integral > 0:
        h.Scale(1.0 / integral)

    root_hists[name] = h

f.Close()

# -------------------------
# 1) KS probability matrix (ROOT KolmogorovTest)
# -------------------------
n = len(hist_names)
ks_matrix = np.zeros((n, n))

for i, hi in enumerate(hist_names):
    for j, hj in enumerate(hist_names):
        ks_matrix[i, j] = root_hists[hi].KolmogorovTest(root_hists[hj])


# Plot KS matrix
fig, ax = plt.subplots(figsize=(8, 7))
im = ax.imshow(ks_matrix, vmin=0, vmax=1, cmap="viridis")

ax.set_xticks(range(n))
ax.set_yticks(range(n))
labels = [f"Nt = {name.split('_')[-1]}" for name in hist_names]
ax.set_xticklabels(labels, rotation=45, ha="right")
ax.set_yticklabels(labels)

for i in range(n):
    for j in range(n):
        ax.text(
            j, i, f"{ks_matrix[i, j]:.2f}",
            ha="center", va="center",
            color="white", fontsize=8
        )

cbar = fig.colorbar(im, ax=ax)
cbar.set_label("KS probability")

ax.set_title("2024 mumu SS")
plt.tight_layout()
plt.savefig("ks_probability_matrix.png")
plt.close()

# -------------------------
# Helper: ROOT # numpy
# -------------------------
def th1_to_numpy(h):
    nb = h.GetNbinsX()
    edges = np.array([h.GetBinLowEdge(i+1) for i in range(nb)] +
                     [h.GetBinLowEdge(nb) + h.GetBinWidth(nb)])
    centers = 0.5 * (edges[:-1] + edges[1:])
    values = np.array([h.GetBinContent(i+1) for i in range(nb)])
    errors = np.array([h.GetBinError(i+1) for i in range(nb)])
    return centers, values, errors

# Reference histogram (Nt = 0)
c_ref, v_ref, e_ref = th1_to_numpy(root_hists["h_ptbalance_0"])
c_ref2, v_ref2, e_ref2 = th1_to_numpy(root_hists["h_ptbalance_3to10"])

# -------------------------
# 2) Overlaid distributions (X = 0-5) + ratio pad
# -------------------------
fig = plt.figure(figsize=(8, 8))

gs = fig.add_gridspec(
    2, 1,
    height_ratios=[3, 1],
    hspace=0.05
)

ax = fig.add_subplot(gs[0])
rax = fig.add_subplot(gs[1], sharex=ax)

for i in range(0, 6):
    name = f"h_ptbalance_{i}"
    c, v, e = th1_to_numpy(root_hists[name])

    # Main pad
    ax.errorbar(
        c, v, yerr=e,
        fmt="o", markersize=4, capsize=2,
        label=f"Nt = {i}",
        alpha=0.8
    )

    # Ratio pad
    ratio = np.full_like(v, np.nan, dtype=float)
    ratio_err = np.full_like(v, np.nan, dtype=float)

    mask = (v_ref > 0) & (v > 0)

    ratio[mask] = v[mask] / v_ref[mask]

    ratio_err[mask] = ratio[mask] * np.sqrt(
        (e[mask] / v[mask])**2 +
        (e_ref[mask] / v_ref[mask])**2
    )

    rax.errorbar(
        c,
        ratio,
        yerr=ratio_err,
        fmt="o",
        markersize=3,
        capsize=2,
        alpha=0.8
    )

ax.set_ylabel("Normalized entries")
ax.legend(fontsize=18)
hep.cms.text("Internal", ax=ax)

rax.axhline(1.0, color="black", linestyle="--", linewidth=1)
rax.set_xlabel(r"$p_{T}$ balance")
rax.set_ylabel("Ratio to Nt=0")
rax.set_ylim(0.0, 2.5)

plt.setp(ax.get_xticklabels(), visible=False)

plt.tight_layout()
plt.savefig("ptbalance_overlay_X0to5.png")
plt.close()

# -------------------------
# 3) Overlaid distributions (X = 6-10) + ratio pad
# -------------------------
fig = plt.figure(figsize=(8, 8))

gs = fig.add_gridspec(
    2, 1,
    height_ratios=[3, 1],
    hspace=0.05
)

ax = fig.add_subplot(gs[0])
rax = fig.add_subplot(gs[1], sharex=ax)

for i in range(6, 11):
    name = f"h_ptbalance_{i}"
    c, v, e = th1_to_numpy(root_hists[name])

    # Main pad
    ax.errorbar(
        c, v, yerr=e,
        fmt="o",
        markersize=4,
        capsize=2,
        label=f"Nt = {i}",
        alpha=0.8
    )

    # Ratio to Nt=0
    ratio = np.full_like(v, np.nan, dtype=float)
    ratio_err = np.full_like(v, np.nan, dtype=float)

    mask = (v_ref > 0) & (v > 0)

    ratio[mask] = v[mask] / v_ref[mask]

    ratio_err[mask] = ratio[mask] * np.sqrt(
        (e[mask] / v[mask])**2 +
        (e_ref[mask] / v_ref[mask])**2
    )

    rax.errorbar(
        c,
        ratio,
        yerr=ratio_err,
        fmt="o",
        markersize=3,
        capsize=2,
        alpha=0.8
    )

ax.set_ylabel("Normalized entries")
ax.legend(fontsize=18)
hep.cms.text("Internal", ax=ax)

rax.axhline(1.0, color="black", linestyle="--", linewidth=1)
rax.set_xlabel(r"$p_{T}$ balance")
rax.set_ylabel("Ratio to Nt=0")
rax.set_ylim(0.0, 2.0)

plt.setp(ax.get_xticklabels(), visible=False)

plt.tight_layout()
plt.savefig("ptbalance_overlay_X6to10.png")
plt.close()

# -------------------------
# 4) Overlaid distributions 0,1,2,3-10
# -------------------------
fig = plt.figure(figsize=(8, 8))

gs = fig.add_gridspec(
    2, 1,
    height_ratios=[3, 1],
    hspace=0.05
)

ax = fig.add_subplot(gs[0])
rax = fig.add_subplot(gs[1], sharex=ax)

for i in range(0, 3):
    name = f"h_ptbalance_{i}"
    c, v, e = th1_to_numpy(root_hists[name])

    # Main pad
    ax.errorbar(
        c, v, yerr=e,
        fmt="o",
        markersize=4,
        capsize=2,
        label=f"Nt = {i}",
        alpha=0.8
    )

    # Ratio to Nt=0
    ratio = np.full_like(v, np.nan, dtype=float)
    ratio_err = np.full_like(v, np.nan, dtype=float)

    mask = (v_ref2 > 0) & (v > 0)

    ratio[mask] = v[mask] / v_ref2[mask]

    ratio_err[mask] = ratio[mask] * np.sqrt(
        (e[mask] / v[mask])**2 +
        (e_ref2[mask] / v_ref2[mask])**2
    )

    rax.errorbar(
        c,
        ratio,
        yerr=ratio_err,
        fmt="o",
        markersize=3,
        capsize=2,
        alpha=0.8
    )

name = "h_ptbalance_3to10"
c, v, e = th1_to_numpy(root_hists[name])

# Main pad
ax.errorbar(
    c, v, yerr=e,
    fmt="o",
    markersize=4,
    capsize=2,
    label="Nt = 3-10",
    alpha=0.8
)


ax.set_ylabel("Normalized entries")
ax.legend(fontsize=18)
hep.cms.text("Internal", ax=ax)

rax.axhline(1.0, color="black", linestyle="--", linewidth=1)
rax.set_xlabel(r"$p_{T}$ balance")
rax.set_ylabel("Ratio to Nt 3-10")
rax.set_ylim(0.0, 2.0)

plt.setp(ax.get_xticklabels(), visible=False)

plt.tight_layout()
plt.savefig("ptbalance_overlay_inclusive.png")
plt.close()
