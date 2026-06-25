from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_Chargemisid2024'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_chargemisid_2024data_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = (
    'https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions24/Cert_Collisions2024_378981_386951_Golden.json'
)
config.Data.outLFNDirBase = (
    '/store/group/cmst3/group/slowmuons/LeptonScattering/Chargemisid2024/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'EGamma0_2024C':  "/EGamma0/Run2024C-MINIv6NANOv15-v1/MINIAOD",
    'EGamma0_2024D':  "/EGamma0/Run2024D-MINIv6NANOv15-v1/MINIAOD",
    'EGamma0_2024E':  "/EGamma0/Run2024E-MINIv6NANOv15-v1/MINIAOD",
    'EGamma0_2024F':  "/EGamma0/Run2024F-MINIv6NANOv15-v1/MINIAOD",
    'EGamma0_2024G':  "/EGamma0/Run2024G-MINIv6NANOv15-v2/MINIAOD",
    'EGamma0_2024H':  "/EGamma0/Run2024H-MINIv6NANOv15-v2/MINIAOD",
    'EGamma0_2024I':  "/EGamma0/Run2024I-MINIv6NANOv15-v1/MINIAOD",
    'EGamma1_2024C':  "/EGamma1/Run2024C-MINIv6NANOv15-v1/MINIAOD",
    'EGamma1_2024D':  "/EGamma1/Run2024D-MINIv6NANOv15-v1/MINIAOD",
    'EGamma1_2024E':  "/EGamma1/Run2024E-MINIv6NANOv15-v1/MINIAOD",
    'EGamma1_2024F':  "/EGamma1/Run2024F-MINIv6NANOv15-v1/MINIAOD",
    'EGamma1_2024G':  "/EGamma1/Run2024G-MINIv6NANOv15-v2/MINIAOD",
    'EGamma1_2024H':  "/EGamma1/Run2024H-MINIv6NANOv15-v1/MINIAOD",
    'EGamma1_2024I':  "/EGamma1/Run2024I-MINIv6NANOv15-v1/MINIAOD"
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

