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
electron_file = "output/output_el_eff_"+args.year+"/EGamma.root"
dy_file   = "output/output_el_eff_"+args.year+"/DY.root"

# Output
output_root = "output/output_el_eff_"+args.year+"/muid_sf.root"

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
    fig, ax = plt.subplots(figsize=(7, 6))
    mesh = ax.pcolormesh(xedges, yedges, values.T, shading="auto")
    cbar = fig.colorbar(mesh, ax=ax)
    cbar.set_label("Efficiency")
    if "sf" in outname: cbar.set_label("Data/MC SF")
    if "mc_eff" in outname: cbar.set_label("MC efficiency")
    if "data_eff" in outname: cbar.set_label("Data efficiency")

    ax.set_xlabel(xlabel)
    ax.set_ylabel(ylabel)
    ax.set_title(title)

    ax.set_yscale("log")
    #hep.cms.text("Preliminary", ax=ax)
    plt.tight_layout()
    plt.savefig(outname)
    plt.close(fig)


# -------------------------------------------------------------------
# Read input ROOT files
# -------------------------------------------------------------------

f_el = ROOT.TFile.Open(electron_file)
f_dy = ROOT.TFile.Open(dy_file)
f_out = ROOT.TFile(output_root, "RECREATE")

for wp in ["medium","tight"]:
   print("h_num_"+wp)

   h_el_num = f_el.Get("h_num_"+wp)
   h_el_den = f_el.Get("h_den_"+wp)
   h_dy_num = f_dy.Get("h_num_"+wp)
   h_dy_den = f_dy.Get("h_den_"+wp)

   if not h_el_num: print("data, ","h_num_"+wp)
   if not h_el_den: print("data, ","h_den_"+wp)
   if not h_dy_num: print("dy, ","h_num_"+wp)
   if not h_dy_den: print("dy, ","h_den_"+wp)
   
   if not all([h_el_num, h_el_den, h_dy_num, h_dy_den]):
       raise RuntimeError("One or more histograms (h_num/h_den) not found")
   
   # -------------------------------------------------------------------
   # Build efficiency histograms in ROOT
   # -------------------------------------------------------------------
   
   h_eff_el = h_el_num.Clone()
   h_eff_el.Divide(h_el_den)
   
   h_eff_dy = h_dy_num.Clone()
   h_eff_dy.Divide(h_dy_den)
   
   print(h_eff_el.GetBinContent(2,2),h_eff_dy.GetBinContent(2,2))
   
   # -------------------------------------------------------------------
   # Convert to numpy and plot efficiencies
   # -------------------------------------------------------------------
   
   mu_vals, xedges, yedges = th2_to_numpy(h_eff_el)
   dy_vals, _, _ = th2_to_numpy(h_eff_dy)
   
   xlabel = r'$\eta$'
   ylabel = r'$p_T$ (GeV)'
   
   plot_2d(
       mu_vals, xedges, yedges,
       title=args.year,
       xlabel=xlabel,
       ylabel=ylabel,
       outname="plots_eleff_"+args.year+"/data_eff_"+wp+"_electron_"+args.year+".png"
   )
   
   plot_2d(
       dy_vals, xedges, yedges,
       title=args.year,
       xlabel=xlabel,
       ylabel=ylabel,
       outname="plots_eleff_"+args.year+"/mc_eff_"+wp+"_electron_"+args.year+".png"
   )
   
   # -------------------------------------------------------------------
   # Ratio: EGamma efficiency / DY efficiency
   # -------------------------------------------------------------------
   
   ratio_vals = np.zeros_like(mu_vals)
   mask = dy_vals > 0.0
   ratio_vals[mask] = mu_vals[mask] / dy_vals[mask]
   
   plot_2d(
       ratio_vals, xedges, yedges,
       title=args.year,
       xlabel=xlabel,
       ylabel=ylabel,
       outname="plots_eleff_"+args.year+"/sf_"+wp+"_electron_"+args.year+".png"
   )
   
   # -------------------------------------------------------------------
   # Write ratio histogram to ROOT file
   # -------------------------------------------------------------------
   
   h_ratio = h_eff_el.Clone("h_sf_electron_"+wp)
   h_ratio.Divide(h_eff_dy)
   h_ratio.Write()

f_out.Close()

# -------------------------------------------------------------------
# Cleanup
# -------------------------------------------------------------------

f_el.Close()
f_dy.Close()

print("All plots and ROOT output successfully created.")

