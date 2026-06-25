import FWCore.ParameterSet.Config as cms

process = cms.Process("Demo")

process.load("FWCore.MessageService.MessageLogger_cfi")
process.maxEvents = cms.untracked.PSet( input = cms.untracked.int32(-1) )
process.MessageLogger.cerr.FwkReport.reportEvery = cms.untracked.int32(100)

process.load('Configuration.StandardSequences.GeometryRecoDB_cff')
process.load("Configuration.StandardSequences.MagneticField_AutoFromDBCurrent_cff")
process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_cff')
from Configuration.AlCa.GlobalTag import GlobalTag
process.GlobalTag = GlobalTag(process.GlobalTag, '150X_mcRun3_2024_realistic_v2', '')

process.source = cms.Source("PoolSource",
    fileNames = cms.untracked.vstring(
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_48.root'

       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_1.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_10.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_101.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_102.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_103.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_104.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_105.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_106.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_107.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_108.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_109.root',
       '/store/user/wangjian/mmmm_el_pt13/RunIII2024Summer24MiniAODv6_3/260304_125806/0000/GEN-RunIII2024Summer24MiniAODv6-00553_100.root',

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
       #
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_101.root',
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_102.root',
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_103.root',
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_104.root',
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_105.root',
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_106.root',
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_107.root',
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_108.root',
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_109.root',
       #'/store/user/wangjian/epmp_el_pt13/RunIII2024Summer24MiniAODv6_2/260423_192343/0000/GEN-RunIII2024Summer24MiniAODv6-00553_110.root',
       #
       #'/store/user/wangjian/epmp_sda_pt13/RunIII2024Summer24MiniAODv6/260423_192727/0000/GEN-RunIII2024Summer24MiniAODv6-00553_100.root',
       #'/store/user/wangjian/epmp_sda_pt13/RunIII2024Summer24MiniAODv6/260423_192727/0000/GEN-RunIII2024Summer24MiniAODv6-00553_101.root',
       #'/store/user/wangjian/epmp_sda_pt13/RunIII2024Summer24MiniAODv6/260423_192727/0000/GEN-RunIII2024Summer24MiniAODv6-00553_102.root',
       #'/store/user/wangjian/epmp_sda_pt13/RunIII2024Summer24MiniAODv6/260423_192727/0000/GEN-RunIII2024Summer24MiniAODv6-00553_103.root',
       #'/store/user/wangjian/epmp_sda_pt13/RunIII2024Summer24MiniAODv6/260423_192727/0000/GEN-RunIII2024Summer24MiniAODv6-00553_104.root',
       #'/store/user/wangjian/epmp_sda_pt13/RunIII2024Summer24MiniAODv6/260423_192727/0000/GEN-RunIII2024Summer24MiniAODv6-00553_105.root',
       #'/store/user/wangjian/epmp_sda_pt13/RunIII2024Summer24MiniAODv6/260423_192727/0000/GEN-RunIII2024Summer24MiniAODv6-00553_106.root',
       #'/store/user/wangjian/epmp_sda_pt13/RunIII2024Summer24MiniAODv6/260423_192727/0000/GEN-RunIII2024Summer24MiniAODv6-00553_107.root',
       #'/store/user/wangjian/epmp_sda_pt13/RunIII2024Summer24MiniAODv6/260423_192727/0000/GEN-RunIII2024Summer24MiniAODv6-00553_108.root',
       #'/store/user/wangjian/epmp_sda_pt13/RunIII2024Summer24MiniAODv6/260423_192727/0000/GEN-RunIII2024Summer24MiniAODv6-00553_109.root',
    ),
    duplicateCheckMode = cms.untracked.string('noDuplicateCheck')

)

process.load( "PhysicsTools.PatAlgos.producersLayer1.patCandidates_cff" )
process.load( "PhysicsTools.PatAlgos.selectionLayer1.selectedPatCandidates_cff" )

#from EgammaUser.EgammaPostRecoTools.EgammaPostRecoTools import setupEgammaPostRecoSeq

#setupEgammaPostRecoSeq(process,era='2018-UL',
#                                     eleIDModules=['RecoEgamma.ElectronIdentification.Identification.cutBasedElectronID_Fall17_94X_V2_cff',
#                                     'RecoEgamma.ElectronIdentification.Identification.heepElectronID_HEEPV70_cff',
#                                     'RecoEgamma.ElectronIdentification.Identification.mvaElectronID_Fall17_iso_V2_cff',
#                                     'RecoEgamma.ElectronIdentification.Identification.mvaElectronID_Fall17_noIso_V2_cff'],
#                                     phoIDModules=['RecoEgamma.PhotonIdentification.Identification.mvaPhotonID_Fall17_94X_V2_cff',
#                                     'RecoEgamma.PhotonIdentification.Identification.cutBasedPhotonID_Fall17_94X_V2_cff']
#)  

process.demo = cms.EDAnalyzer("GenAnlzr",
    MC = cms.bool(True), 
    pruned = cms.InputTag("prunedGenParticles"),
)

process.TFileService = cms.Service("TFileService",
    fileName = cms.string('tree_gen.root'))

process.p = cms.Path(process.demo)
