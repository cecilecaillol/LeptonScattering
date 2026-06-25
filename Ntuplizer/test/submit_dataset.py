#!/usr/bin/env python3

import os
import subprocess
import argparse

parser = argparse.ArgumentParser()
parser.add_argument('--year', '-y', default=None, help='Output name')
parser.add_argument('--datatype', '-d', default=None, help='Output name')
parser.add_argument('--finalstate', '-f', default=None, help='Output name')
args = parser.parse_args()

# -----------------------------
# User configuration
# -----------------------------

DATASETS = [
    {
        "dataset": "/Muon0/Run2024C-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon0_Run2024C",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon0/Run2024D-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon0_Run2024D",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon0/Run2024E-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon0_Run2024E",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon0/Run2024F-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon0_Run2024F",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon0/Run2024G-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon0_Run2024G",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon0/Run2024H-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon0_Run2024H",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon0/Run2024I-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon0_Run2024Iv1",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon0/Run2024I-MINIv6NANOv15_v2-v1/MINIAOD",
        "tag": "Muon0_Run2024Iv2",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },

    {
        "dataset": "/Muon1/Run2024C-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon1_Run2024C",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon1/Run2024D-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon1_Run2024D",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon1/Run2024E-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon1_Run2024E",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon1/Run2024F-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon1_Run2024F",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon1/Run2024G-MINIv6NANOv15-v2/MINIAOD",
        "tag": "Muon1_Run2024G",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon1/Run2024H-MINIv6NANOv15-v2/MINIAOD",
        "tag": "Muon1_Run2024H",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon1/Run2024I-MINIv6NANOv15-v1/MINIAOD",
        "tag": "Muon1_Run2024Iv1",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/Muon1/Run2024I-MINIv6NANOv15_v2-v1/MINIAOD",
        "tag": "Muon1_Run2024Iv2",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },

    {
        "dataset": "/MuonEG/Run2024C-MINIv6NANOv15-v1/MINIAOD",
        "tag": "MuonEG_Run2024C",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/MuonEG/Run2024D-MINIv6NANOv15-v1/MINIAOD",
        "tag": "MuonEG_Run2024D",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/MuonEG/Run2024E-MINIv6NANOv15-v1/MINIAOD",
        "tag": "MuonEG_Run2024E",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/MuonEG/Run2024F-MINIv6NANOv15-v2/MINIAOD",
        "tag": "MuonEG_Run2024F",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/MuonEG/Run2024G-MINIv6NANOv15-v3/MINIAOD",
        "tag": "MuonEG_Run2024G",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/MuonEG/Run2024H-MINIv6NANOv15-v2/MINIAOD",
        "tag": "MuonEG_Run2024H",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/MuonEG/Run2024I-MINIv6NANOv15-v2/MINIAOD",
        "tag": "MuonEG_Run2024Iv1",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    },
    {
        "dataset": "/MuonEG/Run2024I-MINIv6NANOv15_v2-v2/MINIAOD",
        "tag": "MuonEG_Run2024Iv2",
        "isData": True,
        "json": "Cert_Collisions2024_378981_386951_Golden.json"
    }
]

if args.year=="2024" and args.datatype=="data" and args.finalstate=="ssmm":
   DATASETS = [

       {
           "dataset": "/Muon0/Run2024C-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon0_Run2024C",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2024D-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon0_Run2024D",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2024E-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon0_Run2024E",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2024F-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon0_Run2024F",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2024G-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon0_Run2024G",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2024H-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon0_Run2024H",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2024I-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon0_Run2024Iv1",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2024I-MINIv6NANOv15_v2-v1/MINIAOD",
           "tag": "Muon0_Run2024Iv2",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },

       {
           "dataset": "/Muon1/Run2024C-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon1_Run2024C",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2024D-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon1_Run2024D",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2024E-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon1_Run2024E",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2024F-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon1_Run2024F",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2024G-MINIv6NANOv15-v2/MINIAOD",
           "tag": "Muon1_Run2024G",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2024H-MINIv6NANOv15-v2/MINIAOD",
           "tag": "Muon1_Run2024H",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2024I-MINIv6NANOv15-v1/MINIAOD",
           "tag": "Muon1_Run2024Iv1",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2024I-MINIv6NANOv15_v2-v1/MINIAOD",
           "tag": "Muon1_Run2024Iv2",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       }

   ]

elif args.year=="2024" and args.datatype=="mc" and args.finalstate=="ssem":
    DATASETS = [
        {
            "dataset": "/WZto3LNu_TuneCP5_13p6TeV_powheg-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L_TuneCP5_13p6TeV_powheg-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WW-DPS_TuneCP5_13p6TeV_pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_Bin-MLL-4to50_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "ZGlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_Bin-MLL-50_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "ZGhigh",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLNu-EWK_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_Bin-MLL-4to50_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "TTZlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_Bin-MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "TTZhigh",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW-4F_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ-4F_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ-5F_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ-5F_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
   ]

elif args.year=="2024" and args.datatype=="mc" and args.finalstate=="ssmm":
    DATASETS = [
        {
            "dataset": "/WZto3LNu_TuneCP5_13p6TeV_powheg-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L_TuneCP5_13p6TeV_powheg-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WW-DPS_TuneCP5_13p6TeV_pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLNu-EWK_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_Bin-MLL-4to50_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "TTZlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_Bin-MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "TTZhigh",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW-4F_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ-4F_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ-5F_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ-5F_TuneCP5_13p6TeV_amcatnlo-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
   ]

elif args.year=="2024" and args.datatype=="signal" and (args.finalstate=="ssem" or args.finalstate=="ssmm" or args.finalstate=="fiducial"):
    DATASETS = [
        {
            "dataset": "/mmmm_el_pt13/wangjian-RunIII2024Summer24MiniAODv6_3-362b967fdb15998995fb311118fb57e5/USER",
            "tag": "mpmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/mmmm_sda_pt13/wangjian-RunIII2024Summer24MiniAODv6-362b967fdb15998995fb311118fb57e5/USER",
            "tag": "mpmp_sda",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/epmp_el_pt13/wangjian-RunIII2024Summer24MiniAODv6_2-362b967fdb15998995fb311118fb57e5/USER",
            "tag": "epmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/epmp_sda_pt13/wangjian-RunIII2024Summer24MiniAODv6-362b967fdb15998995fb311118fb57e5/USER",
            "tag": "epmp_sda",
            "isData": False,
            "json": ""
        }
    ]



BASE_DIR = os.getcwd()
CONDOR   = f"{BASE_DIR}/condor_{args.datatype}_{args.year}_{args.finalstate}"
LOGS     = f"{CONDOR}/logs"

OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024"
if args.finalstate == "ssem" and args.year == "2024":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024"
if args.finalstate == "fiducial" and args.year == "2024":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2024"

WORKER = f"{BASE_DIR}/worker.sh"

# -----------------------------
# Setup directories
# -----------------------------

for d in [CONDOR, LOGS, OUTBASE]:
    os.makedirs(d, exist_ok=True)

# -----------------------------
# Helpers
# -----------------------------

#def das_files(dataset):
#    """
#    Query DAS and return list of ROOT files
#    """
#    out = subprocess.check_output(
#        [
#            "dasgoclient",
#            "-query", f"file dataset={dataset}",
#            "-limit", "0"
#        ],
#        text=True   # Python 3: decode to str automatically
#    )
#
#    return [line.strip() for line in out.splitlines() if line.strip()]

def das_files(dataset):
    """
    Query DAS and return list of ROOT files (auto-detect instance)
    """
    def run_query(query):
        try:
            out = subprocess.check_output(
                ["dasgoclient", "-query", query, "-limit", "0"],
                text=True
            )
            files = [l.strip() for l in out.splitlines() if l.strip()]
            return files
        except subprocess.CalledProcessError:
            return []

    # Try default instance
    files = run_query(f"file dataset={dataset}")
    if files:
        return files

    # Fallback for USER datasets
    files = run_query(f"file dataset={dataset} instance=prod/phys03")
    return files

def eos_files(eos_path):
    out = subprocess.check_output([
        "xrdfs",
        "root://eoscms.cern.ch",
        "ls",
        eos_path
    ], text=True)  # <-- key change (Python 3)

    return ["root://eoscms.cern.ch/%s" % l.strip()
            for l in out.splitlines()
            if l.strip().endswith(".root")]

# -----------------------------
# Main loop
# -----------------------------

finalfile_path = os.path.join(CONDOR, "do_submit.sh")
with open(finalfile_path, "w") as finalfile:

    cfg = "run_lxbatch_ssmm_2024data_cfg.py"
    if args.year == "2024" and (args.datatype=="mc" or args.datatype=="signal") and args.finalstate == "ssmm":
        cfg = "run_lxbatch_ssmm_2024mc_cfg.py"
    elif args.year == "2024" and args.datatype == "data" and args.finalstate == "ssem":
        cfg = "run_lxbatch_ssem_2024data_cfg.py"
    elif args.year == "2024" and (args.datatype=="mc" or args.datatype=="signal") and args.finalstate == "ssem":
        cfg = "run_lxbatch_ssem_2024mc_cfg.py"
    elif args.year == "2024" and args.datatype=="signal" and args.finalstate == "fiducial":
        cfg = "run_lxbatch_fid_2024mc_cfg.py"

    for ds in DATASETS:

        dataset = ds["dataset"]
        tag     = ds["tag"]
        json    = ds["json"]

        print(f"Processing dataset: {dataset}")

        outdir = os.path.join(OUTBASE, tag)
        os.makedirs(outdir, exist_ok=True)

        joblist = os.path.join(CONDOR, f"{tag}.jobs")
        files = []
        if "eos" in dataset: files = eos_files(dataset)
        else: files = das_files(dataset)

        njobs = 0
        with open(joblist, "w") as jl:
            for f in files:
                outfile = os.path.join(outdir, os.path.basename(f))
                if os.path.exists(outfile):
                    continue

                jl.write(f"{cfg} {f} {outdir} {CONDOR} {json}\n")
                njobs += 1

        if njobs == 0:
            print("  -> All files already processed, skipping")
            continue

        subfile = os.path.join(CONDOR, f"{tag}.sub")

        with open(subfile, "w") as sub:
            sub.write(f"""
universe                = vanilla
executable              = {WORKER}

arguments               = $(cfg) $(inputFile) $(outputDir) $(condorDir) $(jsonFile)

output                  = {LOGS}/{tag}_$(ClusterId)_$(ProcId).out
error                   = {LOGS}/{tag}_$(ClusterId)_$(ProcId).err
log                     = {LOGS}/{tag}.log

+JobFlavour             = "workday"
+AccountingGroup        = "group_u_CMST3.all"

use_x509userproxy = true
x509userproxy = {CONDOR}/myproxy509
should_transfer_files   = YES
transfer_input_files    = {CONDOR}/myproxy509
when_to_transfer_output = ON_EXIT

queue cfg,inputFile,outputDir,condorDir,jsonFile from {joblist}
""")

        finalfile.write(f"condor_submit {subfile}\n")

        print(
            "Dont forget to do: "
            f"voms-proxy-init --voms cms --valid 72:00 "
            f"--out condor_{args.datatype}_{args.year}_{args.finalstate}/myproxy509"
        )
        print(f"  -> Submitting {njobs} jobs")

        # subprocess.call(["condor_submit", subfile])
