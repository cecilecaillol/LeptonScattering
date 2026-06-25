#!/usr/bin/env python
import ROOT
import os
from collections import OrderedDict

"""
Build a new ROOT file with additional synthetic directories:

1) run23_XXX = run2_XXX + run3_XXX (bin-by-bin sum)
2) run2_emuSS  = concatenation of nt0, nt1SS, nt1OS, nt2 (side-by-side)
3) run3_emuSS  = same
4) run23_emuSS = same but using run23_* inputs
5) run2_mumuSS = concatenation of nt0, nt1SS, nt1OS, nt2
6) run3_mumuSS = same
7) run23_mumuSS = same but using run23_* inputs

Output: postfit_extended.root
"""

INPUT = "postfit.root"
OUTPUT = "postfit_extended.root"


def list_histograms(directory):
    out = {}
    for key in directory.GetListOfKeys():
        obj = key.ReadObj()
        if obj.InheritsFrom("TH1"):
            out[key.GetName()] = obj.Clone()
    return out


def sum_dirs(tf, d1_name, d2_name, out_name, fout):
    """Create out_name = d1 + d2 (bin-by-bin)."""
    d1 = tf.Get(d1_name)
    d2 = tf.Get(d2_name)
    if not d1 or not d2:
        print(f"Skipping {out_name}: missing input")
        return

    fout.mkdir(out_name)
    fout.cd(out_name)

    h1 = list_histograms(d1)
    h2 = list_histograms(d2)

    for hname in sorted(set(h1.keys()) | set(h2.keys())):
        if hname in h1 and hname in h2:
            h = h1[hname].Clone(hname)
            h.Add(h2[hname])
        elif hname in h1:
            h = h1[hname].Clone(hname)
        else:
            h = h2[hname].Clone(hname)
        h.Write()

    fout.cd()
    print(f"Created {out_name}")


def concatenate_dirs(tf, dir_names, out_name, fout):
    """Concatenate histograms from several dirs side-by-side."""
    dirs = [tf.Get(d) for d in dir_names]
    dirs = [d for d in dirs if d]
    if not dirs:
        print(f"Skipping {out_name}: no inputs")
        return

    hist_blocks = [list_histograms(d) for d in dirs]
    hist_names = sorted(set().union(*[set(h.keys()) for h in hist_blocks]))

    fout.mkdir(out_name)
    fout.cd(out_name)

    # infer binning from first available histogram
    ref = next(iter(hist_blocks[0].values()))
    nbins = ref.GetNbinsX()
    total_bins = nbins * len(dirs)

    for hname in hist_names:
        hout = ROOT.TH1F(hname, "", total_bins, 0, total_bins)

        offset = 0
        for block in hist_blocks:
            if hname not in block:
                offset += nbins
                continue

            h = block[hname]
            for ib in range(1, nbins + 1):
                hout.SetBinContent(offset + ib, h.GetBinContent(ib))
                hout.SetBinError(offset + ib, h.GetBinError(ib))
            offset += nbins

        hout.Write()

    fout.cd()
    print(f"Created {out_name}")


fin = ROOT.TFile(INPUT, "READ")
fout = ROOT.TFile(OUTPUT, "RECREATE")

# -----------------------------------------------------------------------------
# Copy original directories unchanged
# -----------------------------------------------------------------------------
for key in fin.GetListOfKeys():
    obj = key.ReadObj()
    if obj.InheritsFrom("TDirectory"):
        fout.mkdir(obj.GetName())
        fout.cd(obj.GetName())
        for hkey in obj.GetListOfKeys():
            hobj = hkey.ReadObj()
            hobj.Write()
        fout.cd()

# -----------------------------------------------------------------------------
# Build run23_* summed directories
# -----------------------------------------------------------------------------
all_dirs = [k.GetName() for k in fin.GetListOfKeys() if k.ReadObj().InheritsFrom("TDirectory")]

for d in all_dirs:
    if d.startswith("run2_"):
        suffix = d[len("run2_"):]
        d3 = "run3_" + suffix
        if d3 in all_dirs:
            out = "run23_" + suffix
            sum_dirs(fin, d, d3, out, fout)

# -----------------------------------------------------------------------------
# Concatenate SS categories (side-by-side)
# -----------------------------------------------------------------------------
regions = ["nt0", "nt1SS", "nt1OS", "nt2"]

# run2 emuSS
concatenate_dirs(
    fin,
    [f"run2_emuSS_{r}_prefit" for r in regions],
    "run2_emuSS_prefit",
    fout
)

concatenate_dirs(
    fin,
    [f"run2_emuSS_{r}_postfit" for r in regions],
    "run2_emuSS_postfit",
    fout
)

# run3 emuSS
concatenate_dirs(
    fin,
    [f"run3_emuSS_{r}_prefit" for r in regions],
    "run3_emuSS_prefit",
    fout
)

concatenate_dirs(
    fin,
    [f"run3_emuSS_{r}_postfit" for r in regions],
       "run3_emuSS_postfit",
    fout
)

# run23 emuSS (use the newly created run23 dirs)
concatenate_dirs(
    fout,
    [f"run23_emuSS_{r}_prefit" for r in regions],
    "run23_emuSS_prefit",
    fout
)

concatenate_dirs(
    fout,
    [f"run23_emuSS_{r}_postfit" for r in regions],
    "run23_emuSS_postfit",
    fout
)

# run2 mumuSS
concatenate_dirs(
    fin,
    [f"run2_mumuSS_{r}_prefit" for r in regions],
    "run2_mumuSS_prefit",
    fout
)

concatenate_dirs(
    fin,
    [f"run2_mumuSS_{r}_postfit" for r in regions],
    "run2_mumuSS_postfit",
    fout
)

# run3 mumuSS
concatenate_dirs(
    fin,
    [f"run3_mumuSS_{r}_prefit" for r in regions],
    "run3_mumuSS_prefit",
    fout
)

concatenate_dirs(
    fin,
    [f"run3_mumuSS_{r}_postfit" for r in regions],
    "run3_mumuSS_postfit",
    fout
)

# run23 mumuSS
concatenate_dirs(
    fout,
    [f"run23_mumuSS_{r}_prefit" for r in regions],
    "run23_mumuSS_prefit",
    fout
)

concatenate_dirs(
    fout,
    [f"run23_mumuSS_{r}_postfit" for r in regions],
    "run23_mumuSS_postfit",
    fout
)

def sum_many_dirs(tf, dir_names, out_name, fout):
    """Sum an arbitrary list of directories bin-by-bin."""
    dirs = [tf.Get(d) for d in dir_names if tf.Get(d)]
    if not dirs:
        print(f"Skipping {out_name}: no inputs")
        return

    fout.mkdir(out_name)
    fout.cd(out_name)

    hist_blocks = [list_histograms(d) for d in dirs]
    hist_names = sorted(set().union(*[set(h.keys()) for h in hist_blocks]))

    for hname in hist_names:
        hsum = None
        for block in hist_blocks:
            if hname not in block:
                continue
            if hsum is None:
                hsum = block[hname].Clone(hname)
            else:
                hsum.Add(block[hname])
        if hsum:
            hsum.Write()

    fout.cd()
    print(f"Created {out_name}")

# run2 inclusive
sum_many_dirs(
    fin,
    [f"run2_emuSS_{r}_prefit" for r in regions] +
    [f"run2_mumuSS_{r}_prefit" for r in regions] +
    ["run2_mmm_prefit"],
    "run2_inclusive_prefit",
    fout
)

sum_many_dirs(
    fin,
    [f"run2_emuSS_{r}_postfit" for r in regions] +
    [f"run2_mumuSS_{r}_postfit" for r in regions] +
    ["run2_mmm_postfit"],
    "run2_inclusive_postfit",
    fout
)

# run3 inclusive
sum_many_dirs(
    fin,
    [f"run3_emuSS_{r}_prefit" for r in regions] +
    [f"run3_mumuSS_{r}_prefit" for r in regions] +
    ["run3_mmm_prefit"],
    "run3_inclusive_prefit",
    fout
)

sum_many_dirs(
    fin,
    [f"run3_emuSS_{r}_postfit" for r in regions] +
    [f"run3_mumuSS_{r}_postfit" for r in regions] +
    ["run3_mmm_postfit"],
    "run3_inclusive_postfit",
    fout
)

# run23 inclusive
sum_many_dirs(
    fout,
    [f"run23_emuSS_{r}_prefit" for r in regions] +
    [f"run23_mumuSS_{r}_prefit" for r in regions] +
    ["run23_mmm_prefit"],
    "run23_inclusive_prefit",
    fout
)

sum_many_dirs(
    fout,
    [f"run23_emuSS_{r}_postfit" for r in regions] +
    [f"run23_mumuSS_{r}_postfit" for r in regions] +
    ["run23_mmm_postfit"],
    "run23_inclusive_postfit",
    fout
)

fout.Close()
fin.Close()

print(f"Wrote {OUTPUT}")

