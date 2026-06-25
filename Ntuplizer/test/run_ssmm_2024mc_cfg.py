import FWCore.ParameterSet.Config as cms

process = cms.Process("Demo")

process.load("FWCore.MessageService.MessageLogger_cfi")
process.maxEvents = cms.untracked.PSet( input = cms.untracked.int32(100) )
process.MessageLogger.cerr.FwkReport.reportEvery = cms.untracked.int32(100)

process.load('Configuration.StandardSequences.GeometryRecoDB_cff')
process.load("Configuration.StandardSequences.MagneticField_AutoFromDBCurrent_cff")
process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_cff')
from Configuration.AlCa.GlobalTag import GlobalTag
#process.GlobalTag = GlobalTag(process.GlobalTag, '102X_upgrade2018_realistic_v18')
process.GlobalTag = GlobalTag(process.GlobalTag, '150X_mcRun3_2024_realistic_v2', '')

process.source = cms.Source("PoolSource",
    fileNames = cms.untracked.vstring(

         '/store/mc/RunIII2024Summer24MiniAODv6/WZto3LNu-1Jets-4FS_TuneCP5_13p6TeV_amcatnloFXFX-pythia8/MINIAODSIM/150X_mcRun3_2024_realistic_v2-v2/120000/0198420d-3820-4739-966a-446fdc987a3a.root'

         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_1.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_10.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_100.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_101.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_102.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_103.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_104.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_105.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_106.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_107.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_108.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_109.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_110.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_111.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_112.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_113.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_114.root',
         #'/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_115.root'

         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_1.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_10.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_11.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_12.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_13.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_14.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_15.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_16.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_17.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_18.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_19.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_2.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_20.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_21.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_22.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_23.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_24.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_25.root',
         #'/store/user/wangjian/mmmm_dd_pt13/RunIII2024Summer24MiniAODv6/260306_104932/0000/GEN-RunIII2024Summer24MiniAODv6-00553_26.root'

         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_1.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_10.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_11.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_12.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_13.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_14.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_15.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_16.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_17.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_18.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_19.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_2.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_20.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_21.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_22.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_23.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_24.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_25.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_26.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_27.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_28.root',
         #'/store/user/wangjian/mmmm_sda_pt13/RunIII2024Summer24MiniAODv6/260307_193840/0000/GEN-RunIII2024Summer24MiniAODv6-00553_29.root'
    ),
    duplicateCheckMode = cms.untracked.string('noDuplicateCheck')

)

process.load( "PhysicsTools.PatAlgos.producersLayer1.patCandidates_cff" )
process.load( "PhysicsTools.PatAlgos.selectionLayer1.selectedPatCandidates_cff" )
process.load("SimGeneral.HepPDTESSource.pythiapdt_cfi")

#from RecoEgamma.EgammaTools.EgammaPostRecoTools import setupEgammaPostRecoSeq
#setupEgammaPostRecoSeq(process,
#                       runEnergyCorrections=True,
#                       eleIDModules=['RecoEgamma.ElectronIdentification.Identification.cutBasedElectronID_Fall17_94X_V2_cff',
#                                     'RecoEgamma.ElectronIdentification.Identification.mvaElectronID_Fall17_iso_V2_cff',
#                                     'RecoEgamma.ElectronIdentification.Identification.mvaElectronID_Fall17_noIso_V2_cff'],
#                       phoIDModules=[],
#                       era='2018-UL')     

process.finalGenParticles = cms.EDProducer("GenParticlePruner",
    src = cms.InputTag("prunedGenParticles"),
    select = cms.vstring(
	"drop *",
        "keep++ abs(pdgId) == 15 & (pt > 15 ||  isPromptDecayed() )",#  keep full tau decay chain for some taus
	#"drop status==1 & pt < 1", #drop soft stable particle in tau decay
        "keep+ abs(pdgId) == 15 ",  #  keep first gen decay product for all tau
        "+keep pdgId == 22 && status == 1 && (pt > 10 || isPromptFinalState())", # keep gamma above 10 GeV (or all prompt) and its first parent
	"+keep abs(pdgId) == 11 || abs(pdgId) == 13 || abs(pdgId) == 15", #keep leptons, with at most one mother back in the history
	"drop abs(pdgId)= 2212 && abs(pz) > 1000", #drop LHC protons accidentally added by previous keeps
        "keep (400 < abs(pdgId) < 600) || (4000 < abs(pdgId) < 6000)", #keep all B and C hadrons
        "keep abs(pdgId) == 12 || abs(pdgId) == 14 || abs(pdgId) == 16",   # keep neutrinos
	"keep status == 3 || (status > 20 && status < 30)", #keep matrix element summary
        "keep isHardProcess() ||  fromHardProcessDecayed()  || fromHardProcessFinalState() || (statusFlags().fromHardProcess() && statusFlags().isLastCopy())",  #keep event summary based on status flags
	"keep  (status > 70 && status < 80 && pt > 15) ", # keep high pt partons right before hadronization
        "keep abs(pdgId) == 23 || abs(pdgId) == 24 || abs(pdgId) == 25 || abs(pdgId) == 37 ",   # keep VIP(articles)s
        #"keep abs(pdgId) == 310 && abs(eta) < 2.5 && pt > 1 ",                                                     # keep K0
        "keep (1000001 <= abs(pdgId) <= 1000039 ) || ( 2000001 <= abs(pdgId) <= 2000015)", #keep SUSY fiction particles
 		
   )
)

process.electronsMCMatchForTable = cms.EDProducer("MCMatcher",  # cut on deltaR, deltaPt/Pt; pick best by deltaR
    src         = cms.InputTag("slimmedElectrons"),                 # final reco collection
    matched     = cms.InputTag("finalGenParticles"), # final mc-truth particle collection
    mcPdgId     = cms.vint32(11,22),                 # one or more PDG ID (11 = el, 22 = pho); absolute values (see below)
    checkCharge = cms.bool(False),              # True = require RECO and MC objects to have the same charge
    mcStatus    = cms.vint32(1),                # PYTHIA status code (1 = stable, 2 = shower, 3 = hard scattering)
    maxDeltaR   = cms.double(0.3),              # Minimum deltaR for the match
    maxDPtRel   = cms.double(0.5),              # Minimum deltaPt/Pt for the match
    resolveAmbiguities    = cms.bool(True),     # Forbid two RECO objects to match to the same GEN object
    resolveByMatchQuality = cms.bool(True),    # False = just match input in order; True = pick lowest deltaR pair first
)

process.muonsMCMatchForTable = cms.EDProducer("MCMatcher",       # cut on deltaR, deltaPt/Pt; pick best by deltaR
    src         = cms.InputTag("slimmedMuons"),                         # final reco collection
    matched     = cms.InputTag("finalGenParticles"),     # final mc-truth particle collection
    mcPdgId     = cms.vint32(13),               # one or more PDG ID (13 = mu); absolute values (see below)
    checkCharge = cms.bool(False),              # True = require RECO and MC objects to have the same charge
    mcStatus    = cms.vint32(1),                # PYTHIA status code (1 = stable, 2 = shower, 3 = hard scattering)
    maxDeltaR   = cms.double(0.3),              # Minimum deltaR for the match
    maxDPtRel   = cms.double(0.5),              # Minimum deltaPt/Pt for the match
    resolveAmbiguities    = cms.bool(True),     # Forbid two RECO objects to match to the same GEN object
    resolveByMatchQuality = cms.bool(True),    # False = just match input in order; True = pick lowest deltaR pair first
)

process.demo = cms.EDAnalyzer("SSMMAnlzr",
    MC = cms.bool(True), 
    year = cms.int32(2024),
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
    generatorLabel       = cms.InputTag("generator"),
    pileupInfo=cms.InputTag('slimmedAddPileupInfo'),
    mets = cms.InputTag("slimmedMETsPuppi"),
    lheInfo = cms.VInputTag(cms.InputTag("externalLHEProducer"), cms.InputTag("source"))
)

process.TFileService = cms.Service("TFileService",
    fileName = cms.string('tree_ssmm.root'))

#process.p = cms.Path(process.egammaPostRecoSeq+process.finalGenParticles+process.electronsMCMatchForTable+process.muonsMCMatchForTable+process.demo)
process.p = cms.Path(process.finalGenParticles+process.electronsMCMatchForTable+process.muonsMCMatchForTable+process.demo)
