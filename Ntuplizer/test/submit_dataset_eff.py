#!/usr/bin/env python3

import os
import subprocess
import argparse

parser = argparse.ArgumentParser()
parser.add_argument('--year', '-y', default=None, help='Output name')
parser.add_argument('--datatype', '-d', default=None, help='Output name')
parser.add_argument('--efftype', '-e', default=None, help='Output name')
args = parser.parse_args()

# -----------------------------
# User configuration
# -----------------------------

#mu 2024 data 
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

elif args.year=="2024" and args.datatype=="data" and (args.efftype=="el" or args.efftype=="chargemisid"):
   DATASETS = [
       {
           "dataset": "/EGamma0/Run2024C-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma0_Run2024C",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma0/Run2024D-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma0_Run2024D",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma0/Run2024E-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma0_Run2024E",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma0/Run2024F-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma0_Run2024F",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma0/Run2024G-MINIv6NANOv15-v2/MINIAOD",
           "tag": "EGamma0_Run2024G",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma0/Run2024H-MINIv6NANOv15-v2/MINIAOD",
           "tag": "EGamma0_Run2024H",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma0/Run2024I-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma0_Run2024I",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2024C-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma1_Run2024C",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2024D-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma1_Run2024D",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2024E-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma1_Run2024E",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2024F-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma1_Run2024F",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2024G-MINIv6NANOv15-v2/MINIAOD",
           "tag": "EGamma1_Run2024G",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2024H-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma1_Run2024H",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2024I-MINIv6NANOv15-v1/MINIAOD",
           "tag": "EGamma1_Run2024I",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       }
    ]

elif args.year=="2024" and args.datatype=="data" and args.efftype=="trg":
   DATASETS = [
       {
           "dataset": "/JetMET0/Run2024C-MINIv6NANOv15-v1/MINIAOD",
           "tag": "JetMET0_Run2024C",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET0/Run2024D-MINIv6NANOv15-v1/MINIAOD",
           "tag": "JetMET0_Run2024D",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET0/Run2024E-MINIv6NANOv15-v1/MINIAOD",
           "tag": "JetMET0_Run2024E",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET0/Run2024F-MINIv6NANOv15-v2/MINIAOD",
           "tag": "JetMET0_Run2024F",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET0/Run2024G-MINIv6NANOv15-v2/MINIAOD",
           "tag": "JetMET0_Run2024G",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET0/Run2024H-MINIv6NANOv15-v2/MINIAOD",
           "tag": "JetMET0_Run2024H",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET0/Run2024I-MINIv6NANOv15-v2/MINIAOD",
           "tag": "JetMET0_Run2024I",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2024C-MINIv6NANOv15-v1/MINIAOD",
           "tag": "JetMET1_Run2024C",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2024D-MINIv6NANOv15-v1/MINIAOD",
           "tag": "JetMET1_Run2024D",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2024E-MINIv6NANOv15-v1/MINIAOD",
           "tag": "JetMET1_Run2024E",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2024F-MINIv6NANOv15-v2/MINIAOD",
           "tag": "JetMET1_Run2024F",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2024G-MINIv6NANOv15-v2/MINIAOD",
           "tag": "JetMET1_Run2024G",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2024H-MINIv6NANOv15-v2/MINIAOD",
           "tag": "JetMET1_Run2024H",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2024I-MINIv6NANOv15-v1/MINIAOD",
           "tag": "JetMET1_Run2024I",
           "isData": True,
           "json": "Cert_Collisions2024_378981_386951_Golden.json"
       }
    ]

elif args.year=="2024" and args.datatype=="mc" and args.efftype=="mu":
    DATASETS = [
        {
            "dataset": "/DYto2Mu-2Jets_Bin-MLL-50_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v6/MINIAODSIM",
            "tag": "DYMM",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2024" and args.datatype=="mc" and args.efftype=="el":
    DATASETS = [
        {
            "dataset": "/DYto2E-2Jets_Bin-MLL-50_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v4/MINIAODSIM",
            "tag": "DYEE",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2024" and args.datatype=="mc" and args.efftype=="trg":
    DATASETS = [
        {
            "dataset": "/WZto3LNu-1Jets-4FS_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L-1Jets_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v2/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTto2L2Nu_TuneCP5_13p6TeV_powheg-pythia8/RunIII2024Summer24MiniAODv6-150X_mcRun3_2024_realistic_v2-v3/MINIAODSIM",
            "tag": "TT2L2Nu",
            "isData": False,
            "json": ""
        }
    ]


BASE_DIR = os.getcwd()
CONDOR   = f"{BASE_DIR}/condor_{args.datatype}_{args.year}_{args.efftype}"
LOGS     = f"{CONDOR}/logs"

OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024"
if args.efftype == "mu" and args.year == "2024":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2024"
elif args.efftype == "el" and args.year == "2024":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/ELEFF2024"
elif args.efftype == "chargemisid" and args.year == "2024":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2024"
elif args.efftype == "trg" and args.year == "2024":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2024"

WORKER = f"{BASE_DIR}/worker.sh"

# -----------------------------
# Setup directories
# -----------------------------

for d in [CONDOR, LOGS, OUTBASE]:
    os.makedirs(d, exist_ok=True)

# -----------------------------
# Helpers
# -----------------------------

def das_files(dataset):
    """
    Query DAS and return list of ROOT files
    """
    out = subprocess.check_output(
        [
            "dasgoclient",
            "-query", f"file dataset={dataset}",
            "-limit", "0"
        ],
        text=True   # Python 3: decode to str automatically
    )

    return [line.strip() for line in out.splitlines() if line.strip()]

# -----------------------------
# Main loop
# -----------------------------

finalfile_path = os.path.join(CONDOR, "do_submit.sh")
with open(finalfile_path, "w") as finalfile:

    cfg = "run_lxbatch_ssmm_2024data_cfg.py"
    if args.year=="2024" and args.datatype=="mc" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2024mc_cfg.py"
    elif args.year=="2024" and args.datatype=="data" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2024data_cfg.py"
    elif args.year=="2024" and args.datatype=="mc" and args.efftype=="el": cfg = "run_lxbatch_eleff_2024mc_cfg.py"
    elif args.year=="2024" and args.datatype=="data" and args.efftype=="el": cfg = "run_lxbatch_eleff_2024data_cfg.py"
    elif args.year=="2024" and args.datatype=="mc" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2024mc_cfg.py"
    elif args.year=="2024" and args.datatype=="data" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2024data_cfg.py"
    elif args.year=="2024" and args.datatype=="mc" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2024mc_cfg.py"
    elif args.year=="2024" and args.datatype=="data" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2024data_cfg.py"

    for ds in DATASETS:

        dataset = ds["dataset"]
        tag     = ds["tag"]
        json    = ds["json"]

        print(f"Processing dataset: {dataset}")

        outdir = os.path.join(OUTBASE, tag)
        os.makedirs(outdir, exist_ok=True)

        joblist = os.path.join(CONDOR, f"{tag}.jobs")
        files = das_files(dataset)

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
            f"--out condor_{args.datatype}_{args.year}_{args.efftype}/myproxy509"
        )
        print(f"  -> Submitting {njobs} jobs")

        # subprocess.call(["condor_submit", subfile])
