#!/usr/bin/env python3

import ROOT

# List of ROOT files
root_files = [
    "output/output_feasibility_emuSS_2024/epmp_el.root",
    "output/output_feasibility_emuSS_2024/epmp_sda.root",
    "output/output_feasibility_emuSS_2024/WZ3LNu_tmp.root",
    "output/output_feasibility_emuSS_2024/ZZ4L_tmp.root",
    "output/output_feasibility_emuSS_2024/WG.root"
]

# Histogram name
hist_name = "h_cutflow"

# ------------------------------------------------------------------
# Hardcoded bin labels
# The order must match the histogram bin order
# ------------------------------------------------------------------
bin_labels = [
    "Preselection",
    "$\Delta R (\Pe,\Pgm) > 1$",
    "Same vertex",
    "Trigger",
    "No extra lepton",
    "Same with data/MC SFs",
    "Min. $\pt(\ell) > 13\GeV$",
    "Max. $\pt(\ell) > 24\GeV$",
    "$m_\\text{vis}>4\GeV$",
    "Tight iso e",
    "Tight iso. $\Pgm$",
    "$\\ntracks<3$",
    "SR 0 trk",
    "SR 1 trk OS",
    "SR 1 trk SS",
    "SR 2 trk"
]

# Store histograms
histograms = []
labels = []

for fname in root_files:
    f = ROOT.TFile.Open(fname)

    if not f or f.IsZombie():
        print(f"Could not open {fname}")
        continue

    h = f.Get(hist_name)
    
    if not h:
        print(f"Histogram '{hist_name}' not found in {fname}")
        continue
    
    # Detach histogram from file
    h = h.Clone()
    h.SetDirectory(0)
    
    histograms.append(h)
    labels.append(fname.replace(".root", ""))
    
    # Optional: close the file explicitly
    f.Close()

# Check that at least one histogram was loaded
if not histograms:
    raise RuntimeError("No histograms loaded.")

# Number of bins
nbins = len(bin_labels)#histograms[0].GetNbinsX()

# Safety check
if len(bin_labels) != nbins:
    raise RuntimeError(
        f"Number of bin labels ({len(bin_labels)}) "
        f"does not match histogram bins ({nbins})."
    )

# Begin LaTeX table
print(r"\begin{table}[ht]")
print(r"\centering")
print(r"\begin{tabular}{l" + "c" * len(histograms) + "}")
print(r"\hline")

# Header row
header = "Cut"
for label in labels:
    header += f" & {label}"
header += r" \\"
print(header)

print(r"\hline")

# Rows: one per histogram bin
for ibin in range(1, nbins + 1):

    row = bin_labels[ibin - 1]

    # Add contents from each histogram
    for h in histograms:
        content = h.GetBinContent(ibin)
        row += f" & {content:.2f}"

    row += r" \\"
    print(row)

print(r"\hline")
print(r"\end{tabular}")
print(r"\caption{Cutflow table}")
print(r"\label{tab:cutflow}")
print(r"\end{table}")
