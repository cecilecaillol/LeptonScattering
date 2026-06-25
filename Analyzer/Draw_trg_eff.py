#!/usr/bin/env python3

import ROOT
import numpy as np
import matplotlib.pyplot as plt
import mplhep as hep

import argparse

parser = argparse.ArgumentParser()
parser.add_argument('--year', '-y', default=None, help='Output name')
args = parser.parse_args()

# CMS style
hep.style.use("CMS")

# Input files
data_file = "output/output_trg_eff_"+args.year+"/JetMET.root"
tt_file   = "output/output_trg_eff_"+args.year+"/TT2L2Nu.root"
vv_file = "output/output_trg_eff_"+args.year+"/VV.root"

# Output
output_root = "output/output_trg_eff_"+args.year+"/trgsf_"+args.year+".root"
f_out = ROOT.TFile(output_root, "RECREATE")

# -------------------------------------------------------------------
# Helper functions
# -------------------------------------------------------------------

def th2_to_numpy(th2):
    """
    Convert a TH2F to numpy arrays:
      - values: 2D array [nx, ny]
      - xedges, yedges: bin edges
    """
    nx = th2.GetNbinsX()
    ny = th2.GetNbinsY()

    values = np.zeros((nx, ny))
    for ix in range(1, nx + 1):
        for iy in range(1, ny + 1):
            values[ix - 1, iy - 1] = th2.GetBinContent(ix, iy)

    xedges = np.array([th2.GetXaxis().GetBinLowEdge(i)
                       for i in range(1, nx + 2)])
    yedges = np.array([th2.GetYaxis().GetBinLowEdge(i)
                       for i in range(1, ny + 2)])

    return values, xedges, yedges


def plot_2d(values, xedges, yedges, title, xlabel, ylabel, outname):
    """
    Plot a 2D histogram with matplotlib.
    """

    masked_values = np.ma.masked_equal(values.T, 0)

    fig, ax = plt.subplots(figsize=(7, 6))
    mesh = ax.pcolormesh(xedges, yedges, masked_values, shading="auto")
    cbar = fig.colorbar(mesh, ax=ax)
    cbar.set_label("Efficiency")
    if "sf" in outname: cbar.set_label("Data/MC SF")
    if "mc_eff" in outname: cbar.set_label("MC efficiency")
    if "data_eff" in outname: cbar.set_label("Data efficiency")


    ax.set_xlabel(xlabel)
    ax.set_ylabel(ylabel)
    ax.set_title(title)

    ax.set_xscale("log")
    ax.set_yscale("log")
    #hep.cms.text("Preliminary", ax=ax)
    plt.tight_layout()
    plt.savefig(outname)
    plt.close(fig)


# -------------------------------------------------------------------
# Read input ROOT files
# -------------------------------------------------------------------

f_mu = ROOT.TFile.Open(data_file, "read")
f_dy = ROOT.TFile.Open(tt_file, "read")

for fs in ["mm","em","eem","emm","mmm"]:

   if fs=="eem" or fs=="emm" or fs=="mmm":
    f_dy = ROOT.TFile.Open(vv_file, "read")
   
   h_mu_num = f_mu.Get("h_num_"+fs)
   h_mu_den = f_mu.Get("h_den_"+fs)
   h_dy_num = f_dy.Get("h_num_"+fs)
   h_dy_den = f_dy.Get("h_den_"+fs)
   
   if not all([h_mu_num, h_mu_den, h_dy_num, h_dy_den]):
       raise RuntimeError("One or more histograms (h_num/h_den) not found")
   
   # -------------------------------------------------------------------
   # Build efficiency histograms in ROOT
   # -------------------------------------------------------------------
   
   h_eff_mu = h_mu_num.Clone()
   h_eff_mu.Divide(h_mu_den)
   
   h_eff_dy = h_dy_num.Clone()
   h_eff_dy.Divide(h_dy_den)
   
   print(h_eff_mu.GetBinContent(2,2),h_eff_dy.GetBinContent(2,2))
   
   # -------------------------------------------------------------------
   # Convert to numpy and plot efficiencies
   # -------------------------------------------------------------------
   
   mu_vals, xedges, yedges = th2_to_numpy(h_eff_mu)
   dy_vals, _, _ = th2_to_numpy(h_eff_dy)
   
   xlabel_mm = r'Leading $\mu p_T$ (GeV)'
   ylabel_mm = r'Subleading $\mu p_T$ (GeV)'
   xlabel_em = r'Leading $\mu p_T$ (GeV)'
   ylabel_em = r'Leading e$ p_T$ (GeV)'

   xlabel=xlabel_mm
   ylabel=ylabel_mm
   if fs=="em" or fs=="eem" or fs=="emm":
       xlabel=xlabel_em
       ylabel=ylabel_em
   
   plot_2d(
       mu_vals, xedges, yedges,
       title=args.year,
       xlabel=xlabel,
       ylabel=ylabel,
       outname="plots_trg_"+args.year+"/data_eff_trg_"+fs+".png"
   )
   
   plot_2d(
       dy_vals, xedges, yedges,
       title=args.year,
       xlabel=xlabel,
       ylabel=ylabel,
       outname="plots_trg_"+args.year+"/mc_eff_trg_"+fs+".png"
   )
   
   # -------------------------------------------------------------------
   # Ratio: Muon efficiency / DY efficiency
   # -------------------------------------------------------------------
   
   ratio_vals = np.zeros_like(mu_vals)
   mask = dy_vals > 0.0
   ratio_vals[mask] = mu_vals[mask] / dy_vals[mask]
   
   plot_2d(
       ratio_vals, xedges, yedges,
       title=args.year,
       xlabel=xlabel,
       ylabel=ylabel,
       outname="plots_trg_"+args.year+"/sf_trg_"+fs+".png"
   )
   
   # -------------------------------------------------------------------
   # Write ratio histogram to ROOT file
   # -------------------------------------------------------------------
   
   h_ratio = h_eff_mu.Clone("h_trgsf_"+fs)
   h_ratio.Divide(h_eff_dy)
   f_out.cd()
   h_ratio.Write()
   
   # -------------------------------------------------------------------
   # Cleanup
   # -------------------------------------------------------------------

f_out.Close()
f_mu.Close()
f_dy.Close()

print("All plots and ROOT output successfully created.")

