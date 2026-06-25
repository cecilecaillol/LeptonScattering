from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_SSEM2024'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_ssem_2024data_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = (
    'https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions24/Cert_Collisions2024_378981_386951_Golden.json'
)
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/SSEM2024/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'Muon0_2024C':  "/Muon0/Run2024C-MINIv6NANOv15-v1/MINIAOD",
    'Muon0_2024D':  "/Muon0/Run2024D-MINIv6NANOv15-v1/MINIAOD",
    'Muon0_2024E':  "/Muon0/Run2024E-MINIv6NANOv15-v1/MINIAOD",
    'Muon0_2024F':  "/Muon0/Run2024F-MINIv6NANOv15-v1/MINIAOD",
    'Muon0_2024G':  "/Muon0/Run2024G-MINIv6NANOv15-v1/MINIAOD",
    'Muon0_2024H':  "/Muon0/Run2024H-MINIv6NANOv15-v1/MINIAOD",
    'Muon0_2024Iv1':"/Muon0/Run2024I-MINIv6NANOv15-v1/MINIAOD",
    'Muon0_2024Iv2':"/Muon0/Run2024I-MINIv6NANOv15_v2-v1/MINIAOD",

    'Muon1_2024C':  "/Muon1/Run2024C-MINIv6NANOv15-v1/MINIAOD",
    'Muon1_2024D':  "/Muon1/Run2024D-MINIv6NANOv15-v1/MINIAOD",
    'Muon1_2024E':  "/Muon1/Run2024E-MINIv6NANOv15-v1/MINIAOD",
    'Muon1_2024F':  "/Muon1/Run2024F-MINIv6NANOv15-v1/MINIAOD",
    'Muon1_2024G':  "/Muon1/Run2024G-MINIv6NANOv15-v2/MINIAOD",
    'Muon1_2024H':  "/Muon1/Run2024H-MINIv6NANOv15-v2/MINIAOD",
    'Muon1_2024Iv1':"/Muon1/Run2024I-MINIv6NANOv15-v1/MINIAOD",
    'Muon1_2024Iv2':"/Muon1/Run2024I-MINIv6NANOv15_v2-v1/MINIAOD",

    'MuonEG_2024C': "/MuonEG/Run2024C-MINIv6NANOv15-v1/MINIAOD",
    'MuonEG_2024D': "/MuonEG/Run2024D-MINIv6NANOv15-v1/MINIAOD",
    'MuonEG_2024E': "/MuonEG/Run2024E-MINIv6NANOv15-v1/MINIAOD",
    'MuonEG_2024F': "/MuonEG/Run2024F-MINIv6NANOv15-v2/MINIAOD",
    'MuonEG_2024G': "/MuonEG/Run2024G-MINIv6NANOv15-v3/MINIAOD",
    'MuonEG_2024H': "/MuonEG/Run2024H-MINIv6NANOv15-v2/MINIAOD",
    'MuonEG_2024Iv1':"/MuonEG/Run2024I-MINIv6NANOv15-v2/MINIAOD",
    'MuonEG_2024Iv2':"/MuonEG/Run2024I-MINIv6NANOv15_v2-v2/MINIAOD",
}

# =====================
# Submission loop
# =====================
for requestName, dataset in datasets.items():
    config.General.requestName = requestName
    config.Data.inputDataset = dataset

    try:
        print(f"Submitting {requestName}")
        crabCommand('submit', config=config)

    except (HTTPException, ClientException) as e:
        print(f"Failed submitting {requestName}: {e}")

