#!/usr/bin/env python3

import ROOT

# List of ROOT files
root_files = [
    "output/output_feasibility_3mu_2024/mpmp_el.root",
    "output/output_feasibility_3mu_2024/mpmp_sda.root",
    "output/output_feasibility_3mu_2024/WZ3LNu_tmp.root",
    "output/output_feasibility_3mu_2024/ZZ4L_tmp.root",
    "output/output_feasibility_3mu_2024/Data.root",
]

# Histogram name
hist_name = "h_cutflow"

# ------------------------------------------------------------------
# Hardcoded bin labels
# The order must match the histogram bin order
# ------------------------------------------------------------------
bin_labels = [
    "Preselection",
    "At least 3 muons",
    "$\Delta R (\Pgm,\Pgm) > 0.4$",
    "Same vertex",
    "$Q(3\Pgm)=\pm1$",
    "Leading muons SS",
    "Leading muons $\Delta R > 1$",
    "No Z candidate",
    "No electron",
    "Trigger",
    "Same with data/MC SFs",
    "Max. $\pt(\Pgm) > 18\GeV$",
    "Second $\pt(\Pgm) > 13\GeV$",
    "$m_\\text{vis}>4\GeV$",
    "Medium ID/iso $\Pgm$",
    "$\\ntracks<2$"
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
