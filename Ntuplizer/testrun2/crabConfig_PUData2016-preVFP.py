from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_PU2016-preVFP'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_pu_2016-preVFPdata_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.lumiMask = ('https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions16/13TeV/Legacy_2016/Cert_271036-284044_13TeV_Legacy2016_Collisions16_JSON.txt')
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/PU2016-preVFP/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'SingleMuon_2016Bv2': "/SingleMuon/Run2016B-ver2_HIPM_UL2016_MiniAODv2-v2/MINIAOD",
    'SingleMuon_2016C': "/SingleMuon/Run2016C-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
    'SingleMuon_2016D': "/SingleMuon/Run2016D-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
    'SingleMuon_2016E': "/SingleMuon/Run2016E-HIPM_UL2016_MiniAODv2-v2/MINIAOD",
    'SingleMuon_2016F': "/SingleMuon/Run2016F-HIPM_UL2016_MiniAODv2-v2/MINIAOD"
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

