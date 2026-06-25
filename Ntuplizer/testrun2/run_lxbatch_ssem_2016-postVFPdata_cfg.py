import FWCore.ParameterSet.Config as cms

process = cms.Process("Demo")

process.load("FWCore.MessageService.MessageLogger_cfi")
process.maxEvents = cms.untracked.PSet( input = cms.untracked.int32(-1) )
process.MessageLogger.cerr.FwkReport.reportEvery = cms.untracked.int32(1000000)

process.load('Configuration.StandardSequences.GeometryRecoDB_cff')
process.load("Configuration.StandardSequences.MagneticField_AutoFromDBCurrent_cff")
process.load("Configuration.StandardSequences.FrontierConditions_GlobalTag_condDBv2_cff")
from Configuration.AlCa.GlobalTag_condDBv2 import GlobalTag
process.GlobalTag = GlobalTag(process.GlobalTag, '106X_dataRun2_v35', '')

import sys

# Default values
inputFile  = ""
outputDir  = "output"
jsonFile   = ""

# Parse arguments of the form key=value
for arg in sys.argv:
    if arg.startswith("inputFile="):
        inputFile = arg.replace("inputFile=", "")
    if arg.startswith("outputDir="):
        outputDir = arg.replace("outputDir=", "")
    if arg.startswith("jsonFile="):
        jsonFile = arg.replace("jsonFile=", "")

process.source = cms.Source(
    "PoolSource",
    fileNames = cms.untracked.vstring(inputFile)
)

if jsonFile:
    import FWCore.PythonUtilities.LumiList as LumiList
    process.source.lumisToProcess = LumiList.LumiList(
        filename=jsonFile
    ).getVLuminosityBlockRange()


process.load( "PhysicsTools.PatAlgos.producersLayer1.patCandidates_cff" )
process.load( "PhysicsTools.PatAlgos.selectionLayer1.selectedPatCandidates_cff" )

from RecoEgamma.EgammaTools.EgammaPostRecoTools import setupEgammaPostRecoSeq
setupEgammaPostRecoSeq(process,
                       runEnergyCorrections=True,
                       eleIDModules=['RecoEgamma.ElectronIdentification.Identification.cutBasedElectronID_Fall17_94X_V2_cff',
                                     'RecoEgamma.ElectronIdentification.Identification.mvaElectronID_Fall17_iso_V2_cff',
                                     'RecoEgamma.ElectronIdentification.Identification.mvaElectronID_Fall17_noIso_V2_cff'],
                       phoIDModules=[],
                       era='2016postVFP-UL')

process.demo = cms.EDAnalyzer("SSEMAnlzr",
    MC = cms.bool(False), #False
    year = cms.int32(2016),
    vertices = cms.InputTag("offlineSlimmedPrimaryVertices"),
    muons = cms.InputTag("slimmedMuons"),
    mcmapmuons = cms.InputTag("muonsMCMatchForTable"),
    electrons = cms.InputTag("slimmedElectrons"),
    mcmapelectrons = cms.InputTag("electronsMCMatchForTable"),
    pfCands = cms.InputTag("packedPFCandidates"),
    packedgens = cms.InputTag("packedGenParticles"),
    pruned = cms.InputTag("prunedGenParticles"),
    beamSpotHandle = cms.InputTag("offlineBeamSpot"),
    triggerBitsH = cms.InputTag("TriggerResults", "", "HLT"),
    metfilterBitsH = cms.InputTag("TriggerResults", "", "PAT"),
    triggerObjectsH = cms.InputTag("slimmedPatTrigger"),
    generatorLabel       = cms.InputTag("generator"),
    pileupInfo=cms.InputTag('slimmedAddPileupInfo'),
    mets = cms.InputTag("slimmedMETsPuppi"),
    lheInfo = cms.VInputTag(cms.InputTag("externalLHEProducer"), cms.InputTag("source")),
    prefiring = cms.InputTag("prefiringweight:nonPrefiringProb"),
    prefiringup = cms.InputTag("prefiringweight:nonPrefiringProbUp"),
    prefiringdown = cms.InputTag("prefiringweight:nonPrefiringProbDown")
)

process.TFileService = cms.Service(
    "TFileService",
    fileName = cms.string(outputDir + "/ntuple.root")
)

process.p = cms.Path(process.egammaPostRecoSeq+process.demo)
