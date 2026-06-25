from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_PU2018'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_pu_2018data_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = ('https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions18/13TeV/Legacy_2018/Cert_314472-325175_13TeV_Legacy2018_Collisions18_JSON.txt')
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/PU2018/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'SingleMuon_2018A': "/SingleMuon/Run2018A-UL2018_MiniAODv2_GT36-v2/MINIAOD",
    'SingleMuon_2018B': "/SingleMuon/Run2018B-UL2018_MiniAODv2_GT36-v2/MINIAOD",
    'SingleMuon_2018C': "/SingleMuon/Run2018C-UL2018_MiniAODv2_GT36-v3/MINIAOD",
    'SingleMuon_2018D': "/SingleMuon/Run2018D-UL2018_MiniAODv2_GT36-v2/MINIAOD"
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

