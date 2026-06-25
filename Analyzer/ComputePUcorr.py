#!/usr/bin/env python3

import ROOT
import math
import os
import argparse

parser = argparse.ArgumentParser()
parser.add_argument('--year')
options = parser.parse_args()

ROOT.gROOT.SetBatch(True)
ROOT.TH1.SetDefaultSumw2()

# ============================================================
# INPUT
# ============================================================

dataFileName = "/eos/cms/store/group/cmst3/user/ccaillol/LeptonScattering/PU"+options.year+"/Data.root"
mcFileName   = "/eos/cms/store/group/cmst3/user/ccaillol/LeptonScattering/PU"+options.year+"/MC.root"
outFileName   = "putrack_weights"+options.year+".root"

histName = "demo/h_z_ntracks"

# ============================================================
# OPEN FILES
# ============================================================

fData = ROOT.TFile.Open(dataFileName)
fMC   = ROOT.TFile.Open(mcFileName)

fOut = ROOT.TFile.Open(outFileName,"recreate")

if not fData or fData.IsZombie():
    raise RuntimeError("Cannot open data file")

if not fMC or fMC.IsZombie():
    raise RuntimeError("Cannot open MC file")

h2Data = fData.Get(histName)
h2MC   = fMC.Get(histName)

if not h2Data:
    raise RuntimeError(f"Cannot find {histName} in data file")

if not h2MC:
    raise RuntimeError(f"Cannot find {histName} in MC file")

nz = h2Data.GetNbinsX()

# ============================================================
# OUTPUT DIRECTORIES
# ============================================================

os.makedirs("zwindow_plots", exist_ok=True)
os.makedirs("ratio_vs_z", exist_ok=True)

# ============================================================
# HELPER
# ============================================================

def normalize(hist):

    integral = hist.Integral()

    if integral > 0:
        hist.Scale(1.0 / integral)

# ============================================================
# PART 1
#
# One plot per z window:
# Data and MC normalized Ntracks distributions
# + Data/MC ratio pad
# ============================================================

print("Making z-window comparison plots...")

for ix in range(1, nz + 1):

    zcenter = h2Data.GetXaxis().GetBinCenter(ix)

    hData = h2Data.ProjectionY(
        f"hData_{ix}",
        ix,
        ix
    )

    hMC = h2MC.ProjectionY(
        f"hMC_{ix}",
        ix,
        ix
    )

    if hData.Integral() <= 0:
        continue

    if hMC.Integral() <= 0:
        continue

    normalize(hData)
    normalize(hMC)

    c = ROOT.TCanvas(
        f"c_{ix}",
        "",
        800,
        800
    )

    pad1 = ROOT.TPad(
        f"pad1_{ix}",
        "",
        0.0,
        0.30,
        1.0,
        1.0
    )

    pad2 = ROOT.TPad(
        f"pad2_{ix}",
        "",
        0.0,
        0.00,
        1.0,
        0.30
    )

    pad1.SetBottomMargin(0.02)

    pad2.SetTopMargin(0.03)
    pad2.SetBottomMargin(0.30)

    pad1.Draw()
    pad2.Draw()

    # --------------------------------------------------------
    # Upper pad
    # --------------------------------------------------------

    pad1.cd()

    hMC.SetLineColor(ROOT.kRed)
    hMC.SetLineWidth(2)

    hData.SetMarkerStyle(20)
    hData.SetMarkerSize(0.9)

    ymax = max(
        hData.GetMaximum(),
        hMC.GetMaximum()
    )

    hMC.SetMaximum(1.35 * ymax)

    hMC.SetTitle(
        f"z = {zcenter:.3f} cm"
    )

    hMC.GetYaxis().SetTitle("Fraction of events")

    hMC.Draw("HIST")
    hData.Draw("E1 SAME")

    leg = ROOT.TLegend(
        0.65,
        0.75,
        0.88,
        0.88
    )

    leg.AddEntry(
        hData,
        "Data",
        "lep"
    )

    leg.AddEntry(
        hMC,
        "MC",
        "l"
    )

    leg.Draw()

    # --------------------------------------------------------
    # Lower pad
    # --------------------------------------------------------

    pad2.cd()

    ratio = hData.Clone(
        f"ratio_{ix}"
    )

    ratio.Divide(hMC)

    ratio.SetTitle("")

    ratio.GetYaxis().SetTitle("Data/MC")
    ratio.GetXaxis().SetTitle("N tracks")

    ratio.GetYaxis().SetRangeUser(
        0.0,
        2.0
    )

    ratio.GetYaxis().SetNdivisions(505)

    ratio.GetYaxis().SetTitleSize(0.08)
    ratio.GetYaxis().SetTitleOffset(0.55)

    ratio.GetYaxis().SetLabelSize(0.08)

    ratio.GetXaxis().SetTitleSize(0.10)
    ratio.GetXaxis().SetLabelSize(0.09)

    ratio.Draw("E1")

    line = ROOT.TLine(
        ratio.GetXaxis().GetXmin(),
        1.0,
        ratio.GetXaxis().GetXmax(),
        1.0
    )

    line.SetLineStyle(2)
    line.Draw()

    c.SaveAs(
        f"zwindow_plots/zbin_{ix:03d}_{options.year}.png"
    )

    del c

# ============================================================
# PART 2
#
# Data/MC ratio vs z
# for Ntracks = 0,1,2
# ============================================================

print("Making ratio-vs-z plots...")

for ntrk in [0, 1, 2]:

    g = ROOT.TGraphErrors()

    ybin = h2Data.GetYaxis().FindBin(ntrk)

    ipoint = 0

    for ix in range(1, nz + 1):

        z = h2Data.GetXaxis().GetBinCenter(ix)

        nData = h2Data.GetBinContent(
            ix,
            ybin
        )

        nMC = h2MC.GetBinContent(
            ix,
            ybin
        )

        projData = h2Data.ProjectionY(
            f"tmpData_{ix}",
            ix,
            ix
        )

        projMC = h2MC.ProjectionY(
            f"tmpMC_{ix}",
            ix,
            ix
        )

        totalData = projData.Integral()
        totalMC   = projMC.Integral()

        if totalData <= 0:
            continue

        if totalMC <= 0:
            continue

        pData = nData / totalData
        pMC   = nMC / totalMC

        if pMC <= 0:
            continue

        if pData <= 0:
            continue

        errData = math.sqrt(
            pData * (1.0 - pData) / totalData
        )

        errMC = math.sqrt(
            pMC * (1.0 - pMC) / totalMC
        )

        ratio = pData / pMC

        errRatio = ratio * math.sqrt(
            (errData / pData) ** 2 +
            (errMC / pMC) ** 2
        )

        g.SetPoint(
            ipoint,
            z,
            ratio
        )

        g.SetPointError(
            ipoint,
            0.0,
            errRatio
        )

        ipoint += 1

    c = ROOT.TCanvas(
        f"c_ratio_{ntrk}",
        "",
        900,
        600
    )

    g.SetTitle(
        f"N(PU tracks) = {ntrk}, {options.year};z (cm);Data/MC"
    )

    g.SetName(f"ntracks{ntrk}")

    g.SetMarkerStyle(20)
    g.SetMarkerSize(0.9)

    g.Draw("AP")

    g.GetYaxis().SetRangeUser(
        0.5,
        1.5
    )

    if ntrk==2:
        g.GetYaxis().SetRangeUser(
           0.0,
           2.0
         )

    line = ROOT.TLine(
        h2Data.GetXaxis().GetXmin(),
        1.0,
        h2Data.GetXaxis().GetXmax(),
        1.0
    )

    line.SetLineStyle(2)
    line.Draw()

    c.SaveAs(
        f"ratio_vs_z/ratio_ntracks_{ntrk}_{options.year}.png"
    )

    del c

    fOut.cd()
    g.Write()

print("Done.")
