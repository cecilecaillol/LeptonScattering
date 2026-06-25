#!/usr/bin/env python3

import os
import uproot
import numpy as np
import matplotlib.pyplot as plt
import mplhep as hep

# -----------------------------------------------------------------------------
# Style
# -----------------------------------------------------------------------------

plt.style.use(hep.style.CMS)

# -----------------------------------------------------------------------------
# Input / output
# -----------------------------------------------------------------------------

file_el  = "output/output_gen/epmp_el_gen.root"
file_sda = "output/output_gen/epmp_sda_gen.root"

output_dir = "plots_gen"
os.makedirs(output_dir, exist_ok=True)

# -----------------------------------------------------------------------------
# Open ROOT files
# -----------------------------------------------------------------------------

f_el = uproot.open(file_el)
f_sda = uproot.open(file_sda)

# Keep only TH1 objects that exist in both files
common_hists = sorted(
    set(k.split(";")[0] for k in f_el.keys())
    & set(k.split(";")[0] for k in f_sda.keys())
)

print(f"Found {len(common_hists)} common histograms")

xaxis_titles = {
    "h_pt1": r"Leading lepton $p_{T}$ (GeV)",
    "h_pt2": r"Second lepton $p_{T}$ (GeV)",
    "h_pt3": r"Third lepton $p_{T}$ (GeV)",
    "h_pt4": r"Fourth lepton $p_{T}$ (GeV)",
    "h_eta1": r"Leading lepton $\eta$",
    "h_eta2": r"Second lepton $\eta$",
    "h_eta3": r"Third lepton $\eta$",
    "h_eta4": r"Fourth lepton $\eta$",
    "h_os12": "Leading leptons charge product",
    "h_dr12": r"$\Delta R(l_{1},l_{2})$",
    "h_ptbalance_12": r"$p_{T}$ balance ($l_{1},l_{2}$)",
    "h_ptbalance_123": r"$p_{T}$ balance ($l_{1},l_{2},l_{3}$)",
    "h_ptbalance_1234": r"$p_{T}$ balance ($l_{1},l_{2},l_{3},l_{4}$)"
}

# -----------------------------------------------------------------------------
# Loop over histograms
# -----------------------------------------------------------------------------

for hist_name in common_hists:

    obj_el = f_el[hist_name]
    obj_sda = f_sda[hist_name]

    # Skip non-TH1 objects
    if not hasattr(obj_el, "to_numpy") or not hasattr(obj_sda, "to_numpy"):
        continue

    values_el, edges_el = obj_el.to_numpy()
    values_sda, edges_sda = obj_sda.to_numpy()

    # Require identical binning
    if not np.allclose(edges_el, edges_sda):
        print(f"Skipping {hist_name}: incompatible binning")
        continue

    # Normalize to unity
    integral_el = np.sum(values_el)
    integral_sda = np.sum(values_sda)

    if integral_el > 0:
        values_el = values_el / integral_el

    if integral_sda > 0:
        values_sda = values_sda / integral_sda

    # -------------------------------------------------------------------------
    # Plot
    # -------------------------------------------------------------------------

    fig, ax = plt.subplots(figsize=(8, 6))

    hep.histplot(
        values_el,
        edges_el,
        ax=ax,
        histtype="step",
        linewidth=2,
        label="elastic",
    )

    hep.histplot(
        values_sda,
        edges_sda,
        ax=ax,
        histtype="step",
        linewidth=2,
        label="semi-dissociative",
    )

    #ax.set_xlabel(hist_name)
    xlabel = xaxis_titles.get(hist_name, hist_name)
    ax.set_xlabel(xlabel)
    ax.set_ylabel("Normalized entries")

    ax.legend()

    # No canvas title
    ax.set_title("")

    # Optional CMS label
    hep.cms.text("Simulation", ax=ax)

    fig.tight_layout()

    outname = os.path.join(output_dir, f"epmp_{hist_name}.pdf")
    fig.savefig(outname)

    # Optional PNG copy
    fig.savefig(outname.replace(".pdf", ".png"))

    plt.close(fig)

    print(f"Saved {outname}")

print("Done.")
