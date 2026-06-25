#!/usr/bin/env python2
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

#ssmm 2018 data
DATASETS = [
    {
        "dataset": "/DoubleMuon/Run2018A-UL2018_MiniAODv2_GT36-v1/MINIAOD",
        "tag": "DoubleMuon_Run2018A",
        "isData": True,
        "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
    },
    {
        "dataset": "/DoubleMuon/Run2018B-UL2018_MiniAODv2_GT36-v1/MINIAOD",
        "tag": "DoubleMuon_Run2018B",
        "isData": True,
        "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
    },
    {
        "dataset": "/DoubleMuon/Run2018C-UL2018_MiniAODv2_GT36-v1/MINIAOD",
        "tag": "DoubleMuon_Run2018C",
        "isData": True,
        "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
    },
    {
        "dataset": "/DoubleMuon/Run2018D-UL2018_MiniAODv2_GT36-v1/MINIAOD",
        "tag": "DoubleMuon_Run2018D",
        "isData": True,
        "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
    },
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

if args.year=="2018" and args.datatype=="data" and args.finalstate=="ssem":
   DATASETS = [
       {
           "dataset": "/DoubleMuon/Run2018A-UL2018_MiniAODv2_GT36-v1/MINIAOD",
           "tag": "DoubleMuon_Run2018A",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2018B-UL2018_MiniAODv2_GT36-v1/MINIAOD",
           "tag": "DoubleMuon_Run2018B",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2018C-UL2018_MiniAODv2_GT36-v1/MINIAOD",
           "tag": "DoubleMuon_Run2018C",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2018D-UL2018_MiniAODv2_GT36-v1/MINIAOD",
           "tag": "DoubleMuon_Run2018D",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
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
       },
       {
           "dataset": "/MuonEG/Run2018A-UL2018_MiniAODv2_GT36-v1/MINIAOD",
           "tag": "MuonEG_Run2018A",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2018B-UL2018_MiniAODv2_GT36-v1/MINIAOD",
           "tag": "MuonEG_Run2018B",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2018C-UL2018_MiniAODv2_GT36-v1/MINIAOD",
           "tag": "MuonEG_Run2018C",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2018D-UL2018_MiniAODv2_GT36-v1/MINIAOD",
           "tag": "MuonEG_Run2018D",
           "isData": True,
           "json": "Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt"
       }
   ]

elif args.year=="2017" and args.datatype=="data" and args.finalstate=="ssem":
   DATASETS = [
       {
           "dataset": "/DoubleMuon/Run2017B-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2017B",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2017C-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2017C",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2017D-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2017D",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2017E-UL2017_MiniAODv2-v2/MINIAOD",
           "tag": "DoubleMuon_Run2017E",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2017F-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2017F",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2017B-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MuonEG_Run2017B",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2017C-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MuonEG_Run2017C",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2017D-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MuonEG_Run2017D",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2017E-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MuonEG_Run2017E",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2017F-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MuonEG_Run2017F",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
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

elif args.year=="2017" and args.datatype=="data" and args.finalstate=="ssmm":
   DATASETS = [
       {
           "dataset": "/DoubleMuon/Run2017B-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2017B",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2017C-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2017C",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2017D-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2017D",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2017E-UL2017_MiniAODv2-v2/MINIAOD",
           "tag": "DoubleMuon_Run2017E",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2017F-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2017F",
           "isData": True,
           "json": "Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt"
       },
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

elif args.year=="2016-postVFP" and args.datatype=="data" and args.finalstate=="ssem":
   DATASETS = [
       {
           "dataset": "/MuonEG/Run2016F-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MuonEG_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2016G-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MuonEG_Run2016G",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2016H-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MuonEG_Run2016H",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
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
       },
       {
           "dataset": "/DoubleMuon/Run2016F-UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016G-UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016G",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016H-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "DoubleMuon_Run2016H",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       }
   ]

elif args.year=="2016-postVFP" and args.datatype=="data" and args.finalstate=="ssmm":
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
       },
       {
           "dataset": "/DoubleMuon/Run2016F-UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016G-UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016G",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016H-UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "DoubleMuon_Run2016H",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       }
   ]

elif args.year=="2016-preVFP" and args.datatype=="data" and args.finalstate=="ssem":
   DATASETS = [
       {
           "dataset": "/MuonEG/Run2017B-UL2017_MiniAODv2-v1/MINIAOD",
           "tag": "MuonEG_Run2016Bv1",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2016B-ver2_HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MuonEG_Run2016Bv2",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2016C-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MuonEG_Run2016C",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2016D-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MuonEG_Run2016D",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2016E-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MuonEG_Run2016E",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/MuonEG/Run2016F-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "MuonEG_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/SingleMuon/Run2016B-ver1_HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleMuon_Run2016Bv1",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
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
       },
       {
           "dataset": "/DoubleMuon/Run2016B-ver1_HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016Bv1",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016B-ver2_HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016Bv2",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016C-HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016C",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016D-HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016D",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016E-HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016E",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016F-HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       }
   ]

elif args.year=="2016-preVFP" and args.datatype=="data" and args.finalstate=="ssmm":
   DATASETS = [
       {
           "dataset": "/SingleMuon/Run2016B-ver1_HIPM_UL2016_MiniAODv2-v2/MINIAOD",
           "tag": "SingleMuon_Run2016Bv1",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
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
       },
       {
           "dataset": "/DoubleMuon/Run2016B-ver1_HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016Bv1",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016B-ver2_HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016Bv2",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016C-HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016C",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016D-HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016D",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016E-HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016E",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       },
       {
           "dataset": "/DoubleMuon/Run2016F-HIPM_UL2016_MiniAODv2-v1/MINIAOD",
           "tag": "DoubleMuon_Run2016F",
           "isData": True,
           "json": "Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt"
       }
   ]

elif args.year=="2018" and args.datatype=="signal" and (args.finalstate=="fiducial" or args.finalstate=="ssem" or args.finalstate=="ssmm"):
    DATASETS = [
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/epmp_el_2018_MiniAOD",
            "tag": "epmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/epmp_sda_2018_MiniAOD",
            "tag": "epmp_sda",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/mpmp_el_2018_MiniAOD",
            "tag": "mpmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/mpmp_sda_2018_MiniAOD",
            "tag": "mpmp_sda",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2018" and args.datatype=="ggll" and (args.finalstate=="ssem" or args.finalstate=="ssmm"):
    DATASETS = [
        {
            "dataset": "/eos/cms/store/cmst3/group/taug2/MiniAOD/GGToMuMu_Elastic_PT_10GeV_RunIISummer20UL18_superchic_isurv4",
            "tag": "GGMM_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/cmst3/group/taug2/MiniAOD/GGToMuMu_ElInel_PT_10GeV_RunIISummer20UL18_superchic_isurv4",
            "tag": "GGMM_elinel",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/cmst3/group/taug2/MiniAOD/GGToMuMu_InelEl_PT_10GeV_RunIISummer20UL18_superchic_isurv4",
            "tag": "GGMM_inelel",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/cmst3/group/taug2/MiniAOD/GGToMuMu_Inel_PT_10GeV_RunIISummer20UL18_superchic_isurv4",
            "tag": "GGMM_inel",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/cmst3/group/taug2/MiniAOD/GGToElEl_Elastic_PT_10GeV_RunIISummer20UL18_superchic_isurv4",
            "tag": "GGEE_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/cmst3/group/taug2/MiniAOD/GGToElEl_ElInel_PT_10GeV_RunIISummer20UL18_superchic_isurv4",
            "tag": "GGEE_elinel",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/cmst3/group/taug2/MiniAOD/GGToElEl_InelEl_PT_10GeV_RunIISummer20UL18_superchic_isurv4",
            "tag": "GGEE_inelel",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/cmst3/group/taug2/MiniAOD/GGToElEl_Inel_PT_10GeV_RunIISummer20UL18_superchic_isurv4",
            "tag": "GGEE_inel",
            "isData": False,
            "json": ""
        },
    ]

elif args.year=="2017" and args.datatype=="signal" and (args.finalstate=="fiducial" or args.finalstate=="ssem" or args.finalstate=="ssmm"):
    DATASETS = [
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/epmp_el_2017_MiniAOD",
            "tag": "epmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/epmp_sda_2017_MiniAOD",
            "tag": "epmp_sda",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/mpmp_el_2017_MiniAOD",
            "tag": "mpmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/mpmp_sda_2017_MiniAOD",
            "tag": "mpmp_sda",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-postVFP" and args.datatype=="signal" and (args.finalstate=="fiducial" or args.finalstate=="ssem" or args.finalstate=="ssmm"):
    DATASETS = [
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/epmp_el_2016-postVFP_MiniAOD",
            "tag": "epmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/epmp_sda_2016-postVFP_MiniAOD",
            "tag": "epmp_sda",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/mpmp_el_2016-postVFP_MiniAOD",
            "tag": "mpmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/mpmp_sda_2016-postVFP_MiniAOD",
            "tag": "mpmp_sda",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-preVFP" and args.datatype=="signal" and (args.finalstate=="fiducial" or args.finalstate=="ssem" or args.finalstate=="ssmm"):
    DATASETS = [
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/epmp_el_2016-preVFP_MiniAOD",
            "tag": "epmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/epmp_sda_2016-preVFP_MiniAOD",
            "tag": "epmp_sda",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/mpmp_el_2016-preVFP_MiniAOD",
            "tag": "mpmp_el",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/mpmp_sda_2016-preVFP_MiniAOD",
            "tag": "mpmp_sda",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2018" and args.datatype=="mc" and args.finalstate=="ssem":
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
            "dataset": "/WWTo2L2Nu_TuneCP5_DoubleScattering_13TeV-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZGToLLG_01J_5f_lowMLL_lowGPt_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "ZGv1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZGToLLG_01J_5f_lowMLL_lowGPt_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1_ext1-v2/MINIAODSIM",
            "tag": "ZGv2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGToLNuG_01J_5f_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v1/MINIAODSIM",
            "tag": "WG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttWJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttZJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "TTZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TGJets_leptonDecays_TuneCP5_13TeV-amcatnlo-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "TG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWG_TuneCP5_13TeV-amcatnlo-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "WWG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTGamma_Dilept_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v1/MINIAODSIM",
            "tag": "TTG",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2018" and args.datatype=="mc" and args.finalstate=="ssmm":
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
            "dataset": "/WWTo2L2Nu_TuneCP5_DoubleScattering_13TeV-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttWJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttZJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "TTZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL18MiniAODv2-106X_upgrade2018_realistic_v16_L1v1-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2017" and args.datatype=="mc" and args.finalstate=="ssem":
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
            "dataset": "/WWTo2L2Nu_TuneCP5_DoubleScattering_13TeV-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZGToLLG_01J_5f_lowMLL_lowGPt_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "ZGv1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZGToLLG_01J_5f_lowMLL_lowGPt_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9_ext1-v2/MINIAODSIM",
            "tag": "ZGv2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGToLNuG_01J_5f_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v1/MINIAODSIM",
            "tag": "WG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttWJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttZJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "TTZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TGJets_leptonDecays_TuneCP5_13TeV-amcatnlo-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "TG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWG_TuneCP5_13TeV-amcatnlo-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v1/MINIAODSIM",
            "tag": "WWG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTGamma_Dilept_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v1/MINIAODSIM",
            "tag": "TTG",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2017" and args.datatype=="mc" and args.finalstate=="ssmm":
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
            "dataset": "/WWTo2L2Nu_TuneCP5_DoubleScattering_13TeV-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttWJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttZJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "TTZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL17MiniAODv2-106X_mc2017_realistic_v9-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-postVFP" and args.datatype=="mc" and args.finalstate=="ssem":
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
            "dataset": "/WWTo2L2Nu_TuneCP5_DoubleScattering_13TeV-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZGToLLG_01J_5f_lowMLL_lowGPt_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "ZGv1",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZGToLLG_01J_5f_lowMLL_lowGPt_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17_ext1-v2/MINIAODSIM",
            "tag": "ZGv2",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGToLNuG_01J_5f_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v1/MINIAODSIM",
            "tag": "WG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttWJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v4/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttZJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v4/MINIAODSIM",
            "tag": "TTZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TGJets_leptonDecays_TuneCP5_13TeV-amcatnlo-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "TG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWG_TuneCP5_13TeV-amcatnlo-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v1/MINIAODSIM",
            "tag": "WWG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTGamma_Dilept_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v1/MINIAODSIM",
            "tag": "TTG",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-postVFP" and args.datatype=="mc" and args.finalstate=="ssmm":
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
            "dataset": "/WWTo2L2Nu_TuneCP5_DoubleScattering_13TeV-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttWJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v4/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttZJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v4/MINIAODSIM",
            "tag": "TTZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODv2-106X_mcRun2_asymptotic_v17-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-preVFP" and args.datatype=="mc" and args.finalstate=="ssem":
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
            "dataset": "/WWTo2L2Nu_TuneCP5_DoubleScattering_13TeV-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZGToLLG_01J_5f_lowMLL_lowGPt_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "ZG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WGToLNuG_01J_5f_TuneCP5_13TeV-amcatnloFXFX-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v1/MINIAODSIM",
            "tag": "WG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttWJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttZJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "TTZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TGJets_leptonDecays_TuneCP5_13TeV-amcatnlo-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "TG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v1/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWG_TuneCP5_13TeV-amcatnlo-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v1/MINIAODSIM",
            "tag": "WWG",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/TTGamma_Dilept_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v1/MINIAODSIM",
            "tag": "TTG",
            "isData": False,
            "json": ""
        }
    ]

elif args.year=="2016-preVFP" and args.datatype=="mc" and args.finalstate=="ssmm":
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
            "dataset": "/WWTo2L2Nu_TuneCP5_DoubleScattering_13TeV-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "WWDPS",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttWJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "TTW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ttZJets_TuneCP5_13TeV_madgraphMLM_pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "TTZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWW_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "WWW",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WWZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v1/MINIAODSIM",
            "tag": "WWZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/WZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "WZZ",
            "isData": False,
            "json": ""
        },
        {
            "dataset": "/ZZZ_Inclusive_dim6_LO_TuneCP5_13TeV-madgraph-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v2/MINIAODSIM",
            "tag": "ZZZ",
            "isData": False,
            "json": ""
        }
    ]

BASE_DIR = os.getcwd()
CONDOR   = BASE_DIR + "/condor_"+args.datatype+"_"+args.year+"_"+args.finalstate
LOGS     = CONDOR + "/logs"
OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2018"
if args.finalstate=="ssem" and args.year=="2018":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018"
elif args.finalstate=="ssmm" and args.year=="2017":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017"
elif args.finalstate=="ssem" and args.year=="2017":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017"
elif args.finalstate=="ssmm" and args.year=="2016-postVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP"
elif args.finalstate=="ssem" and args.year=="2016-postVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP"
elif args.finalstate=="ssmm" and args.year=="2016-preVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-preVFP"
elif args.finalstate=="ssem" and args.year=="2016-preVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP"
elif args.finalstate=="fiducial" and args.year=="2018":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2018"
elif args.finalstate=="fiducial" and args.year=="2017":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2017"
elif args.finalstate=="fiducial" and args.year=="2016-postVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2016-postVFP"
elif args.finalstate=="fiducial" and args.year=="2016-preVFP":
    OUTBASE  = "/eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2016-preVFP"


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

#def eos_files(eos_path, redirector="root://eoscms.cern.ch"):
#    out = subprocess.check_output([
#        "xrdfs",
#        redirector,
#        "ls",
#        eos_path
#    ])
#    return [l.strip() for l in out.splitlines() if l.strip()]

def eos_files(eos_path):
    out = subprocess.check_output([
        "xrdfs",
        "root://eoscms.cern.ch",
        "ls",
        eos_path
    ])
    return ["root://eoscms.cern.ch/%s" % l.strip()
            for l in out.splitlines()
            if l.strip().endswith(".root")]

# -----------------------------
# Main loop
# -----------------------------

finalfile = open(os.path.join(CONDOR, "do_submit.sh"),"w")

cfg = "run_lxbatch_ssmm_2018data_cfg.py"
if args.year=="2018" and (args.datatype=="mc" or args.datatype=="signal" or args.datatype=="ggll") and args.finalstate=="ssem": cfg = "run_lxbatch_ssem_2018mc_cfg.py"
elif args.year=="2018" and args.datatype=="data" and args.finalstate=="ssem": cfg = "run_lxbatch_ssem_2018data_cfg.py"
elif args.year=="2018" and (args.datatype=="mc" or args.datatype=="signal" or args.datatype=="ggll") and args.finalstate=="ssmm": cfg = "run_lxbatch_ssmm_2018mc_cfg.py"
elif args.year=="2018" and args.datatype=="data" and args.finalstate=="ssmm": cfg = "run_lxbatch_ssmm_2018data_cfg.py"
elif args.year=="2017" and (args.datatype=="mc" or args.datatype=="signal") and args.finalstate=="ssem": cfg = "run_lxbatch_ssem_2017mc_cfg.py"
elif args.year=="2017" and args.datatype=="data" and args.finalstate=="ssem": cfg = "run_lxbatch_ssem_2017data_cfg.py"
elif args.year=="2017" and (args.datatype=="mc" or args.datatype=="signal") and args.finalstate=="ssmm": cfg = "run_lxbatch_ssmm_2017mc_cfg.py"
elif args.year=="2017" and args.datatype=="data" and args.finalstate=="ssmm": cfg = "run_lxbatch_ssmm_2017data_cfg.py"
elif args.year=="2016-postVFP" and (args.datatype=="mc" or args.datatype=="signal") and args.finalstate=="ssem": cfg = "run_lxbatch_ssem_2016-postVFPmc_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="data" and args.finalstate=="ssem": cfg = "run_lxbatch_ssem_2016-postVFPdata_cfg.py"
elif args.year=="2016-postVFP" and (args.datatype=="mc" or args.datatype=="signal") and args.finalstate=="ssmm": cfg = "run_lxbatch_ssmm_2016-postVFPmc_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="data" and args.finalstate=="ssmm": cfg = "run_lxbatch_ssmm_2016-postVFPdata_cfg.py"
elif args.year=="2016-preVFP" and (args.datatype=="mc" or args.datatype=="signal") and args.finalstate=="ssem": cfg = "run_lxbatch_ssem_2016-preVFPmc_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="data" and args.finalstate=="ssem": cfg = "run_lxbatch_ssem_2016-preVFPdata_cfg.py"
elif args.year=="2016-preVFP" and (args.datatype=="mc" or args.datatype=="signal") and args.finalstate=="ssmm": cfg = "run_lxbatch_ssmm_2016-preVFPmc_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="data" and args.finalstate=="ssmm": cfg = "run_lxbatch_ssmm_2016-preVFPdata_cfg.py"
elif args.year=="2018" and args.datatype=="signal" and args.finalstate=="fiducial": cfg = "run_lxbatch_fid_2018mc_cfg.py"
elif args.year=="2017" and args.datatype=="signal" and args.finalstate=="fiducial": cfg = "run_lxbatch_fid_2017mc_cfg.py"
elif args.year=="2016-postVFP" and args.datatype=="signal" and args.finalstate=="fiducial": cfg = "run_lxbatch_fid_2016-postVFPmc_cfg.py"
elif args.year=="2016-preVFP" and args.datatype=="signal" and args.finalstate=="fiducial": cfg = "run_lxbatch_fid_2016-preVFPmc_cfg.py"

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

    files = []
    if "eos" in dataset: files = eos_files(dataset)
    else: files = das_files(dataset)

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
    print("Dont forget to do: voms-proxy-init --voms cms --valid 72:00 --out condor_"+args.datatype+"_"+args.year+"_"+args.finalstate+"/myproxy509")
    print("  -> Submitting %d jobs" % njobs)
    #subprocess.call(["condor_submit", subfile])

