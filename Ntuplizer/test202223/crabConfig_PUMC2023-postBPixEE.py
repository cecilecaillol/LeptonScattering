from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand
from CRABClient.ClientExceptions import ClientException
from http.client import HTTPException

config = config()

# =====================
# General configuration
# =====================
config.General.workArea = 'crab_projects_PU2023-postBPix'
config.General.transferOutputs = True
config.General.transferLogs = False

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = 'run_pu_2023-postBPixmc_cfg.py'
config.JobType.allowUndistributedCMSSW = True

config.Data.inputDBS = "global"
config.Data.splitting = 'Automatic'
config.Data.outLFNDirBase = (
    '/store/group/cmst3/user/ccaillol/LeptonScattering/PU2023-postBPix/'
)
config.Data.publication = False

config.Site.storageSite = 'T2_CH_CERN'

# =====================
# Datasets to submit
# =====================
datasets = {
        'DYTo2L' : '/DYto2L-2Jets_MLL-50_2J_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/Run3Summer23BPixMiniAODv4-130X_mcRun3_2023_realistic_postBPix_v2-v5/MINIAODSIM'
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

