#!/usr/bin/env python3

import ROOT

# Run ROOT in batch mode (no GUI pop-up)
ROOT.gROOT.SetBatch(True)

# Input ROOT files
file_ggll   = "output/output_feasibility_3mu_2018/GGLL.root"
file_signal = "output/output_feasibility_3mu_2018/signal.root"

# Open files
f_ggll = ROOT.TFile.Open(file_ggll)
f_signal = ROOT.TFile.Open(file_signal)

if not f_ggll or f_ggll.IsZombie():
    raise RuntimeError(f"Could not open {file_ggll}")

if not f_signal or f_signal.IsZombie():
    raise RuntimeError(f"Could not open {file_signal}")

# Retrieve histograms from directory em3l_6
h_ggll = f_ggll.Get("mm3l_8/GGLL")
h_signal = f_signal.Get("mm3l_8/signal")

if not h_ggll:
    raise RuntimeError("Could not find histogram mm3l_8/GGLL")

if not h_signal:
    raise RuntimeError("Could not find histogram mm3l_8/signal")

# Detach histograms from files (so they persist after file closure)
h_ggll.SetDirectory(0)
h_signal.SetDirectory(0)

# Close files
f_ggll.Close()
f_signal.Close()

# Style settings
ROOT.gStyle.SetOptStat(0)

h_ggll.SetLineColor(ROOT.kBlue)
h_ggll.SetLineWidth(2)

h_signal.SetLineColor(ROOT.kRed)
h_signal.SetLineWidth(2)

# Optional: normalize histograms for shape comparison
# Uncomment if desired
# if h_ggll.Integral() > 0:
#     h_ggll.Scale(1.0 / h_ggll.Integral())
# if h_signal.Integral() > 0:
#     h_signal.Scale(1.0 / h_signal.Integral())

# Create canvas
canvas = ROOT.TCanvas("canvas", "", 800, 600)
canvas.SetTitle("")
# Set axis titles
h_ggll.SetTitle("")
h_ggll.GetXaxis().SetTitle("p_{T} balance")
h_ggll.GetYaxis().SetTitle("Events")

# Set y-axis range to accommodate both histograms
max_y = max(h_ggll.GetMaximum(), h_signal.GetMaximum())
h_ggll.SetMaximum(1.2 * max_y)

# Draw histograms
h_ggll.Draw("HIST")
h_signal.Draw("HIST SAME")

# Legend
legend = ROOT.TLegend(0.55, 0.65, 0.88, 0.88)
legend.AddEntry(h_ggll, "#gamma#gamma#rightarrow ee/#mu#mu", "l")
legend.AddEntry(h_signal, "Lepton scattering", "l")
legend.SetBorderSize(0)
legend.Draw()

# Update and save
canvas.Update()
canvas.SaveAs("GGLL_mmm.png")
canvas.SaveAs("GGLL_mmm.pdf")

print("Saved plots as ggll_vs_signal.png and ggll_vs_signal.pdf")
