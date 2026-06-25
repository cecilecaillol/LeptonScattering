from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_SSMM2023-preBPix'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_ssmm_2023-preBPixdata_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = ('https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions23/Cert_Collisions2023_366442_370790_Golden.json')
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/SSMM2023-preBPix/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'Muon0_2023Cv1':  "/Muon0/Run2023C-22Sep2023_v1-v1/MINIAOD",
    'Muon0_2023Cv2':  "/Muon0/Run2023C-22Sep2023_v2-v1/MINIAOD",
    'Muon0_2023Cv3':  "/Muon0/Run2023C-22Sep2023_v3-v1/MINIAOD",
    'Muon0_2023Cv4':  "/Muon0/Run2023C-22Sep2023_v4-v1/MINIAOD",
    'Muon1_2023Cv1':  "/Muon1/Run2023C-22Sep2023_v1-v1/MINIAOD",
    'Muon1_2023Cv2':  "/Muon1/Run2023C-22Sep2023_v2-v1/MINIAOD",
    'Muon1_2023Cv3':  "/Muon1/Run2023C-22Sep2023_v3-v1/MINIAOD",
    'Muon1_2023Cv4':  "/Muon1/Run2023C-22Sep2023_v4-v2/MINIAOD",
    #'MuonEG_2023Cv1':  "/MuonEG/Run2023C-22Sep2023_v1-v1/MINIAOD",
    #'MuonEG_2023Cv2':  "/MuonEG/Run2023C-22Sep2023_v2-v1/MINIAOD",
    #'MuonEG_2023Cv3':  "/MuonEG/Run2023C-22Sep2023_v3-v1/MINIAOD",
    #'MuonEG_2023Cv4':  "/MuonEG/Run2023C-22Sep2023_v4-v1/MINIAOD"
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

