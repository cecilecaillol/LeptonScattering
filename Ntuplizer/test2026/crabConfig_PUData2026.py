from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_PU2026'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_pu_2026data_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = (
    'https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions26/Cert_Collisions2026_401624_403937_golden.json'
)
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/PU2026/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'Muon0_2026B':  "/Muon0/Run2026B-PromptReco-v1/MINIAOD",
    'Muon0_2026D':  "/Muon0/Run2026D-PromptReco-v1/MINIAOD",
    'Muon1_2026B':  "/Muon1/Run2026B-PromptReco-v1/MINIAOD",
    'Muon1_2026D':  "/Muon1/Run2026D-PromptReco-v1/MINIAOD",
    'Muon2_2026B':  "/Muon2/Run2026B-PromptReco-v1/MINIAOD",
    'Muon2_2026D':  "/Muon2/Run2026D-PromptReco-v1/MINIAOD",
    'Muon3_2026B':  "/Muon3/Run2026B-PromptReco-v1/MINIAOD",
    'Muon3_2026D':  "/Muon3/Run2026D-PromptReco-v1/MINIAOD"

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

