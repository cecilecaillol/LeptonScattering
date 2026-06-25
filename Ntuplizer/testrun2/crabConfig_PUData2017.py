from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_PU2017'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_pu_2017data_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = ('https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions17/13TeV/Legacy_2017/Cert_294927-306462_13TeV_UL2017_Collisions17_GoldenJSON.txt')
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/PU2017/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'SingleMuon_2017B': "/SingleMuon/Run2017B-UL2017_MiniAODv2_GT36-v2/MINIAOD",
    'SingleMuon_2017C': "/SingleMuon/Run2017C-UL2017_MiniAODv2_GT36-v2/MINIAOD",
    'SingleMuon_2017D': "/SingleMuon/Run2017D-UL2017_MiniAODv2_GT36-v2/MINIAOD",
    'SingleMuon_2017E': "/SingleMuon/Run2017E-UL2017_MiniAODv2_GT36-v2/MINIAOD",
    'SingleMuon_2017F': "/SingleMuon/Run2017F-UL2017_MiniAODv2_GT36-v2/MINIAOD"

}

# =====================
# Submission loop
# =====================
for requestName, dataset in datasets.items():
    config.General.requestName = requestName
    config.Data.inputDataset = dataset

    try:
        print("Submitting")
        crabCommand('submit', config=config)

    except (HTTPException, ClientException) as e:
        print("Failed submitting")

