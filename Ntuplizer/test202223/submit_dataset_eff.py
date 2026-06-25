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

#mu 2022-preEE data 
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

if args.year=="2022-preEE" and args.datatype=="data" and (args.efftype=="el" or args.efftype=="chargemisid"):
   DATASETS = [
       {
           "dataset": "/EGamma/Run2022C-22Sep2023-v1/MINIAOD",
           "tag": "EGamma_Run2022C",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/EGamma/Run2022D-22Sep2023-v1/MINIAOD",
           "tag": "EGamma_Run2022D",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       }
    ]

elif args.year=="2022-preEE" and args.datatype=="data" and args.efftype=="trg":
   DATASETS = [
       {
           "dataset": "/JetMET/Run2022C-22Sep2023-v1/MINIAOD",
           "tag": "JetMET_Run2022C",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/JetMET/Run2022D-22Sep2023-v1/MINIAOD",
           "tag": "JetMET_Run2022D",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       }
    ]

elif args.year=="2022-postEE" and args.datatype=="data" and args.efftype=="mu":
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

elif args.year=="2022-postEE" and args.datatype=="data" and (args.efftype=="el" or args.efftype=="chargemisid"):
   DATASETS = [
       {
           "dataset": "/EGamma/Run2022E-22Sep2023-v1/MINIAOD",
           "tag": "EGamma_Run2022E",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/EGamma/Run2022F-22Sep2023-v1/MINIAOD",
           "tag": "EGamma_Run2022F",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/EGamma/Run2022G-22Sep2023-v2/MINIAOD",
           "tag": "EGamma_Run2022G",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       }
    ]

elif args.year=="2022-postEE" and args.datatype=="data" and args.efftype=="trg":
   DATASETS = [
       {
           "dataset": "/JetMET/Run2022E-22Sep2023-v1/MINIAOD",
           "tag": "JetMET_Run2022E",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/JetMET/Run2022F-22Sep2023-v2/MINIAOD",
           "tag": "JetMET_Run2022F",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       },
       {
           "dataset": "/JetMET/Run2022G-22Sep2023-v2/MINIAOD",
           "tag": "JetMET_Run2022G",
           "isData": True,
           "json": "Cert_Collisions2022_355100_362760_Golden.json"
       }
    ]

elif args.year=="2023-preBPix" and args.datatype=="data" and args.efftype=="mu":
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
   
elif args.year=="2023-preBPix" and args.datatype=="data" and (args.efftype=="el" or args.efftype=="chargemisid"):
   DATASETS = [
       {
           "dataset": "/EGamma0/Run2023C-22Sep2023_v1-v1/MINIAOD",
           "tag": "EGamma0_Run2023Cv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/EGamma0/Run2023C-22Sep2023_v2-v1/MINIAOD",
           "tag": "EGamma0_Run2023Cv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/EGamma0/Run2023C-22Sep2023_v3-v1/MINIAOD",
           "tag": "EGamma0_Run2023Cv3",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/EGamma0/Run2023C-22Sep2023_v4-v1/MINIAOD",
           "tag": "EGamma0_Run2023Cv4",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2023C-22Sep2023_v1-v1/MINIAOD",
           "tag": "EGamma1_Run2023Cv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2023C-22Sep2023_v2-v1/MINIAOD",
           "tag": "EGamma1_Run2023Cv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2023C-22Sep2023_v3-v1/MINIAOD",
           "tag": "EGamma1_Run2023Cv3",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2023C-22Sep2023_v4-v1/MINIAOD",
           "tag": "EGamma1_Run2023Cv4",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       }
    ]

elif args.year=="2023-preBPix" and args.datatype=="data" and args.efftype=="trg":
   DATASETS = [
       {
           "dataset": "/JetMET0/Run2023C-22Sep2023_v1-v1/MINIAOD",
           "tag": "JetMET0_Run2023Cv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/JetMET0/Run2023C-22Sep2023_v2-v1/MINIAOD",
           "tag": "JetMET0_Run2023Cv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/JetMET0/Run2023C-22Sep2023_v3-v1/MINIAOD",
           "tag": "JetMET0_Run2023Cv3",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/JetMET0/Run2023C-22Sep2023_v4-v1/MINIAOD",
           "tag": "JetMET0_Run2023Cv4",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2023C-22Sep2023_v1-v1/MINIAOD",
           "tag": "JetMET1_Run2023Cv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2023C-22Sep2023_v2-v1/MINIAOD",
           "tag": "JetMET1_Run2023Cv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2023C-22Sep2023_v3-v1/MINIAOD",
           "tag": "JetMET1_Run2023Cv3",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2023C-22Sep2023_v4-v1/MINIAOD",
           "tag": "JetMET1_Run2023Cv4",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       }
    ]

elif args.year=="2023-postBPix" and args.datatype=="data" and args.efftype=="mu":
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
   
elif args.year=="2023-postBPix" and args.datatype=="data" and (args.efftype=="el" or args.efftype=="chargemisid"):
   DATASETS = [
       {
           "dataset": "/EGamma0/Run2023D-22Sep2023_v1-v1/MINIAOD",
           "tag": "EGamma0_Run2023Dv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/EGamma0/Run2023D-22Sep2023_v2-v1/MINIAOD",
           "tag": "EGamma0_Run2023Dv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2023D-22Sep2023_v1-v1/MINIAOD",
           "tag": "EGamma1_Run2023Dv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/EGamma1/Run2023D-22Sep2023_v2-v1/MINIAOD",
           "tag": "EGamma1_Run2023Dv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       }
    ]

elif args.year=="2023-postBPix" and args.datatype=="data" and args.efftype=="trg":
   DATASETS = [
       {
           "dataset": "/JetMET0/Run2023D-22Sep2023_v1-v1/MINIAOD",
           "tag": "JetMET0_Run2023Dv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/JetMET0/Run2023D-22Sep2023_v2-v1/MINIAOD",
           "tag": "JetMET0_Run2023Dv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2023D-22Sep2023_v1-v1/MINIAOD",
           "tag": "JetMET1_Run2023Dv1",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       },
       {
           "dataset": "/JetMET1/Run2023D-22Sep2023_v2-v1/MINIAOD",
           "tag": "JetMET1_Run2023Dv2",
           "isData": True,
           "json": "Cert_Collisions2023_366442_370790_Golden.json"
       }
    ]

elif args.year=="2022-preEE" and args.datatype=="mc" and args.efftype=="mu":
    DATASETS = [
        {
            "dataset": "/DYto2L-2Jets_MLL-50_2J_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v3/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2022-postEE" and args.datatype=="mc" and args.efftype=="mu":
    DATASETS = [
        {
            "dataset": "/DYto2L-2Jets_MLL-50_2J_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v3/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2023-preBPix" and args.datatype=="mc" and args.efftype=="mu":
    DATASETS = [
        {
            "dataset": "/DYto2L-2Jets_MLL-50_2J_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v4/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2023-postBPix" and args.datatype=="mc" and args.efftype=="mu":
    DATASETS = [
        {
            "dataset": "/DYto2L-2Jets_MLL-50_2J_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v3/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2022-preEE" and args.datatype=="mc" and args.efftype=="el":
    DATASETS = [
        {
            "dataset": "/DYto2L-2Jets_MLL-50_2J_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v3/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2022-postEE" and args.datatype=="mc" and args.efftype=="el":
    DATASETS = [
        {
            "dataset": "/DYto2L-2Jets_MLL-50_2J_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v3/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2023-preBPix" and args.datatype=="mc" and args.efftype=="el":
    DATASETS = [
        {
            "dataset": "/DYto2L-2Jets_MLL-50_2J_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v4/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2023-postBPix" and args.datatype=="mc" and args.efftype=="el":
    DATASETS = [
        {
            "dataset": "/DYto2L-2Jets_MLL-50_2J_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v3/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2022-preEE" and args.datatype=="mc" and args.efftype=="trg":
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
            "dataset": "/TTto2L2Nu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer22MiniAODv4-130X_mcRun3_2022_realistic_v5-v2/MINIAODSIM",
            "tag": "TT2L2Nu",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2022-postEE" and args.datatype=="mc" and args.efftype=="trg":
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
            "dataset": "/TTto2L2Nu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer22EEMiniAODv4-130X_mcRun3_2022_realistic_postEE_v6-v2/MINIAODSIM",
            "tag": "TT2L2Nu",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2023-preBPix" and args.datatype=="mc" and args.efftype=="trg":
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
            "dataset": "/TTto2L2Nu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer23MiniAODv4-130X_mcRun3_2023_realistic_v14-v2/MINIAODSIM",
            "tag": "TT2L2Nu",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2023-postBPix" and args.datatype=="mc" and args.efftype=="trg":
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
            "dataset": "/TTto2L2Nu_TuneCP5_13p6TeV_powheg-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v3/MINIAODSIM",
            "tag": "TT2L2Nu",
            "isData": False,
            "json": ""
        }
    ]

BASE_DIR = os.getcwd()
CONDOR   = f"{BASE_DIR}/condor_{args.datatype}_{args.year}_{args.efftype}"
LOGS     = f"{CONDOR}/logs"

OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-preEE"
if args.efftype == "mu" and args.year == "2022-preEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2022-preEE"
elif args.efftype == "el" and args.year == "2022-preEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/ELEFF2022-preEE"
elif args.efftype == "chargemisid" and args.year == "2022-preEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2022-preEE"
elif args.efftype == "trg" and args.year == "2022-preEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2022-preEE"
elif args.efftype == "mu" and args.year == "2022-postEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2022-postEE"
elif args.efftype == "el" and args.year == "2022-postEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/ELEFF2022-postEE"
elif args.efftype == "chargemisid" and args.year == "2022-postEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2022-postEE"
elif args.efftype == "trg" and args.year == "2022-postEE":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2022-postEE"
elif args.efftype == "mu" and args.year == "2023-preBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2023-preBPix"
elif args.efftype == "el" and args.year == "2023-preBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/ELEFF2023-preBPix"
elif args.efftype == "chargemisid" and args.year == "2023-preBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2023-preBPix"
elif args.efftype == "trg" and args.year == "2023-preBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2023-preBPix"
elif args.efftype == "mu" and args.year == "2023-postBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2023-postBPix"
elif args.efftype == "el" and args.year == "2023-postBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/ELEFF2023-postBPix"
elif args.efftype == "chargemisid" and args.year == "2023-postBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2023-postBPix"
elif args.efftype == "trg" and args.year == "2023-postBPix":
    OUTBASE = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2023-postBPix"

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

    cfg = "run_lxbatch_ssmm_2022-preEEdata_cfg.py"
    if args.year=="2022-preEE" and args.datatype=="mc" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2022-preEEmc_cfg.py"
    elif args.year=="2022-preEE" and args.datatype=="data" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2022-preEEdata_cfg.py"
    elif args.year=="2022-preEE" and args.datatype=="mc" and args.efftype=="el": cfg = "run_lxbatch_eleff_2022-preEEmc_cfg.py"
    elif args.year=="2022-preEE" and args.datatype=="data" and args.efftype=="el": cfg = "run_lxbatch_eleff_2022-preEEdata_cfg.py"
    elif args.year=="2022-preEE" and args.datatype=="mc" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2022-preEEmc_cfg.py"
    elif args.year=="2022-preEE" and args.datatype=="data" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2022-preEEdata_cfg.py"
    elif args.year=="2022-preEE" and args.datatype=="mc" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2022-preEEmc_cfg.py"
    elif args.year=="2022-preEE" and args.datatype=="data" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2022-preEEdata_cfg.py"
    elif args.year=="2022-postEE" and args.datatype=="mc" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2022-postEEmc_cfg.py"
    elif args.year=="2022-postEE" and args.datatype=="data" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2022-postEEdata_cfg.py"
    elif args.year=="2022-postEE" and args.datatype=="mc" and args.efftype=="el": cfg = "run_lxbatch_eleff_2022-postEEmc_cfg.py"
    elif args.year=="2022-postEE" and args.datatype=="data" and args.efftype=="el": cfg = "run_lxbatch_eleff_2022-postEEdata_cfg.py"
    elif args.year=="2022-postEE" and args.datatype=="mc" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2022-postEEmc_cfg.py"
    elif args.year=="2022-postEE" and args.datatype=="data" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2022-postEEdata_cfg.py"
    elif args.year=="2022-postEE" and args.datatype=="mc" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2022-postEEmc_cfg.py"
    elif args.year=="2022-postEE" and args.datatype=="data" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2022-postEEdata_cfg.py"
    elif args.year=="2023-preBPix" and args.datatype=="mc" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2023-preBPixmc_cfg.py"
    elif args.year=="2023-preBPix" and args.datatype=="data" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2023-preBPixdata_cfg.py"
    elif args.year=="2023-preBPix" and args.datatype=="mc" and args.efftype=="el": cfg = "run_lxbatch_eleff_2023-preBPixmc_cfg.py"
    elif args.year=="2023-preBPix" and args.datatype=="data" and args.efftype=="el": cfg = "run_lxbatch_eleff_2023-preBPixdata_cfg.py"
    elif args.year=="2023-preBPix" and args.datatype=="mc" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2023-preBPixmc_cfg.py"
    elif args.year=="2023-preBPix" and args.datatype=="data" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2023-preBPixdata_cfg.py"
    elif args.year=="2023-preBPix" and args.datatype=="mc" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2023-preBPixmc_cfg.py"
    elif args.year=="2023-preBPix" and args.datatype=="data" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2023-preBPixdata_cfg.py"
    elif args.year=="2023-postBPix" and args.datatype=="mc" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2023-postBPixmc_cfg.py"
    elif args.year=="2023-postBPix" and args.datatype=="data" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2023-postBPixdata_cfg.py"
    elif args.year=="2023-postBPix" and args.datatype=="mc" and args.efftype=="el": cfg = "run_lxbatch_eleff_2023-postBPixmc_cfg.py"
    elif args.year=="2023-postBPix" and args.datatype=="data" and args.efftype=="el": cfg = "run_lxbatch_eleff_2023-postBPixdata_cfg.py"
    elif args.year=="2023-postBPix" and args.datatype=="mc" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2023-postBPixmc_cfg.py"
    elif args.year=="2023-postBPix" and args.datatype=="data" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2023-postBPixdata_cfg.py"
    elif args.year=="2023-postBPix" and args.datatype=="mc" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2023-postBPixmc_cfg.py"
    elif args.year=="2023-postBPix" and args.datatype=="data" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2023-postBPixdata_cfg.py"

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
