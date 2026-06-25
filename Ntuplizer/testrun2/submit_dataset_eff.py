#!/usr/bin/env python2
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

#mu 2018 data
DATASETS = [
    {
        "dataset": "/SingleMuon/Run2018A-UL2018_MiniAODv2_GT36-v2/MINIAOD",
        "tag": "SingleMuon_Run2018A",
        "isData": True,
        "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
    },
    {
        "dataset": "/SingleMuon/Run2018B-UL2018_MiniAODv2_GT36-v2/MINIAOD",
        "tag": "SingleMuon_Run2018B",
        "isData": True,
        "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
    },
    {
        "dataset": "/SingleMuon/Run2018C-UL2018_MiniAODv2_GT36-v3/MINIAOD",
        "tag": "SingleMuon_Run2018C",
        "isData": True,
        "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
    },
    {
        "dataset": "/SingleMuon/Run2018D-UL2018_MiniAODv2_GT36-v2/MINIAOD",
        "tag": "SingleMuon_Run2018D",
        "isData": True,
        "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
    }
]

if args.year=="2018" and args.datatype=="data" and (args.efftype=="el" or args.efftype=="chargemisid"):
   DATASETS = [
       {
           "dataset": "/EGamma/Run2018A-UL2018_MiniAODv2-v1/MINIAOD",
           "tag": "EGamma_Run2018A",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/EGamma/Run2018B-UL2018_MiniAODv2-v1/MINIAOD",
           "tag": "EGamma_Run2018B",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/EGamma/Run2018C-UL2018_MiniAODv2-v1/MINIAOD",
           "tag": "EGamma_Run2018C",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/EGamma/Run2018D-UL2018_MiniAODv2-v2/MINIAOD",
           "tag": "EGamma_Run2018D",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       }
   ]

if args.year=="2018" and args.datatype=="data" and args.efftype=="trg":
   DATASETS = [
       {
           "dataset": "/MET/Run2018A-UL2018_MiniAODv2-v2/MINIAOD",
           "tag": "MET_Run2018A",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/MET/Run2018B-UL2018_MiniAODv2-v2/MINIAOD",
           "tag": "MET_Run2018B",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/MET/Run2018C-UL2018_MiniAODv2-v1/MINIAOD",
           "tag": "MET_Run2018C",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/MET/Run2018D-UL2018_MiniAODv2-v1/MINIAOD",
           "tag": "MET_Run2018D",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       }
   ]

elif args.year=="2017" and args.datatype=="data" and args.efftype=="mu":
   DATASETS = [
       {
           "dataset": "/SingleMuon/Run2017B-UL2017_MiniAODv2_GT36-v2/MINIAOD",
           "tag": "SingleMuon_Run2017B",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2017C-UL2017_MiniAODv2_GT36-v2/MINIAOD",
           "tag": "SingleMuon_Run2017C",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2017D-UL2017_MiniAODv2_GT36-v2/MINIAOD",
           "tag": "SingleMuon_Run2017D",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2017E-UL2017_MiniAODv2_GT36-v2/MINIAOD",
           "tag": "SingleMuon_Run2017E",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2017F-UL2017_MiniAODv2_GT36-v2/MINIAOD",
           "tag": "SingleMuon_Run2017F",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       }
   ]

elif args.year=="2017" and args.datatype=="data" and (args.efftype=="el" or args.efftype=="chargemisid"):
   DATASETS = [
       {
           "dataset": "/SingleElectron/Run2017B-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "SingleElectron_Run2017B",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/SingleElectron/Run2017C-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "SingleElectron_Run2017C",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/SingleElectron/Run2017D-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "SingleElectron_Run2017D",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/SingleElectron/Run2017E-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "SingleElectron_Run2017E",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/SingleElectron/Run2017F-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "SingleElectron_Run2017F",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       }
   ]

elif args.year=="2017" and args.datatype=="data" and args.efftype=="trg":
   DATASETS = [
       {
           "dataset": "/MET/Run2017B-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MET_Run2017B",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/MET/Run2017C-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MET_Run2017C",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/MET/Run2017D-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MET_Run2017D",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/MET/Run2017E-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MET_Run2017E",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/MET/Run2017F-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MET_Run2017F",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       }
   ]

elif args.year=="2016-postVFP" and args.datatype=="data" and args.efftype=="mu":
   DATASETS = [
       {
           "dataset": "/SingleMuon/Run2016F-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleMuon_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2016G-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleMuon_Run2016G",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2016H-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleMuon_Run2016H",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       }
   ]

elif args.year=="2016-postVFP" and args.datatype=="data" and (args.efftype=="el" or args.efftype=="chargemisid"):
   DATASETS = [
       {
           "dataset": "/SingleElectron/Run2016F-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleElectron_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleElectron/Run2016G-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleElectron_Run2016G",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleElectron/Run2016H-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleElectron_Run2016H",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       }
   ]

elif args.year=="2016-postVFP" and args.datatype=="data" and args.efftype=="trg":
   DATASETS = [
       {
           "dataset": "/MET/Run2016F-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MET_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MET/Run2016G-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MET_Run2016G",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MET/Run2016F-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MET_Run2016H",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       }
   ]

elif args.year=="2016-preVFP" and args.datatype=="data" and args.efftype=="mu":
   DATASETS = [
       {
           "dataset": "/SingleMuon/Run2016B-ver2_HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleMuon_Run2016Bv2",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2016C-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleMuon_Run2016C",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2016D-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleMuon_Run2016D",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2016E-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleMuon_Run2016E",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2016F-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleMuon_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       }
   ]

elif args.year=="2016-preVFP" and args.datatype=="data" and (args.efftype=="el" or args.efftype=="chargemisid"):
   DATASETS = [
       {
           "dataset": "/SingleElectron/Run2016B-ver2_HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleElectron_Run2016Bv2",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleElectron/Run2016C-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleElectron_Run2016C",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleElectron/Run2016D-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleElectron_Run2016D",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleElectron/Run2016E-HIPM_UL2016_MiniAODv2-v5/MINIAOD",
           "tag": "SingleElectron_Run2016E",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleElectron/Run2016F-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleElectron_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       }
   ]

elif args.year=="2016-preVFP" and args.datatype=="data" and args.efftype=="trg":
   DATASETS = [
       {
           "dataset": "/MET/Run2016B-21Feb2020_ver2_UL2016_HIPM-v1/MINIAOD",
           "tag": "MET_Run2016Bv2",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MET/Run2016C-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MET_Run2016C",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MET/Run2016D-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MET_Run2016D",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MET/Run2016E-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MET_Run2016E",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MET/Run2016F-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MET_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       }
   ]



elif args.year=="2018" and args.datatype=="mc" and args.efftype=="mu":
    DATASETS = [
        {
            "dataset": "/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2018" and args.datatype=="mc" and args.efftype=="el":
    DATASETS = [
        {
            "dataset": "/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2018" and args.datatype=="mc" and args.efftype=="trg":
    DATASETS = [
        {   
            "dataset": "/WZTo3LNu_mllmin4p0_TuneCP5_13TeV-powheg-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZTo4L_TuneCP5_13TeV_powheg_pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {   
            "dataset": "/TTTo2L2Nu_TuneCP5_13TeV-powheg-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v1/MINIAODSIM",
            "tag": "TT2L2Nu",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2017" and args.datatype=="mc" and args.efftype=="mu":
    DATASETS = [
        {
            "dataset": "/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2017" and args.datatype=="mc" and args.efftype=="el":
    DATASETS = [
        {
            "dataset": "/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2017" and args.datatype=="mc" and args.efftype=="trg":
    DATASETS = [
        {   
            "dataset": "/WZTo3LNu_mllmin4p0_TuneCP5_13TeV-powheg-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZTo4L_TuneCP5_13TeV_powheg_pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTTo2L2Nu_TuneCP5_13TeV-powheg-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v1/MINIAODSIM",
            "tag": "TT2L2Nu",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-postVFP" and args.datatype=="mc" and args.efftype=="mu":
    DATASETS = [
        {
            "dataset": "/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v1/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-postVFP" and args.datatype=="mc" and args.efftype=="el":
    DATASETS = [
        {
            "dataset": "/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v1/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-postVFP" and args.datatype=="mc" and args.efftype=="trg":
    DATASETS = [
        {   
            "dataset": "/WZTo3LNu_mllmin4p0_TuneCP5_13TeV-powheg-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZTo4L_TuneCP5_13TeV_powheg_pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v1/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTTo2L2Nu_TuneCP5_13TeV-powheg-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v1/MINIAODSIM",
            "tag": "TT2L2Nu",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-preVFP" and args.datatype=="mc" and args.efftype=="mu":
    DATASETS = [
        {
            "dataset": "/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v1/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-preVFP" and args.datatype=="mc" and args.efftype=="el":
    DATASETS = [
        {
            "dataset": "/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v1/MINIAODSIM",
            "tag": "DYLL",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-preVFP" and args.datatype=="mc" and args.efftype=="trg":
    DATASETS = [
        {
            "dataset": "/WZTo3LNu_mllmin4p0_TuneCP5_13TeV-powheg-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v1/MINIAODSIM",
            "tag": "WZ3LNu",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZTo4L_TuneCP5_13TeV_powheg_pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "ZZ4L",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTTo2L2Nu_TuneCP5_13TeV-powheg-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v1/MINIAODSIM",
            "tag": "TT2L2Nu",
            "isData": False,
            "json": ""
        }
    ]

BASE_DIR = os.getcwd()
CONDOR   = BASE_DIR + "/condor_"+args.datatype+"_"+args.year+"_"+args.efftype
LOGS     = CONDOR + "/logs"
OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2018"
if args.efftype=="mu" and args.year=="2018":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2018"
elif args.efftype=="el" and args.year=="2018":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/ELEFF2018"
elif args.efftype=="chargemisid" and args.year=="2018":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2018"
elif args.efftype=="trg" and args.year=="2018":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2018"
if args.efftype=="mu" and args.year=="2017":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2017"
elif args.efftype=="el" and args.year=="2017":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/ELEFF2017"
elif args.efftype=="chargemisid" and args.year=="2017":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2017"
elif args.efftype=="trg" and args.year=="2017":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2017"
if args.efftype=="mu" and args.year=="2016-postVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2016-postVFP"
elif args.efftype=="el" and args.year=="2016-postVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/ELEFF2016-postVFP"
elif args.efftype=="chargemisid" and args.year=="2016-postVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2016-postVFP"
elif args.efftype=="trg" and args.year=="2016-postVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2016-postVFP"
if args.efftype=="mu" and args.year=="2016-preVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2016-preVFP"
elif args.efftype=="el" and args.year=="2016-preVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/ELEFF2016-preVFP"
elif args.efftype=="chargemisid" and args.year=="2016-preVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2016-preVFP"
elif args.efftype=="trg" and args.year=="2016-preVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2016-preVFP"

WORKER   = BASE_DIR + "/worker.sh"

# -----------------------------
# Setup directories
# -----------------------------

for d in [CONDOR, LOGS, OUTBASE]:
    if not os.path.exists(d):
        os.makedirs(d)

# -----------------------------
# Helpers
# -----------------------------

def das_files(dataset):
    """
    Query DAS and return list of ROOT files
    """
    out = subprocess.check_output([
        "dasgoclient",
        "-query", "file dataset=%s" % dataset,
        "-limit", "0"
    ])
    return [l.strip() for l in out.splitlines() if l.strip()]

# -----------------------------
# Main loop
# -----------------------------

finalfile = open(os.path.join(CONDOR, "do_submit.sh"),"w")

cfg = "run_lxbatch_ssmm_2018data_cfg.py"
if args.year=="2018" and args.datatype=="mc" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2018mc_cfg.py"
elif args.year=="2018" and args.datatype=="data" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2018data_cfg.py"
elif args.year=="2018" and args.datatype=="mc" and args.efftype=="el": cfg = "run_lxbatch_eleff_2018mc_cfg.py"
elif args.year=="2018" and args.datatype=="data" and args.efftype=="el": cfg = "run_lxbatch_eleff_2018data_cfg.py"
elif args.year=="2018" and args.datatype=="mc" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2018mc_cfg.py"
elif args.year=="2018" and args.datatype=="data" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2018data_cfg.py"
elif args.year=="2018" and args.datatype=="mc" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2018mc_cfg.py"
elif args.year=="2018" and args.datatype=="data" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2018data_cfg.py"
elif args.year=="2017" and args.datatype=="mc" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2017mc_cfg.py"
elif args.year=="2017" and args.datatype=="data" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2017data_cfg.py"
elif args.year=="2017" and args.datatype=="mc" and args.efftype=="el": cfg = "run_lxbatch_eleff_2017mc_cfg.py"
elif args.year=="2017" and args.datatype=="data" and args.efftype=="el": cfg = "run_lxbatch_eleff_2017data_cfg.py"
elif args.year=="2017" and args.datatype=="mc" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2017mc_cfg.py"
elif args.year=="2017" and args.datatype=="data" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2017data_cfg.py"
elif args.year=="2017" and args.datatype=="mc" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2017mc_cfg.py"
elif args.year=="2017" and args.datatype=="data" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2017data_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="mc" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2016-postVFPmc_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="data" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2016-postVFPdata_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="mc" and args.efftype=="el": cfg = "run_lxbatch_eleff_2016-postVFPmc_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="data" and args.efftype=="el": cfg = "run_lxbatch_eleff_2016-postVFPdata_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="mc" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2016-postVFPmc_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="data" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2016-postVFPdata_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="mc" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2016-postVFPmc_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="data" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2016-postVFPdata_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="mc" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2016-preVFPmc_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="data" and args.efftype=="mu": cfg = "run_lxbatch_mueff_2016-preVFPdata_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="mc" and args.efftype=="el": cfg = "run_lxbatch_eleff_2016-preVFPmc_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="data" and args.efftype=="el": cfg = "run_lxbatch_eleff_2016-preVFPdata_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="mc" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2016-preVFPmc_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="data" and args.efftype=="trg": cfg = "run_lxbatch_trgeff_2016-preVFPdata_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="mc" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2016-preVFPmc_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="data" and args.efftype=="chargemisid": cfg = "run_lxbatch_chargemisid_2016-preVFPdata_cfg.py"

for ds in DATASETS:

    dataset = ds["dataset"]
    tag     = ds["tag"]
    json    = ds["json"]

    print("Processing dataset: %s" % dataset)

    outdir = os.path.join(OUTBASE, tag)
    if not os.path.exists(outdir):
        os.makedirs(outdir)

    # Joblist path
    joblist = os.path.join(CONDOR, "%s.jobs" % tag)

    files = das_files(dataset)

    njobs = 0
    with open(joblist, "w") as jl:
        for f in files:

            outfile = os.path.join(outdir, os.path.basename(f))
            if os.path.exists(outfile):
                continue

            jl.write("%s %s %s %s %s\n" % (cfg, f, outdir, CONDOR, json))
            njobs += 1

    if njobs == 0:
        print("  -> All files already processed, skipping")
        continue

    # Submit file
    subfile = os.path.join(CONDOR, "%s.sub" % tag)

    with open(subfile, "w") as sub:
        sub.write("""
universe                = vanilla
executable              = {worker}

arguments               = $(cfg) $(inputFile) $(outputDir) $(condorDir) $(jsonFile)

output                  = {logs}/{tag}_$(ClusterId)_$(ProcId).out
error                   = {logs}/{tag}_$(ClusterId)_$(ProcId).err
log                     = {logs}/{tag}.log

+JobFlavour             = "workday"
+AccountingGroup        = "group_u_CMST3.all"
MY.SingularityImage     = "/cvmfs/unpacked.cern.ch/gitlab-registry.cern.ch/cms-cat/cmssw-lxplus/cmssw-el7-lxplus:latest/"

use_x509userproxy = true
x509userproxy = {condor}/myproxy509
should_transfer_files   = YES
transfer_input_files = {condor}/myproxy509
when_to_transfer_output = ON_EXIT

queue cfg,inputFile,outputDir,condorDir,jsonFile from {joblist}
""".format(
            worker=WORKER,
            logs=LOGS,
            tag=tag,
            condor=CONDOR,
            joblist=joblist
        ))

    finalfile.write("condor_submit "+subfile+"\n")
    print("Dont forget to do: voms-proxy-init --voms cms --valid 72:00 --out condor_"+args.datatype+"_"+args.year+"_"+args.efftype+"/myproxy509")
    print("  -> Submitting %d jobs" % njobs)
    #subprocess.call(["condor_submit", subfile])

