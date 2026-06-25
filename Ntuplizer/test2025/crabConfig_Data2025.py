from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_SSEM2025'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_ssem_2025data_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = (
    'https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions25/Cert_Collisions2025_391658_398860_Golden.json'
)
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/SSEM2025_real/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'Muon0_2025Cv1':  "/Muon0/Run2025C-PromptReco-v1/MINIAOD",
    'Muon0_2025Cv2':  "/Muon0/Run2025C-PromptReco-v2/MINIAOD",
    'Muon0_2025D':  "/Muon0/Run2025D-PromptReco-v1/MINIAOD",
    'Muon0_2025E':  "/Muon0/Run2025E-PromptReco-v1/MINIAOD",
    'Muon0_2025Fv1':  "/Muon0/Run2025F-PromptReco-v1/MINIAOD",
    'Muon0_2025Fv2':  "/Muon0/Run2025F-PromptReco-v2/MINIAOD",
    'Muon0_2025G':  "/Muon0/Run2025G-PromptReco-v1/MINIAOD",

    'Muon1_2025Cv1':  "/Muon1/Run2025C-PromptReco-v1/MINIAOD",
    'Muon1_2025Cv2':  "/Muon1/Run2025C-PromptReco-v2/MINIAOD",
    'Muon1_2025D':  "/Muon1/Run2025D-PromptReco-v1/MINIAOD",
    'Muon1_2025E':  "/Muon1/Run2025E-PromptReco-v1/MINIAOD",
    'Muon1_2025Fv1':  "/Muon1/Run2025F-PromptReco-v1/MINIAOD",
    'Muon1_2025Fv2':  "/Muon1/Run2025F-PromptReco-v2/MINIAOD",
    'Muon1_2025G':  "/Muon1/Run2025G-PromptReco-v1/MINIAOD",

    'MuonEG_2025Cv1':  "/MuonEG/Run2025C-PromptReco-v1/MINIAOD",
    'MuonEG_2025Cv2':  "/MuonEG/Run2025C-PromptReco-v2/MINIAOD",
    'MuonEG_2025D':  "/MuonEG/Run2025D-PromptReco-v1/MINIAOD",
    'MuonEG_2025E':  "/MuonEG/Run2025E-PromptReco-v1/MINIAOD",
    'MuonEG_2025Fv1':  "/MuonEG/Run2025F-PromptReco-v1/MINIAOD",
    'MuonEG_2025Fv2':  "/MuonEG/Run2025F-PromptReco-v2/MINIAOD",
    'MuonEG_2025G':  "/MuonEG/Run2025G-PromptReco-v1/MINIAOD"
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

