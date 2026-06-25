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
config.JobType.psetName = 'run_pu_2016-preVFPmc_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/PU2016-preVFP/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
    'DYTo2L':  "/DYJetsToLL_M-50_TuneCP5_13TeV-madgraphMLM-pythia8/RunIISummer20UL16MiniAODAPVv2-106X_mcRun2_asymptotic_preVFP_v11-v1/MINIAODSIM",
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

