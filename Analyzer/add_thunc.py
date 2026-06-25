import ROOT
import math
import argparse

# -------------------------
# Argument parsing
# -------------------------
parser = argparse.ArgumentParser(description="Build PDF and scale uncertainty histograms")

parser.add_argument("--input",  required=True, help="Input ROOT file")
parser.add_argument("--output", required=True, help="Output ROOT file")

parser.add_argument("--nominal", default="h_nominal", help="Nominal histogram name")

parser.add_argument("--pdf-prefix",   default="h_pdf_",   help="Prefix for PDF histograms")
parser.add_argument("--scale-prefix", default="h_scale_", help="Prefix for scale histograms")

parser.add_argument("--n-pdf",   type=int, default=100, help="Number of PDF replicas")
parser.add_argument("--n-scale", type=int, default=6,   help="Number of scale variations")

parser.add_argument("--pdf-name",   default="PDF",   help="Name of PDF uncertainty")
parser.add_argument("--scale-name", default="Scale", help="Name of scale uncertainty")

parser.add_argument("--dirs", nargs="*", default=None,
                    help="Process only these directories (default: all)")

parser.add_argument("--recenter-nominal", action="store_true",
                    help="Center PDF uncertainty around nominal instead of replica mean")

args = parser.parse_args()

# -------------------------
# Open files
# -------------------------
fin  = ROOT.TFile.Open(args.input)
fout = ROOT.TFile.Open(args.output, "RECREATE")

# -------------------------
# Directory loop
# -------------------------
for key in fin.GetListOfKeys():
    obj = key.ReadObj()
    if not obj.InheritsFrom("TDirectory"):
        continue

    dirname = obj.GetName()

    if args.dirs and dirname not in args.dirs:
        continue

    #print(f"Processing directory: {dirname}")

    din  = fin.Get(dirname)
    dout = fout.mkdir(dirname)
    dout.cd()

    ## -------------------------
    ## Get nominal
    ## -------------------------
    #h_nom = din.Get(args.nominal)
    #if not h_nom or not (dirname=="em2l_0" or dirname=="em2l_1" or dirname=="em2l_2" or dirname=="em2l_3" or dirname=="em2l_4" or dirname=="em2l_5" or dirname=="em2l_6" or dirname=="em2l_7" or dirname=="em2l_8" or dirname=="em2l_9" or 
    #        dirname=="mm2l_0" or dirname=="mm2l_1" or dirname=="mm2l_2" or dirname=="mm2l_3" or dirname=="mm2l_4" or dirname=="mm2l_5" or dirname=="mm2l_6" or dirname=="mm2l_7" or dirname=="mm2l_8" or dirname=="mm2l_9" or
    #        dirname=="cr3l_0" or dirname=="cr3l_1" or dirname=="cr3l_2" or dirname=="cr3l_3" or dirname=="cr3l_4" or dirname=="cr3l_5" or dirname=="cr3l_6" or dirname=="cr3l_7" or dirname=="cr3l_8" or dirname=="cr3l_9" or
    #        dirname=="cr3m_0" or dirname=="cr3m_1" or dirname=="cr3m_2" or dirname=="cr3m_3" or dirname=="cr3m_4" or dirname=="cr3m_5" or dirname=="cr3m_6" or dirname=="cr3m_7" or dirname=="cr3m_8" or dirname=="cr3m_9" or 
    #        dirname=="mm3l_0" or dirname=="mm3l_1" or dirname=="mm3l_2" or dirname=="mm3l_3" or dirname=="mm3l_4" or dirname=="mm3l_5" or dirname=="mm3l_6" or dirname=="mm3l_7" or dirname=="mm3l_8" or dirname=="mm3l_9" or
    #        dirname=="em3l_0" or dirname=="em3l_1" or dirname=="em3l_2" or dirname=="em3l_3" or dirname=="em3l_4" or dirname=="em3l_5" or dirname=="em3l_6" or dirname=="em3l_7" or dirname=="em3l_8" or dirname=="em3l_9"):
    #    if (h_nom): h_nom.Write()
    #    #print(f"Skipping {dirname}: missing nominal histogram")
    #    continue

    # -------------------------
    # Get all histograms matching args.nominal
    # -------------------------
    allowed_prefixes = {"em2l", "mm2l", "cr3l", "cr3m", "mm3l", "em3l"}

    # Check if dirname matches one of the allowed patterns, e.g. em2l_0 ... em2l_9
    is_allowed = any(
        dirname.startswith(f"{prefix}_") and dirname.split("_")[-1].isdigit()
        for prefix in allowed_prefixes
    )

    # Loop over all histograms in this directory
    for hkey in din.GetListOfKeys():
        hname = hkey.GetName()

        # Keep only histograms containing args.nominal in their name
        if args.nominal not in hname:
            continue

        hist = din.Get(hname)

        # Write matching histogram
        hist.Write()

    if is_allowed:
        h_nom = din.Get(args.nominal)
        # Output names
        h_pdf_up_name   = f"{args.nominal}_{args.pdf_name}Up"
        h_pdf_down_name = f"{args.nominal}_{args.pdf_name}Down"
        h_scale_up_name   = f"{args.nominal}_{args.scale_name}Up"
        h_scale_down_name = f"{args.nominal}_{args.scale_name}Down"

        # Clone
        h_pdf_up     = h_nom.Clone(h_pdf_up_name)
        h_pdf_down   = h_nom.Clone(h_pdf_down_name)
        h_scale_up   = h_nom.Clone(h_scale_up_name)
        h_scale_down = h_nom.Clone(h_scale_down_name)

        h_pdf_up.Reset()
        h_pdf_down.Reset()
        h_scale_up.Reset()
        h_scale_down.Reset()

        # -------------------------
        # Load variations
        # -------------------------
        h_pdfs = []
        for i in range(args.n_pdf):
            h = din.Get(f"{args.pdf_prefix}{i}")
            #print(f"{args.pdf_prefix}{i}")
            if not h:
                raise RuntimeError(f"Missing PDF hist {i} in {dirname}")
            h_pdfs.append(h)

        h_scales = []
        for i in range(args.n_scale):
            h = din.Get(f"{args.scale_prefix}{i}")
            if not h:
                raise RuntimeError(f"Missing scale hist {i} in {dirname}")
            h_scales.append(h)

        # -------------------------
        # Bin loop
        # -------------------------
        nbins = h_nom.GetNbinsX()

        for b in range(1, nbins + 1):

            # ---- PDF (replica method) ----

            vals = [v for h in h_pdfs if not math.isnan((v := h.GetBinContent(b)))]
            #vals = [h.GetBinContent(b) for h in h_pdfs]
            #print(vals,sum(vals),len(vals))

            mean = sum(vals) / len(vals)
            var  = sum((v - mean) ** 2 for v in vals) / len(vals)
            rms  = math.sqrt(var)

            #print(mean,h_nom.GetBinContent(b))
            if args.recenter_nominal:
                center = h_nom.GetBinContent(b)
            else:
                center = mean

            h_pdf_up.SetBinContent(b, center + rms)
            h_pdf_down.SetBinContent(b, center - rms)

            # ---- Scale (envelope) ----
            scale_vals = [h.GetBinContent(b) for h in h_scales]

            h_scale_up.SetBinContent(b, max(scale_vals))
            h_scale_down.SetBinContent(b, min(scale_vals))

        # -------------------------
        # Write
        # -------------------------
        h_pdf_up.Write()
        h_pdf_down.Write()
        h_scale_up.Write()
        h_scale_down.Write()

# -------------------------
# Close
# -------------------------
fout.Close()
fin.Close()

#print("All done.")
