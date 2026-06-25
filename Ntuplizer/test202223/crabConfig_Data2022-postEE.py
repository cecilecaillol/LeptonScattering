from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_SSMM2022-postEE'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_ssmm_2022-postEEdata_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = ('https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions22/Cert_Collisions2022_355100_362760_Golden.json')
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/SSMM2022-postEE/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'Muon_2022E':  "/Muon/Run2022E-22Sep2023-v1/MINIAOD",
    'Muon_2022F':  "/Muon/Run2022F-22Sep2023-v2/MINIAOD",
    'Muon_2022G':  "/Muon/Run2022G-22Sep2023-v1/MINIAOD",
    #'MuonEG_2022E':  "/MuonEG/Run2022E-22Sep2023-v1/MINIAOD",
    #'MuonEG_2025F':  "/MuonEG/Run2022F-22Sep2023-v1/MINIAOD",
    #'MuonEG_2025G':  "/MuonEG/Run2022G-22Sep2023-v1/MINIAOD",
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

