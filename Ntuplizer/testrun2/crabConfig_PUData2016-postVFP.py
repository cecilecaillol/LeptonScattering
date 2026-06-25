from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_PU2016-postVFP'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_pu_2016-postVFPdata_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = ('https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions16/13TeV/Legacy_2016/Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt')
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/PU2016-postVFP/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'SingleMuon_2016F': "/SingleMuon/Run2016F-UL2016_MiniAODv2-v2/MINIAOD",
    'SingleMuon_2016G': "/SingleMuon/Run2016G-UL2016_MiniAODv2-v2/MINIAOD",
    'SingleMuon_2016H': "/SingleMuon/Run2016H-UL2016_MiniAODv2-v2/MINIAOD"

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

