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

DATASETS = [ #2022-preEE SSEM
    {
        "dataset": "/SingleMuon/Run2022C-22Sep2023-v1/MINIAOD",
        "tag": "SingleMuon_Run2022C",
        "isData": True,
        "json": "Cert_Collisions2022_355100_362760_Golden.json"
    },
    {
        "dataset": "/Muon/Run2022C-22Sep2023-v1/MINIAOD",
        "tag": "Muon_Run2022C",
        "isData": True,
        "json": "Cert_Collisions2022_355100_362760_Golden.json"
    },
    {
        "dataset": "/Muon/Run2022D-22Sep2023-v1/MINIAOD",
        "tag": "Muon_Run2022D",
        "isData": True,
        "json": "Cert_Collisions2022_355100_362760_Golden.json"
    },
    {
        "dataset": "/MuonEG/Run2022C-22Sep2023-v1/MINIAOD",
        "tag": "MuonEG_Run2022C",
        "isData": True,
        "json": "Cert_Collisions2022_355100_362760_Golden.json"
    },
    {
        "dataset": "/MuonEG/Run2022D-22Sep2023-v1/MINIAOD",
        "tag": "MuonEG_Run2022D",
        "isData": True,
        "json": "Cert_Collisions2022_355100_362760_Golden.json"
    }
]

if args.year=="2022-preEE" and args.datatype=="data" and args.finalstate=="ssmm":
   DATASETS = [
       {
           "dataset": "/SingleMuon/Run2022C-22Sep2023-v1/MINIAOD",
           "tag": "SingleMuon_Run2022C",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/Muon/Run2022C-22Sep2023-v1/MINIAOD",
           "tag": "Muon_Run2022C",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/Muon/Run2022D-22Sep2023-v1/MINIAOD",
           "tag": "Muon_Run2022D",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       }
   ]

if args.year=="2022-postEE" and args.datatype=="data" and args.finalstate=="ssmm":
   DATASETS = [
       {
           "dataset": "/Muon/Run2022E-22Sep2023-v1/MINIAOD",
           "tag": "Muon_Run2022E",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/Muon/Run2022F-22Sep2023-v2/MINIAOD",
           "tag": "Muon_Run2022F",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/Muon/Run2022G-22Sep2023-v1/MINIAOD",
           "tag": "Muon_Run2022G",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       }
   ]

if args.year=="2022-postEE" and args.datatype=="data" and args.finalstate=="ssem":
   DATASETS = [
       {
           "dataset": "/Muon/Run2022E-22Sep2023-v1/MINIAOD",
           "tag": "Muon_Run2022E",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/Muon/Run2022F-22Sep2023-v2/MINIAOD",
           "tag": "Muon_Run2022F",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/Muon/Run2022G-22Sep2023-v1/MINIAOD",
           "tag": "Muon_Run2022G",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/MuonEG/Run2022E-22Sep2023-v1/MINIAOD",
           "tag": "MuonEG_Run2022E",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/MuonEG/Run2022F-22Sep2023-v1/MINIAOD",
           "tag": "MuonEG_Run2022F",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/MuonEG/Run2022G-22Sep2023-v1/MINIAOD",
           "tag": "MuonEG_Run2022G",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       }
   ]

elif args.year=="2023-preBPix" and args.datatype=="data" and args.finalstate=="ssem":
   DATASETS = [
       {
           "dataset": "/Muon0/Run2023C-22Sep2023_v1-v1/MINIAOD",
           "tag": "Muon0_Run2023Cv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2023C-22Sep2023_v2-v1/MINIAOD",
           "tag": "Muon0_Run2023Cv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2023C-22Sep2023_v3-v1/MINIAOD",
           "tag": "Muon0_Run2023Cv3",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2023C-22Sep2023_v4-v1/MINIAOD",
           "tag": "Muon0_Run2023Cv4",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023C-22Sep2023_v1-v1/MINIAOD",
           "tag": "Muon1_Run2023Cv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023C-22Sep2023_v2-v1/MINIAOD",
           "tag": "Muon1_Run2023Cv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023C-22Sep2023_v3-v1/MINIAOD",
           "tag": "Muon1_Run2023Cv3",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023C-22Sep2023_v4-v2/MINIAOD",
           "tag": "Muon1_Run2023Cv4",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/MuonEG/Run2023C-22Sep2023_v1-v1/MINIAOD",
           "tag": "MuonEG_Run2023Cv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/MuonEG/Run2023C-22Sep2023_v2-v1/MINIAOD",
           "tag": "MuonEG_Run2023Cv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/MuonEG/Run2023C-22Sep2023_v3-v1/MINIAOD",
           "tag": "MuonEG_Run2023Cv3",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/MuonEG/Run2023C-22Sep2023_v4-v1/MINIAOD",
           "tag": "MuonEG_Run2023Cv4",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       }
   ]

if args.year=="2023-preBPix" and args.datatype=="data" and args.finalstate=="ssmm":
   DATASETS = [
       {
           "dataset": "/Muon0/Run2023C-22Sep2023_v1-v1/MINIAOD",
           "tag": "Muon0_Run2023Cv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2023C-22Sep2023_v2-v1/MINIAOD",
           "tag": "Muon0_Run2023Cv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2023C-22Sep2023_v3-v1/MINIAOD",
           "tag": "Muon0_Run2023Cv3",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2023C-22Sep2023_v4-v1/MINIAOD",
           "tag": "Muon0_Run2023Cv4",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023C-22Sep2023_v1-v1/MINIAOD",
           "tag": "Muon1_Run2023Cv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023C-22Sep2023_v2-v1/MINIAOD",
           "tag": "Muon1_Run2023Cv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023C-22Sep2023_v3-v1/MINIAOD",
           "tag": "Muon1_Run2023Cv3",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023C-22Sep2023_v4-v2/MINIAOD",
           "tag": "Muon1_Run2023Cv4",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       }
   ]

elif args.year=="2023-postBPix" and args.datatype=="data" and args.finalstate=="ssem":
   DATASETS = [
       {
           "dataset": "/Muon0/Run2023D-22Sep2023_v1-v1/MINIAOD",
           "tag": "Muon0_Run2023Dv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2023D-22Sep2023_v2-v1/MINIAOD",
           "tag": "Muon0_Run2023Dv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023D-22Sep2023_v1-v1/MINIAOD",
           "tag": "Muon1_Run2023Dv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023D-22Sep2023_v2-v1/MINIAOD",
           "tag": "Muon1_Run2023Dv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/MuonEG/Run2023D-22Sep2023_v1-v1/MINIAOD",
           "tag": "MuonEG_Run2023Dv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/MuonEG/Run2023D-22Sep2023_v2-v1/MINIAOD",
           "tag": "MuonEG_Run2023Dv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       }
   ]

elif args.year=="2023-postBPix" and args.datatype=="data" and args.finalstate=="ssmm":
   DATASETS = [
       {
           "dataset": "/Muon0/Run2023D-22Sep2023_v1-v1/MINIAOD",
           "tag": "Muon0_Run2023Dv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon0/Run2023D-22Sep2023_v2-v1/MINIAOD",
           "tag": "Muon0_Run2023Dv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023D-22Sep2023_v1-v1/MINIAOD",
           "tag": "Muon1_Run2023Dv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/Muon1/Run2023D-22Sep2023_v2-v1/MINIAOD",
           "tag": "Muon1_Run2023Dv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       }
   ]

elif args.year=="2022-preEE" and args.datatype=="mc" and args.finalstate=="ssem":
    DATASETS = [
        {
            "dataset": "/WZto3LNu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WW_DoubleScattering_TuneCP5_13p6TeV_pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "ZGlow_100to200_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5_ext1-v3/MINIAODSIM",
            "tag": "ZGlow_100to200_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "ZGlow_10to100_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5_ext1-v3/MINIAODSIM",
            "tag": "ZGlow_10to100_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "ZGlow_200_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5_ext1-v3/MINIAODSIM",
            "tag": "ZGlow_200_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "ZGhigh_100to200_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5_ext1-v2/MINIAODSIM",
            "tag": "ZGhigh_100to200_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "ZGhigh_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "ZGhigh_200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WG_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WG_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-200to400_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v1/MINIAODSIM",
            "tag": "WG_200to400",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-400to600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v1/MINIAODSIM",
            "tag": "WG_400to600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v3/MINIAODSIM",
            "tag": "WG_600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLNu-1Jets_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v1/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-4to50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v3/MINIAODSIM",
            "tag": "TTZlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v3/MINIAODSIM",
            "tag": "TTZhigh_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5_ext1-v3/MINIAODSIM",
            "tag": "TTZhigh_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v3/MINIAODSIM",
            "tag": "TTG_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v1/MINIAODSIM",
            "tag": "TTG_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-200_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v3/MINIAODSIM",
            "tag": "TTG_200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_4F_TuneCP5_13p6TeV_amcatnlo-madspin-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_4F_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
    ]


elif args.year=="2022-preEE" and args.datatype=="mc" and args.finalstate=="ssmm":
    DATASETS = [
        {
            "dataset": "/WZto3LNu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WW_DoubleScattering_TuneCP5_13p6TeV_pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLNu-1Jets_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v1/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-4to50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v3/MINIAODSIM",
            "tag": "TTZlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v3/MINIAODSIM",
            "tag": "TTZhigh_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5_ext1-v3/MINIAODSIM",
            "tag": "TTZhigh_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_4F_TuneCP5_13p6TeV_amcatnlo-madspin-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_4F_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2022-postEE" and args.datatype=="mc" and args.finalstate=="ssem":
    DATASETS = [
        {
            "dataset": "/WZto3LNu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WW_DoubleScattering_TuneCP5_13p6TeV_pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "ZGlow_100to200_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6_ext1-v2/MINIAODSIM",
            "tag": "ZGlow_100to200_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "ZGlow_10to100_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6_ext1-v2/MINIAODSIM",
            "tag": "ZGlow_10to100_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "ZGlow_200_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6_ext1-v2/MINIAODSIM",
            "tag": "ZGlow_200_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "ZGhigh_100to200_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6_ext1-v2/MINIAODSIM",
            "tag": "ZGhigh_100to200_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "ZGhigh_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v4/MINIAODSIM",
            "tag": "ZGhigh_200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WG_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WG_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-200to400_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v3/MINIAODSIM",
            "tag": "WG_200to400",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-400to600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v3/MINIAODSIM",
            "tag": "WG400to600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v3/MINIAODSIM",
            "tag": "WG_600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLNu-1Jets_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v4/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-4to50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v3/MINIAODSIM",
            "tag": "TTZlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "TTZhigh_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6_ext1-v2/MINIAODSIM",
            "tag": "TTZhigh_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v3/MINIAODSIM",
            "tag": "TTG_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v4/MINIAODSIM",
            "tag": "TTG_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-200_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v3/MINIAODSIM",
            "tag": "TTG_200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_4F_TuneCP5_13p6TeV_amcatnlo-madspin-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_4F_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
   ]


elif args.year=="2022-postEE" and args.datatype=="mc" and args.finalstate=="ssmm":
    DATASETS = [
        {
            "dataset": "/WZto3LNu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WW_DoubleScattering_TuneCP5_13p6TeV_pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLNu-1Jets_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v4/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-4to50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v3/MINIAODSIM",
            "tag": "TTZlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "TTZhigh_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6_ext1-v2/MINIAODSIM",
            "tag": "TTZhigh_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_4F_TuneCP5_13p6TeV_amcatnlo-madspin-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_4F_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
   ]

elif args.year=="2023-preBPix" and args.datatype=="mc" and args.finalstate=="ssem":
    DATASETS = [
        {
            "dataset": "/WZto3LNu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15_ext1-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v3/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WW_DoubleScattering_TuneCP5_13p6TeV_pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "ZGlow_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "ZGlow_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "ZGlow_200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v3/MINIAODSIM",
            "tag": "ZGhigh_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v4/MINIAODSIM",
            "tag": "ZGhigh_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-200to400_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v4/MINIAODSIM",
            "tag": "ZGhigh_200to400",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-400to600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v4/MINIAODSIM",
            "tag": "ZGhigh_400to600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v4/MINIAODSIM",
            "tag": "ZGhigh_600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "WG_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "WG_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-200to400_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v3/MINIAODSIM",
            "tag": "WG_200to400",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-400to600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v3/MINIAODSIM",
            "tag": "WG_400to600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v3/MINIAODSIM",
            "tag": "WG_600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLNu-1Jets_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-4to50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v4/MINIAODSIM",
            "tag": "TTZlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v3/MINIAODSIM",
            "tag": "TTZhigh_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15_ext1-v2/MINIAODSIM",
            "tag": "TTZhigh_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "TTG_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "TTG_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-200_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "TTG_200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_4F_TuneCP5_13p6TeV_amcatnlo-madspin-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_4F_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2023-preBPix" and args.datatype=="mc" and args.finalstate=="ssmm":
    DATASETS = [
        {
            "dataset": "/WZto3LNu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15_ext1-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v3/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WW_DoubleScattering_TuneCP5_13p6TeV_pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLNu-1Jets_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-4to50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v4/MINIAODSIM",
            "tag": "TTZlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15-v3/MINIAODSIM",
            "tag": "TTZhigh_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v15_ext1-v2/MINIAODSIM",
            "tag": "TTZhigh_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_4F_TuneCP5_13p6TeV_amcatnlo-madspin-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_4F_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2023-postBPix" and args.datatype=="mc" and args.finalstate=="ssem":
    DATASETS = [
        {
            "dataset": "/WZto3LNu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6_ext1-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v3/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WW_DoubleScattering_TuneCP5_13p6TeV_pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "ZGlow_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "ZGlow_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-4to50_PTG-200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "ZGlow_200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v3/MINIAODSIM",
            "tag": "ZGhigh_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "ZGhigh_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-200to400_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "ZGhigh_200to400",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-400to600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "ZGhigh_400to600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/DYGto2LG-1Jets_MLL-50_PTG-600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "ZGhigh_600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "WG_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "WG_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-200to400_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v3/MINIAODSIM",
            "tag": "WG_200to400",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-400to600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v3/MINIAODSIM",
            "tag": "WG_400to600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGtoLNuG-1Jets_PTG-600_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v3/MINIAODSIM",
            "tag": "WG_600",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLNu-1Jets_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-4to50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v3/MINIAODSIM",
            "tag": "TTZlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v3/MINIAODSIM",
            "tag": "TTZhigh_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6_ext1-v2/MINIAODSIM",
            "tag": "TTZhigh_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-100to200_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "TTG_100to200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-10to100_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "TTG_10to100",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTG-1Jets_PTG-200_TuneCP5_13p6TeV_amcatnloFXFXold-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "TTG_200",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_4F_TuneCP5_13p6TeV_amcatnlo-madspin-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_4F_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v3/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
    ]


elif args.year=="2023-postBPix" and args.datatype=="mc" and args.finalstate=="ssmm":
    DATASETS = [
        {
            "dataset": "/WZto3LNu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6_ext1-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZto4L_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v3/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WW_DoubleScattering_TuneCP5_13p6TeV_pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLNu-1Jets_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-4to50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v3/MINIAODSIM",
            "tag": "TTZlow",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6-v3/MINIAODSIM",
            "tag": "TTZhigh_v1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTLL_MLL-50_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v6_ext1-v2/MINIAODSIM",
            "tag": "TTZhigh_v2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_4F_TuneCP5_13p6TeV_amcatnlo-madspin-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_4F_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v3/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_TuneCP5_13p6TeV_amcatnlo-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2023-preBPix" and args.datatype=="signal" and (args.finalstate=="ssmm" or args.finalstate=="ssem"):
    DATASETS = [
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/mpmp_el_2023-preBPix_MiniAOD/",
            "tag": "mpmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/mpmp_sda_2023-preBPix_MiniAOD/",
            "tag": "mpmp_sda",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/epmp_el_2023-preBPix_MiniAOD/",
            "tag": "epmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/epmp_sda_2023-preBPix_MiniAOD/",
            "tag": "epmp_sda",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2022-postEE" and args.datatype=="signal" and (args.finalstate=="ssmm" or args.finalstate=="ssem"):
    DATASETS = [
        {
            "dataset": "/mpmp_el_pt13/wangjian-Run3Summer22EEMiniAODv4_2-0fd187a8655a412b0c23134e39ea2b39/USER",
            "tag": "mpmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/mpmp_sda_pt13/wangjian-Run3Summer22EEMiniAODv4-0fd187a8655a412b0c23134e39ea2b39/USER",
            "tag": "mpmp_sda",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/epmp_el_pt13/wangjian-Run3Summer22EEMiniAODv4-0fd187a8655a412b0c23134e39ea2b39/USER",
            "tag": "epmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/epmp_sda_pt13/wangjian-Run3Summer22EEMiniAODv4-0fd187a8655a412b0c23134e39ea2b39/USER",
            "tag": "epmp_sda",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2022-preEE" and args.datatype=="signal" and (args.finalstate=="ssmm" or args.finalstate=="ssem"):
    DATASETS = [
        {
            "dataset": "/mpmp_el_pt13/wangjian-Run3Summer22MiniAODv4_2-3c2e9ed2594fb101fac62691334d2f84/USER",
            "tag": "mpmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/mpmp_sda_pt13/wangjian-Run3Summer22MiniAODv4-3c2e9ed2594fb101fac62691334d2f84/USER",
            "tag": "mpmp_sda",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/epmp_el_pt13/wangjian-Run3Summer22MiniAODv4_2-3c2e9ed2594fb101fac62691334d2f84/USER",
            "tag": "epmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/epmp_sda_pt13/wangjian-Run3Summer22MiniAODv4-3c2e9ed2594fb101fac62691334d2f84/USER",
            "tag": "epmp_sda",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2023-postBPix" and args.datatype=="signal" and (args.finalstate=="ssmm" or args.finalstate=="ssem"):
    DATASETS = [
        {
            "dataset": "/mpmp_el_pt13/wangjian-Run3Summer23BPixMiniAODv4_2-a1cbaf9a892506e7114993357aca9510/USER",
            "tag": "mpmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/mpmp_sda_pt13/wangjian-Run3Summer23BPixMiniAODv4-a1cbaf9a892506e7114993357aca9510/USER",
            "tag": "mpmp_sda",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/epmp_el_pt13/wangjian-Run3Summer23BPixMiniAODv4_2-a1cbaf9a892506e7114993357aca9510/USER",
            "tag": "epmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/epmp_sda_pt13/wangjian-Run3Summer23BPixMiniAODv4-a1cbaf9a892506e7114993357aca9510/USER",
            "tag": "epmp_sda",
            "isData": False,
            "json": ""
        }
    ]

BASE_DIR = os.getcwd()
CONDOR   = f"{BASE_DIR}/condor_{args.datatype}_{args.year}_{args.finalstate}"
LOGS     = f"{CONDOR}/logs"

OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-preEE"
if args.finalstate == "ssem" and args.year == "2022-preEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE"
elif args.finalstate == "ssmm" and args.year == "2022-postEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE"
elif args.finalstate == "ssem" and args.year == "2022-postEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE"
elif args.finalstate == "ssmm" and args.year == "2023-preBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix"
elif args.finalstate == "ssem" and args.year == "2023-preBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix"
elif args.finalstate == "ssmm" and args.year == "2023-postBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix"
elif args.finalstate == "ssem" and args.year == "2023-postBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix"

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

    cfg = "run_lxbatch_ssmm_2022-preEEdata_cfg.py"
    if args.year == "2022-preEE" and (args.datatype == "mc" or args.datatype == "signal") and args.finalstate == "ssmm":
        cfg = "run_lxbatch_ssmm_2022-preEEmc_cfg.py"
    elif args.year == "2022-preEE" and (args.datatype == "mc" or args.datatype == "signal") and args.finalstate == "ssem":
        cfg = "run_lxbatch_ssem_2022-preEEmc_cfg.py"
    elif args.year == "2022-postEE" and (args.datatype == "mc" or args.datatype == "signal") and args.finalstate == "ssmm":
        cfg = "run_lxbatch_ssmm_2022-postEEmc_cfg.py"
    elif args.year == "2022-postEE" and (args.datatype == "mc" or args.datatype == "signal") and args.finalstate == "ssem":
        cfg = "run_lxbatch_ssem_2022-postEEmc_cfg.py"
    elif args.year == "2023-preBPix" and (args.datatype == "mc" or args.datatype == "signal") and args.finalstate == "ssmm":
        cfg = "run_lxbatch_ssmm_2023-preBPixmc_cfg.py"
    elif args.year == "2023-preBPix" and (args.datatype == "mc" or args.datatype == "signal") and args.finalstate == "ssem":
        cfg = "run_lxbatch_ssem_2023-preBPixmc_cfg.py"
    elif args.year == "2023-postBPix" and (args.datatype == "mc" or args.datatype == "signal") and args.finalstate == "ssmm":
        cfg = "run_lxbatch_ssmm_2023-postBPixmc_cfg.py"
    elif args.year == "2023-postBPix" and (args.datatype == "mc" or args.datatype == "signal") and args.finalstate == "ssem":
        cfg = "run_lxbatch_ssem_2023-postBPixmc_cfg.py"
    elif args.year == "2022-preEE" and args.datatype == "data" and args.finalstate == "ssem":
        cfg = "run_lxbatch_ssem_2022-preEEdata_cfg.py"
    elif args.year == "2022-postEE" and args.datatype == "data" and args.finalstate == "ssmm":
        cfg = "run_lxbatch_ssmm_2022-postEEdata_cfg.py"
    elif args.year == "2022-postEE" and args.datatype == "data" and args.finalstate == "ssem":
        cfg = "run_lxbatch_ssem_2022-postEEdata_cfg.py"
    elif args.year == "2023-preBPix" and args.datatype == "data" and args.finalstate == "ssmm":
        cfg = "run_lxbatch_ssmm_2023-preBPixdata_cfg.py"
    elif args.year == "2023-preBPix" and args.datatype == "data" and args.finalstate == "ssem":
        cfg = "run_lxbatch_ssem_2023-preBPixdata_cfg.py"
    elif args.year == "2023-postBPix" and args.datatype == "data" and args.finalstate == "ssmm":
        cfg = "run_lxbatch_ssmm_2023-postBPixdata_cfg.py"
    elif args.year == "2023-postBPix" and args.datatype == "data" and args.finalstate == "ssem":
        cfg = "run_lxbatch_ssem_2023-postBPixdata_cfg.py"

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
