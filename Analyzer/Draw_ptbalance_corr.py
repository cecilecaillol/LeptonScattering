import uproot
import numpy as np
import matplotlib.pyplot as plt
import mplhep as hep

# CMS style
hep.style.use("CMS")


def plot_ptbalance(hist1,hist2,myfile):
    root_file = uproot.open(f"{myfile}")
    h_nom_name  = f"{hist1}"
    h_corr_name = f"{hist2}"

    # Read histograms
    h_nom  = root_file[h_nom_name]
    h_corr = root_file[h_corr_name]

    # Convert to numpy
    nom_vals, bin_edges = h_nom.to_numpy()
    corr_vals, _        = h_corr.to_numpy()

    # Normalize to unity
    if nom_vals.sum() > 0:
        nom_vals = nom_vals / nom_vals.sum()
    if corr_vals.sum() > 0:
        corr_vals = corr_vals / corr_vals.sum()

    # Determine y-axis max
    ymax = 1.1 * max(nom_vals.max(), corr_vals.max())

    # Create figure
    fig, ax = plt.subplots(figsize=(7, 6))
    #fig, ax = plt.subplots()

    # Plot histograms
    ax.step(
        bin_edges[:-1],
        nom_vals,
        where="post",
        label="Lepton tracks",
        linewidth=2,
    )
    ax.step(
        bin_edges[:-1],
        corr_vals,
        where="post",
        label="All tracks",
        linewidth=2,
        linestyle="--"
    )

    # Axes
    ax.set_xlabel(r"$p_{T}$ balance")
    ax.set_ylabel("Normalized events")
    ax.set_ylim(0.0, ymax)
    ax.set_xlim(0.0, 0.45)

    category=r"$\mu^\pm\mu^\pm$ 4 tracks"
    if hist1=="h_ptbalance_2tracks_2lep": category=r"$\mu^\pm\mu^\pm$ 4 tracks"
    elif hist1=="h_ptbalance_1trackOS_2lep": category=r"$\mu^\pm\mu^\pm$ 3 tracks $|q_\text{tot}|=1$"
    elif hist1=="h_ptbalance_1trackSS_2lep": category=r"$\mu^\pm\mu^\pm$ 3 tracks $|q_\text{tot}|=3$"
    elif hist1=="h_ptbalance_3lep": category=r"$\mu^\pm\mu^\pm\mu^\mp$"
    ax.text(
    0.45, 0.30,
    category,
    transform=ax.transAxes,
    fontsize=18,
    verticalalignment="top",
    )

    # Legend and CMS label
    ax.legend()
    hep.cms.label("Supplementary", data=False, ax=ax, com=13.6, fontsize=18)
    #hep.mpl_magic()

    plt.tight_layout()
    plt.savefig(f"plots_ptbalance/{hist1}.pdf")
    plt.savefig(f"plots_ptbalance/{hist1}.png")
    plt.close(fig)

# Produce plots
plot_ptbalance("h_ptbalance_2tracks_2lep","h_ptbalance_2tracks_2lep2tracks","output/output_feasibility_mumuSS_2024/mpmp_el.root")
plot_ptbalance("h_ptbalance_1trackOS_2lep","h_ptbalance_1trackOS_2lep1trackOS","output/output_feasibility_mumuSS_2024/mpmp_el.root")
plot_ptbalance("h_ptbalance_1trackSS_2lep","h_ptbalance_1trackSS_2lep1trackSS","output/output_feasibility_mumuSS_2024/mpmp_el.root")
plot_ptbalance("h_ptbalance_3lep","h_ptbalance_3lep1track","output/output_feasibility_3mu_2024/mpmp_el.root")
