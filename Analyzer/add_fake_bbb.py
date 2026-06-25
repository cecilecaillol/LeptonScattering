#!/usr/bin/env python3

import ROOT
import argparse


def process_directory(indir, outdir, name):
    """
    Recursively process a ROOT directory:
    - replicate structure
    - for each 'nonprompt' histogram, write ONLY bin-by-bin variations
    """

    for key in indir.GetListOfKeys():
        obj = key.ReadObj()

        # If it's a subdirectory # recurse
        if obj.InheritsFrom("TDirectory"):
            outdir.mkdir(obj.GetName())
            new_outdir = outdir.GetDirectory(obj.GetName())
            process_directory(obj, new_outdir, name)

        # If it's a histogram
        elif obj.InheritsFrom("TH1"):

            if obj.GetName() == "fakeUp":
                outdir.cd()
                h = obj.Clone()
                h.SetDirectory(0)
                if "em2l_" in outdir.GetName(): h.SetName(f"nonprompt_CMS_SMP26008_nonprompt_emuSS_{name}_noextratrackUp")
                else: h.SetName(f"nonprompt_CMS_SMP26008_nonprompt_mumuSS_{name}_noextratrackUp")
                h.Write()

            elif obj.GetName() == "fakeDown":
                outdir.cd()
                h = obj.Clone()
                h.SetDirectory(0)
                if "em2l_" in outdir.GetName(): h.SetName(f"nonprompt_CMS_SMP26008_nonprompt_emuSS_{name}_noextratrackDown")
                else: h.SetName(f"nonprompt_CMS_SMP26008_nonprompt_mumuSS_{name}_noextratrackDown")
                h.Write()

            # Only process "nonprompt"
            elif obj.GetName() != "fake":
                continue

            outdir.cd()

            h = obj.Clone()
            h.SetDirectory(0)

            nbins = h.GetNbinsX()

            h_nom = h.Clone()
            for ibin in range(1, nbins + 1):
                h_nom.SetBinError(ibin,0.)
            h_nom.SetName("nonprompt")
            h_nom.Write()

            for ibin in range(1, nbins + 1):
                content = h.GetBinContent(ibin)
                error = h.GetBinError(ibin)

                # --- Up variation ---
                h_up = h.Clone()
                h_up.SetDirectory(0)
                if "em2l_" in outdir.GetName(): h_up.SetName(f"nonprompt_CMS_SMP26008_nonprompt_emuSS_{name}_stat_bin{ibin}Up")
                else: h_up.SetName(f"nonprompt_CMS_SMP26008_nonprompt_mumuSS_{name}_stat_bin{ibin}Up")
                h_up.SetBinContent(ibin, content + error)
                h_up.Write()

                # --- Down variation ---
                h_down = h.Clone()
                h_down.SetDirectory(0)
                if "em2l_" in outdir.GetName(): h_down.SetName(f"nonprompt_CMS_SMP26008_nonprompt_emuSS_{name}_stat_bin{ibin}Down")
                else: h_down.SetName(f"nonprompt_CMS_SMP26008_nonprompt_mumuSS_{name}_stat_bin{ibin}Down")

                new_content = content - error
                if new_content < 0:
                    new_content = 0.0

                h_down.SetBinContent(ibin, new_content)
                h_down.Write()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        description="Create ONLY bin-by-bin stat variations for nonprompt histograms"
    )
    parser.add_argument("-i", "--input", required=True, help="Input ROOT file")
    parser.add_argument("-o", "--output", required=True, help="Output ROOT file")
    parser.add_argument("-n", "--name", required=True, help="bbb name")
    args = parser.parse_args()

    infile = ROOT.TFile.Open(args.input, "READ")
    outfile = ROOT.TFile.Open(args.output, "RECREATE")

    process_directory(infile, outfile, args.name)

    outfile.Close()
    infile.Close()

    print(f"Done. Output written to {args.output}")
