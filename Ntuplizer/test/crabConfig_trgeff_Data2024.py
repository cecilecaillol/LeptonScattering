from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_TRGEFF2024'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_trgeff_2024data_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = ('https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions24/Cert_Collisions2024_378981_386951_Golden.json')
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/TRGEFF2024/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'JetMET0_2024C':  "/JetMET0/Run2024C-MINIv6NANOv15-v1/MINIAOD",
    'JetMET0_2024D':  "/JetMET0/Run2024D-MINIv6NANOv15-v1/MINIAOD",
    'JetMET0_2024E':  "/JetMET0/Run2024E-MINIv6NANOv15-v1/MINIAOD",
    'JetMET0_2024F':  "/JetMET0/Run2024F-MINIv6NANOv15-v2/MINIAOD",
    'JetMET0_2024G':  "/JetMET0/Run2024G-MINIv6NANOv15-v2/MINIAOD",
    'JetMET0_2024H':  "/JetMET0/Run2024H-MINIv6NANOv15-v2/MINIAOD",
    'JetMET0_2024I':  "/JetMET0/Run2024I-MINIv6NANOv15-v2/MINIAOD",
    'JetMET1_2024C':  "/JetMET1/Run2024C-MINIv6NANOv15-v1/MINIAOD",
    'JetMET1_2024D':  "/JetMET1/Run2024D-MINIv6NANOv15-v1/MINIAOD",
    'JetMET1_2024E':  "/JetMET1/Run2024E-MINIv6NANOv15-v1/MINIAOD",
    'JetMET1_2024F':  "/JetMET1/Run2024F-MINIv6NANOv15-v2/MINIAOD",
    'JetMET1_2024G':  "/JetMET1/Run2024G-MINIv6NANOv15-v2/MINIAOD",
    'JetMET1_2024H':  "/JetMET1/Run2024H-MINIv6NANOv15-v2/MINIAOD",
    'JetMET1_2024I':  "/JetMET1/Run2024I-MINIv6NANOv15-v1/MINIAOD",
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

