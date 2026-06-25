import ROOT
import os
import argparse

ROOT.gROOT.SetBatch(True)

def get_dir(root_file, path):
    """Navigate to a directory inside a ROOT file."""
    if path == "":
        return root_file
    return root_file.Get(path)

def ensure_dir(out_file, path):
    """Create directory structure in output file."""
    if path == "":
        return out_file
    parts = path.split("/")
    current = out_file
    for p in parts:
        if p == "":
            continue
        next_dir = current.Get(p)
        if not next_dir:
            next_dir = current.mkdir(p)
        current = next_dir
    return current

def get_signal_hist(f, path, name):
    """Get signal histogram from a given file and directory path."""
    d = get_dir(f, path)
    if not d:
        return None
    h = d.Get(f"signal{name}")
    if not h:
        return None
    h = h.Clone()
    h.SetDirectory(0)
    return h

def recurse_dirs(dir_obj, base_path=""):
    """Yield all subdirectory paths containing histograms."""
    keys = dir_obj.GetListOfKeys()
    for k in keys:
        obj = k.ReadObj()
        if obj.InheritsFrom("TDirectory"):
            subpath = f"{base_path}/{obj.GetName()}" if base_path else obj.GetName()
            yield from recurse_dirs(obj, subpath)
            yield subpath

def main(directory,name):

    # Input files
    f_el   = ROOT.TFile.Open(f"{directory}/mpmp_el{name}.root")
    f_sda  = ROOT.TFile.Open(f"{directory}/mpmp_sda{name}.root")
    f_elel = ROOT.TFile.Open(f"{directory}/epmp_el{name}.root") 
    f_esda = ROOT.TFile.Open(f"{directory}/epmp_sda{name}.root")   

    # Output file
    fout = ROOT.TFile.Open(f"{directory}/softsurvival{name}.root", "RECREATE")

    # Traverse directory structure from one reference file (assume consistent structure)
    def walk(dir_el, path=""):
        keys = dir_el.GetListOfKeys()
        for k in keys:
            obj = k.ReadObj()

            if obj.InheritsFrom("TDirectory"):
                subpath = f"{path}/{obj.GetName()}" if path else obj.GetName()
                walk(obj, subpath)

            elif obj.InheritsFrom("TH1"):
                # We only act at the directory level, so skip leaf hist loop
                pass

        # At this directory level, try to process signal histograms
        h_mpmp_el  = get_signal_hist(f_el, path, name)
        h_mpmp_sda = get_signal_hist(f_sda, path, name)
        h_epmp_el  = get_signal_hist(f_elel, path, name)
        h_epmp_sda = get_signal_hist(f_esda, path, name)
        if not h_epmp_el or not h_epmp_sda or not h_mpmp_el or not h_mpmp_sda:
            return
        h_el = h_mpmp_el.Clone()
        h_el.Add(h_epmp_el)
        h_sda = h_mpmp_sda.Clone()
        h_sda.Add(h_epmp_sda)

        if not h_el or not h_sda:
            return

        # Baseline and variations
        h_base = h_el.Clone("base")
        h_base.Add(h_sda)

        h_up = h_el.Clone(h_el.GetName()+"_CMS_SMP26008_softsurvivalSDUp")
        h_up.Add(h_sda, 1.2)

        h_down = h_el.Clone(h_el.GetName()+"_CMS_SMP26008_softsurvivalSDDown")
        h_down.Add(h_sda, 0.8)

        # Integralsignal_s
        ibase = h_base.Integral()
        iup = h_up.Integral()
        idown = h_down.Integral()

        # Normalize variations to baseline integral
        if "nonfid" not in h_el.GetName():
           if iup != 0:
               h_up.Scale(ibase / iup)
           if idown != 0:
               h_down.Scale(ibase / idown)

        # Save in output file
        out_dir = ensure_dir(fout, path)
        out_dir.cd()
        h_up.Write()
        h_down.Write()

    # Start recursion
    walk(f_el)

    fout.Close()
    f_el.Close()
    f_sda.Close()
    f_elel.Close()
    f_esda.Close()

if __name__ == "__main__":
    import sys
    if len(sys.argv) < 3:
        print("Usage: python script.py <directory>")
    else:
        main(sys.argv[1],sys.argv[2])
