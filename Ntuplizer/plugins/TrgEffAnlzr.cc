// system include files
#include <memory>

// user include files
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/one/EDAnalyzer.h"

#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"

#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "FWCore/Utilities/interface/InputTag.h"
#include "FWCore/Utilities/interface/transform.h"

#include "DataFormats/VertexReco/interface/Vertex.h"
#include "DataFormats/VertexReco/interface/VertexFwd.h"
#include "DataFormats/BeamSpot/interface/BeamSpot.h"
#include "DataFormats/PatCandidates/interface/Muon.h"
#include "DataFormats/PatCandidates/interface/Electron.h"
#include "DataFormats/PatCandidates/interface/MET.h"
#include "DataFormats/PatCandidates/interface/PackedCandidate.h"
#include "DataFormats/PatCandidates/interface/PackedGenParticle.h"
#include "DataFormats/HepMCCandidate/interface/GenParticle.h"
#include "DataFormats/Candidate/interface/Candidate.h"
#include "SimDataFormats/GeneratorProducts/interface/LHEEventProduct.h"
#include "SimDataFormats/GeneratorProducts/interface/LHERunInfoProduct.h"

#include "FWCore/Common/interface/TriggerNames.h"
#include "DataFormats/Common/interface/TriggerResults.h"

#include "FWCore/ServiceRegistry/interface/Service.h"
#include "CommonTools/UtilAlgos/interface/TFileService.h"

#include "DataFormats/Math/interface/deltaPhi.h"
#include "DataFormats/Math/interface/deltaR.h"

#include "SimDataFormats/GeneratorProducts/interface/GenEventInfoProduct.h"
#include "SimDataFormats/PileupSummaryInfo/interface/PileupSummaryInfo.h"

#include "TLorentzVector.h"
#include "TRandom.h"
#include <TTree.h>

using namespace edm;
using namespace reco;
using namespace std;

#include <vector>
#include <unordered_map>
#include <iostream>
#include <regex>


class TrgEffAnlzr : public edm::one::EDAnalyzer<edm::one::SharedResources>  {
   public:
      explicit TrgEffAnlzr(const edm::ParameterSet&);
      ~TrgEffAnlzr();

      static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);
      static int associatedPVIndex(const pat::PackedCandidate& p, const std::vector<reco::Vertex>& vertices);

   private:
      virtual void beginJob() override;
      virtual void analyze(const edm::Event&, const edm::EventSetup&) override;
      virtual void endJob() override;

      // ----------member data ---------------------------
      EDGetTokenT<VertexCollection> vtxToken_;
      EDGetTokenT<pat::MuonCollection> muonToken_;
      EDGetTokenT<edm::Association<reco::GenParticleCollection>> mcmapmuonToken_;
      EDGetTokenT<reco::CandidateView> candmuonToken_;
      EDGetTokenT<pat::ElectronCollection> electronToken_;
      EDGetTokenT<edm::Association<reco::GenParticleCollection>> mcmapelectronToken_;
      EDGetTokenT<reco::CandidateView> candelectronToken_;
      EDGetTokenT<pat::PackedCandidateCollection> pfToken_;
      EDGetTokenT<edm::View<pat::PackedGenParticle>> packedgenToken_;
      EDGetTokenT<GenParticleCollection> prunedGenToken_;
      EDGetTokenT<TriggerResults> triggerToken_;
      EDGetTokenT<TriggerResults> metfilterToken_;
      EDGetTokenT<BeamSpot> bsToken_;
      EDGetTokenT<GenEventInfoProduct> generatorLabel_;
      EDGetTokenT<std::vector<PileupSummaryInfo>> pileupSummaryToken_;
      EDGetTokenT<std::vector<pat::MET>> metToken_;
      std::vector<edm::InputTag> lheLabel_;
      std::vector<edm::EDGetTokenT<LHEEventProduct>> lheTag_;

      TTree *tr;
      TH1F *h_step;

      bool MC_;
      int year_;
      size_t n_mu, n_el, n_pv, pv_ntrk2, pv_ntrk3, pv_nmu,
             ntrkfit5_HS, ntrkfit5_PU, ntrkfit5_all, 
             ntrkfit4_HS, ntrkfit4_PU, ntrkfit4_all; 
      size_t hlt_mu23_el12, hlt_mu23_el12_DZ, hlt_mu12_el23_DZ, hlt_mu8_el23, hlt_mu8_el23_DZ, hlt_isomu24, hlt_mu50, hlt_isotkmu24, hlt_isomu27, hlt_mu17_mu8, hlt_mu17_mu8_DZ, hlt_mu17_tkmu8, hlt_mu17_tkmu8_DZ, hlt_tkmu17_tkmu8, hlt_tkmu17_tkmu8_DZ, hlt_mu17_mu8_DZ_mass3p8, hlt_mu17_mu8_DZ_mass8, hlt_tm_12_10_5 = 0;

      int el_conversionveto[5], el_losthits[5], mu_trigger8[5], mu_trigger23[5], mu_triggerIsoMu24[5], mu_frompv[5], mu_charge[5], mu_tight[5],el_charge[5], el_frompv[5], el_trigger[5], el_chargeconsistent[5];
      int el_MVAIDisoWP80[5],el_MVAIDisoWP90[5], mu_pfiso[5], el_genPart[5], mu_genPart[5], mu_pv[5], el_pv[5], mu_associationQuality[5], el_associationQuality[5];
      double mu_pt[5], mu_eta[5], mu_phi[5], mu_dxy[5], mu_dz[5], mu_rawiso[5], mu_sip2d[5], mu_sip2dPV[5], mu_dbbs2d[5], 
             el_pt[5], el_eta[5], el_sceta[5], el_phi[5], el_dxy[5], el_dz[5], el_sip2d[5], el_sip2dPV[5], el_dbbs2d[5], el_eInvMinusPInv[5], el_sieie[5], el_hoe[5],
	     pv_d0, pv_dz, pv_ndof, pv_chi2,
         pt_2mu, pt_3mu_s, pt_3mu_v, mass_2mu, dphi_2mu, pv_charge, pt_vector, pt_scalar; 
      float genWeight=1.0;
      float gentop_pt, genantitop_pt, gentop_eta, genantitop_eta, gentop_phi, genantitop_phi;
      float Pileup_trueNumInteractions = -1;
      int Pileup_puNumInteractions = -1;
      float PuppiMET_pt, PuppiMET_phi;

};

TrgEffAnlzr::TrgEffAnlzr(const edm::ParameterSet& iConfig)
 :
    vtxToken_(consumes<VertexCollection>(iConfig.getParameter<InputTag>("vertices"))),
    muonToken_(consumes<pat::MuonCollection>(iConfig.getParameter<edm::InputTag>("muons"))),
    mcmapmuonToken_(consumes<edm::Association<reco::GenParticleCollection>>(iConfig.getParameter<edm::InputTag>("mcmapmuons"))),
    candmuonToken_(consumes<reco::CandidateView>(iConfig.getParameter<edm::InputTag>("muons"))),
    electronToken_(consumes<pat::ElectronCollection>(iConfig.getParameter<edm::InputTag>("electrons"))),
    mcmapelectronToken_(consumes<edm::Association<reco::GenParticleCollection>>(iConfig.getParameter<edm::InputTag>("mcmapelectrons"))),
    candelectronToken_(consumes<reco::CandidateView>(iConfig.getParameter<edm::InputTag>("electrons"))),
    pfToken_(consumes<pat::PackedCandidateCollection>(iConfig.getParameter<edm::InputTag>("pfCands"))),
    packedgenToken_(consumes<edm::View<pat::PackedGenParticle>>(iConfig.getParameter<edm::InputTag>("packedgens"))),
    prunedGenToken_(consumes<GenParticleCollection>(iConfig.getParameter<InputTag>("pruned"))),
    triggerToken_(consumes<TriggerResults>(iConfig.getParameter<InputTag>("triggerBitsH"))),
    metfilterToken_(consumes<TriggerResults>(iConfig.getParameter<InputTag>("metfilterBitsH"))),
    bsToken_(consumes<BeamSpot>(iConfig.getParameter<InputTag>("beamSpotHandle"))),
    generatorLabel_(consumes<GenEventInfoProduct>(iConfig.getParameter<InputTag>("generatorLabel"))),
    pileupSummaryToken_(consumes<std::vector<PileupSummaryInfo>>(iConfig.getParameter<InputTag>("pileupInfo"))),
    metToken_(consumes<std::vector<pat::MET>>(iConfig.getParameter<InputTag>("mets"))),
    lheLabel_(iConfig.getParameter<std::vector<edm::InputTag>>("lheInfo")),
    lheTag_(edm::vector_transform(lheLabel_,
                                      [this](const edm::InputTag& tag) { return mayConsume<LHEEventProduct>(tag); }))

{

   MC_ = iConfig.getParameter<bool>("MC");
   year_ = iConfig.getParameter<int>("year");

   Service<TFileService> fs;
   h_step = fs->make<TH1F>("step", "", 10, 0, 10);
   tr = fs->make<TTree>("tree_trg", "");
   tr->Branch("n_mu", &n_mu, "n_mu/I");
   tr->Branch("mu_pt", mu_pt, "mu_pt[n_mu]/D");
   tr->Branch("mu_eta", mu_eta, "mu_eta[n_mu]/D");
   tr->Branch("mu_phi", mu_phi, "mu_phi[n_mu]/D");
   tr->Branch("mu_charge", mu_charge, "mu_charge[n_mu]/I");
   tr->Branch("mu_genPart", mu_genPart, "mu_genPart[n_mu]/I");
   tr->Branch("mu_tight", mu_tight, "mu_tight[n_mu]/I");
   tr->Branch("mu_frompv", mu_frompv, "mu_frompv[n_mu]/I");
   tr->Branch("mu_trigger23", mu_trigger23, "mu_trigger23[n_mu]/I");
   tr->Branch("mu_trigger8", mu_trigger8, "mu_trigger8[n_mu]/I");
   tr->Branch("mu_triggerIsoMu24", mu_triggerIsoMu24, "mu_triggerIsoMu24[n_mu]/I");
   tr->Branch("mu_pfiso", mu_pfiso, "mu_pfiso[n_mu]/I");
   tr->Branch("mu_rawiso", mu_rawiso, "mu_rawiso[n_mu]/D");
   tr->Branch("mu_dxy", mu_dxy, "mu_dxy[n_mu]/D");
   tr->Branch("mu_dz", mu_dz, "mu_dz[n_mu]/D");
   tr->Branch("mu_pv", mu_pv, "mu_pv[n_mu]/I");
   tr->Branch("mu_associationQuality", mu_associationQuality, "mu_associationQuality[n_mu]/I");
   tr->Branch("mu_sip2d", mu_sip2d, "mu_sip2d[n_mu]/D");
   tr->Branch("mu_sip2dPV", mu_sip2dPV, "mu_sip2dPV[n_mu]/D");
   tr->Branch("mu_dbbs2d", mu_dbbs2d, "mu_dbbs2d[n_mu]/D");

   tr->Branch("n_el", &n_el, "n_el/I");
   tr->Branch("el_pt", el_pt, "el_pt[n_el]/D");
   tr->Branch("el_dxy", el_dxy, "el_dxy[n_el]/D");
   tr->Branch("el_dz", el_dz, "el_dz[n_el]/D");
   tr->Branch("el_sip2d", el_sip2d, "el_sip2d[n_el]/D");
   tr->Branch("el_sip2dPV", el_sip2dPV, "el_sip2dPV[n_el]/D");
   tr->Branch("el_dbbs2d", el_dbbs2d, "el_dbbs2d[n_el]/D");
   tr->Branch("el_eta", el_eta, "el_eta[n_el]/D");
   tr->Branch("el_sceta", el_sceta, "el_sceta[n_el]/D");
   tr->Branch("el_phi", el_phi, "el_phi[n_el]/D");
   tr->Branch("el_eInvMinusPInv", el_eInvMinusPInv, "el_eInvMinusPInv[n_el]/D");
   tr->Branch("el_hoe", el_hoe, "el_hoe[n_el]/D");
   tr->Branch("el_sieie", el_sieie, "el_sieie[n_el]/D");
   tr->Branch("el_charge", el_charge, "el_charge[n_el]/I");
   tr->Branch("el_genPart", el_genPart, "el_genPart[n_el]/I");
   tr->Branch("el_frompv", el_frompv, "el_frompv[n_el]/I");
   tr->Branch("el_pv", el_pv, "el_pv[n_el]/I");
   tr->Branch("el_associationQuality", el_associationQuality, "el_associationQuality[n_el]/I");
   tr->Branch("el_trigger", el_trigger, "el_trigger[n_el]/I");
   tr->Branch("el_conversionveto", el_conversionveto, "el_conversionveto[n_el]/I");
   tr->Branch("el_losthits", el_losthits, "el_losthits[n_el]/I");
   tr->Branch("el_MVAIDisoWP80", el_MVAIDisoWP80, "el_MVAIDisoWP80[n_el]/I");
   tr->Branch("el_MVAIDisoWP90", el_MVAIDisoWP90, "el_MVAIDisoWP90[n_el]/I");
   tr->Branch("el_chargeconsistent", el_chargeconsistent, "el_chargeconsistent[n_el]/I");

   tr->Branch("ntrkfit5_HS", &ntrkfit5_HS, "ntrkfit5_HS/I");
   tr->Branch("ntrkfit5_all", &ntrkfit5_all, "ntrkfit5_all/I");
   tr->Branch("ntrkfit5_PU", &ntrkfit5_PU, "ntrkfit5_PU/I");
   tr->Branch("ntrkfit4_HS", &ntrkfit4_HS, "ntrkfit4_HS/I");
   tr->Branch("ntrkfit4_all", &ntrkfit4_all, "ntrkfit4_all/I");
   tr->Branch("ntrkfit4_PU", &ntrkfit4_PU, "ntrkfit4_PU/I");

   tr->Branch("hlt_mu23_el12", &hlt_mu23_el12, "hlt_mu23_el12/I");
   tr->Branch("hlt_mu23_el12_DZ", &hlt_mu23_el12_DZ, "hlt_mu23_el12_DZ/I");
   tr->Branch("hlt_mu12_el23_DZ", &hlt_mu12_el23_DZ, "hlt_mu12_el23_DZ/I");
   tr->Branch("hlt_mu8_el23", &hlt_mu8_el23, "hlt_mu8_el23/I");
   tr->Branch("hlt_mu8_el23_DZ", &hlt_mu8_el23_DZ, "hlt_mu8_el23_DZ/I");
   tr->Branch("hlt_isomu24", &hlt_isomu24, "hlt_isomu24/I");
   tr->Branch("hlt_mu50", &hlt_mu50, "hlt_mu50/I");
   tr->Branch("hlt_isotkmu24", &hlt_isotkmu24, "hlt_isotkmu24/I");
   tr->Branch("hlt_isomu27", &hlt_isomu27, "hlt_isomu27/I");
   tr->Branch("hlt_mu17_mu8", &hlt_mu17_mu8, "hlt_mu17_mu8/I");
   tr->Branch("hlt_mu17_mu8_DZ", &hlt_mu17_mu8_DZ, "hlt_mu17_mu8_DZ/I");
   tr->Branch("hlt_mu17_tkmu8", &hlt_mu17_tkmu8, "hlt_mu17_tkmu8/I");
   tr->Branch("hlt_mu17_tkmu8_DZ", &hlt_mu17_tkmu8_DZ, "hlt_mu17_tkmu8_DZ/I");
   tr->Branch("hlt_tkmu17_tkmu8", &hlt_tkmu17_tkmu8, "hlt_tkmu17_tkmu8/I");
   tr->Branch("hlt_tkmu17_tkmu8_DZ", &hlt_tkmu17_tkmu8_DZ, "hlt_tkmu17_tkmu8_DZ/I");
   tr->Branch("hlt_mu17_mu8_DZ_mass3p8", &hlt_mu17_mu8_DZ_mass3p8, "hlt_mu17_mu8_DZ_mass3p8/I");
   tr->Branch("hlt_mu17_mu8_DZ_mass8", &hlt_mu17_mu8_DZ_mass8, "hlt_mu17_mu8_DZ_mass8/I");
   tr->Branch("hlt_tm_12_10_5", &hlt_tm_12_10_5, "hlt_tm_12_10_5/I");

   tr->Branch("genWeight", &genWeight, "genWeight/F");
   tr->Branch("gentop_pt", &gentop_pt, "gentop_pt/F");
   tr->Branch("genantitop_pt", &genantitop_pt, "genantitop_pt/F");
   tr->Branch("gentop_eta", &gentop_eta, "gentop_eta/F");
   tr->Branch("genantitop_eta", &genantitop_eta, "genantitop_eta/F");
   tr->Branch("gentop_phi", &gentop_phi, "gentop_phi/F");
   tr->Branch("genantitop_phi", &genantitop_phi, "genantitop_phi/F");

   tr->Branch("PuppiMET_pt", &PuppiMET_pt, "PuppiMET_pt/F");
   tr->Branch("PuppiMET_phi", &PuppiMET_phi, "PuppiMET_phi/F");

   tr->Branch("Pileup_trueNumInteractions", &Pileup_trueNumInteractions, "Pileup_trueNumInteractions/F");
   tr->Branch("Pileup_puNumInteractions", &Pileup_puNumInteractions, "Pileup_puNumInteractions/I");

}


TrgEffAnlzr::~TrgEffAnlzr()
{


}

void
TrgEffAnlzr::analyze(const edm::Event& iEvent, const edm::EventSetup& iSetup)
{

    h_step->Fill(0);

    if (MC_){
       Handle<GenEventInfoProduct> genEventInfoHandle;
       iEvent.getByToken(generatorLabel_, genEventInfoHandle);
       if (genEventInfoHandle.isValid()) { 
         if (genEventInfoHandle->hasBinningValues())
         genWeight = genEventInfoHandle->weight();
       }

       h_step->Fill(1,genWeight);
    }

    float trueNumInteractions = -1;
    int puNumInteractions = -1;
    if (MC_) {
       Handle<std::vector<PileupSummaryInfo>> PupInfo;
       iEvent.getByToken(pileupSummaryToken_, PupInfo);

       for (auto PVI : *PupInfo) {
          int BX = PVI.getBunchCrossing();
          if (BX == 0) {
             trueNumInteractions = PVI.getTrueNumInteractions();
             puNumInteractions = PVI.getPU_NumInteractions();
             continue;
          }
       }
    }

    Pileup_trueNumInteractions = trueNumInteractions;
    Pileup_puNumInteractions = puNumInteractions;

    ///////////////
    // MET filters (https://twiki.cern.ch/twiki/bin/view/CMS/MissingETOptionalFiltersRun2#Run_3_2024_data_and_MC_Recommend)
    //////////////

    if (year_!=2025){
       bool Flag_goodVertices=0;
       bool Flag_globalSuperTightHalo2016Filter=0;
       bool Flag_EcalDeadCellTriggerPrimitiveFilter=0;
       bool Flag_BadPFMuonFilter=0;
       bool Flag_BadPFMuonDzFilter=0;
       bool Flag_hfNoisyHitsFilter = 0;
       bool Flag_eeBadScFilter=0;
       bool Flag_ecalBadCalibFilter=0;
       bool Flag_HBHENoiseFilter = 0;
       bool Flag_HBHENoiseIsoFilter = 0;

       Handle<TriggerResults> metfilterBitsH;
       iEvent.getByToken(metfilterToken_, metfilterBitsH);

       const TriggerNames &metfilterNames = iEvent.triggerNames( *metfilterBitsH );
       for (size_t i_met = 0; i_met != metfilterBitsH->size(); ++i_met)
       {
         string metName = metfilterNames.triggerName(i_met);

         if(!(metName.find("Flag_goodVertices") == string::npos)){      if( metfilterBitsH->wasrun(i_met) && !metfilterBitsH->error(i_met) && metfilterBitsH->accept(i_met )) Flag_goodVertices = 1;}
         if(!(metName.find("Flag_globalSuperTightHalo2016Filter") == string::npos)){      if( metfilterBitsH->wasrun(i_met) && !metfilterBitsH->error(i_met) && metfilterBitsH->accept(i_met )) Flag_globalSuperTightHalo2016Filter = 1;}
         if(!(metName.find("Flag_EcalDeadCellTriggerPrimitiveFilter") == string::npos)){      if( metfilterBitsH->wasrun(i_met) && !metfilterBitsH->error(i_met) && metfilterBitsH->accept(i_met )) Flag_EcalDeadCellTriggerPrimitiveFilter = 1;}
         if(!(metName.find("Flag_BadPFMuonFilter") == string::npos)){      if( metfilterBitsH->wasrun(i_met) && !metfilterBitsH->error(i_met) && metfilterBitsH->accept(i_met )) Flag_BadPFMuonFilter = 1;}
         if(!(metName.find("Flag_BadPFMuonDzFilter") == string::npos)){      if( metfilterBitsH->wasrun(i_met) && !metfilterBitsH->error(i_met) && metfilterBitsH->accept(i_met )) Flag_BadPFMuonDzFilter = 1;}
         if(!(metName.find("Flag_hfNoisyHitsFilter") == string::npos)){      if( metfilterBitsH->wasrun(i_met) && !metfilterBitsH->error(i_met) && metfilterBitsH->accept(i_met )) Flag_hfNoisyHitsFilter = 1;}
         if(!(metName.find("Flag_eeBadScFilter") == string::npos)){      if( metfilterBitsH->wasrun(i_met) && !metfilterBitsH->error(i_met) && metfilterBitsH->accept(i_met )) Flag_eeBadScFilter = 1;}
         if(!(metName.find("Flag_ecalBadCalibFilter") == string::npos)){      if( metfilterBitsH->wasrun(i_met) && !metfilterBitsH->error(i_met) && metfilterBitsH->accept(i_met )) Flag_ecalBadCalibFilter = 1;}
	 if(!(metName.find("Flag_HBHENoiseFilter") == string::npos)){      if( metfilterBitsH->wasrun(i_met) && !metfilterBitsH->error(i_met) && metfilterBitsH->accept(i_met )) Flag_HBHENoiseFilter = 1;}
	 if(!(metName.find("Flag_HBHENoiseIsoFilter") == string::npos)){      if( metfilterBitsH->wasrun(i_met) && !metfilterBitsH->error(i_met) && metfilterBitsH->accept(i_met )) Flag_HBHENoiseIsoFilter = 1;}
       }

       if (year_==2024 and (!Flag_goodVertices or !Flag_globalSuperTightHalo2016Filter or !Flag_EcalDeadCellTriggerPrimitiveFilter or !Flag_BadPFMuonFilter or !Flag_BadPFMuonDzFilter or !Flag_hfNoisyHitsFilter or !Flag_eeBadScFilter or !Flag_ecalBadCalibFilter)) return;

       if ((year_==2022 or year_==2023) and (!Flag_goodVertices or !Flag_globalSuperTightHalo2016Filter or !Flag_EcalDeadCellTriggerPrimitiveFilter or !Flag_BadPFMuonFilter or !Flag_BadPFMuonDzFilter or !Flag_hfNoisyHitsFilter or !Flag_eeBadScFilter)) return;

       if ((year_==2017 or year_==2018) and (!Flag_goodVertices or !Flag_globalSuperTightHalo2016Filter or !Flag_HBHENoiseFilter or !Flag_HBHENoiseIsoFilter or !Flag_EcalDeadCellTriggerPrimitiveFilter or !Flag_BadPFMuonFilter or !Flag_BadPFMuonDzFilter or !Flag_hfNoisyHitsFilter or !Flag_eeBadScFilter or !Flag_ecalBadCalibFilter)) return;

       if (year_==2016 and (!Flag_goodVertices or !Flag_globalSuperTightHalo2016Filter or !Flag_HBHENoiseFilter or !Flag_HBHENoiseIsoFilter or !Flag_EcalDeadCellTriggerPrimitiveFilter or !Flag_BadPFMuonFilter or !Flag_BadPFMuonDzFilter or !Flag_hfNoisyHitsFilter or !Flag_eeBadScFilter)) return;

       //FIXME for 2022 and 2023 need to rerun last filter on miniaod
    }

    Handle<std::vector<pat::MET>> mets;
    iEvent.getByToken(metToken_, mets);
    const pat::MET &met = mets->front();
    PuppiMET_pt=met.pt();
    PuppiMET_phi=met.phi();

    //////////
    // HLT
    //////////

    hlt_mu23_el12 = 0;
    hlt_mu23_el12_DZ = 0;
    hlt_mu12_el23_DZ = 0;
    hlt_mu8_el23 = 0;
    hlt_mu8_el23_DZ = 0;

    hlt_isomu24 = 0;
    hlt_isotkmu24 = 0;
    hlt_isomu27 = 0;
    hlt_mu50 = 0;

    hlt_mu17_mu8 = 0;
    hlt_mu17_mu8_DZ = 0;
    hlt_mu17_tkmu8 = 0;
    hlt_mu17_tkmu8_DZ = 0;
    hlt_tkmu17_tkmu8 = 0;
    hlt_tkmu17_tkmu8_DZ = 0;
    hlt_mu17_mu8_DZ_mass3p8 = 0;
    hlt_mu17_mu8_DZ_mass8 = 0;

    hlt_tm_12_10_5 = 0;

    size_t hlt_met1 =0;
    size_t hlt_met2 =0;
    size_t hlt_met3 =0;
    size_t hlt_met4 =0;
    size_t hlt_met5 =0;
    size_t hlt_met6 =0;
    size_t hlt_met7 =0;
    size_t hlt_met8 =0;
    size_t hlt_met9 =0;
    size_t hlt_met10 =0;
    size_t hlt_met11 =0;
    size_t hlt_met12 =0;

    size_t hlt_met1_v2 =0;
    size_t hlt_met2_v2 =0;
    size_t hlt_met3_v2 =0;
    size_t hlt_met4_v2 =0;
    size_t hlt_met5_v2 =0;
    size_t hlt_met6_v2 =0;
    size_t hlt_met7_v2 =0;
    size_t hlt_met8_v2 =0;
    size_t hlt_met9_v2 =0;
    size_t hlt_met10_v2 =0;

    size_t hlt_met1_v3 =0;
    size_t hlt_met2_v3 =0;
    size_t hlt_met3_v3 =0;
    size_t hlt_met4_v3 =0;
    size_t hlt_met5_v3 =0;
    size_t hlt_met6_v3 =0;

    Handle<TriggerResults> triggerBitsH;
    iEvent.getByToken(triggerToken_, triggerBitsH);

    const TriggerNames &triggerNames = iEvent.triggerNames( *triggerBitsH );
    for (size_t i_hlt = 0; i_hlt != triggerBitsH->size(); ++i_hlt)
    {
      string hltName = triggerNames.triggerName(i_hlt);

      if(!(hltName.find("HLT_TripleMu_12_10_5_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_tm_12_10_5 = 1;
      }

      if(!(hltName.find("HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_DZ_Mass3p8_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu17_mu8_DZ_mass3p8 = 1;
      }
      if(!(hltName.find("HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_DZ_Mass8_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu17_mu8_DZ_mass8 = 1;
      }
      if(!(hltName.find("HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_DZ_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu17_mu8_DZ = 1;
      }
      if(!(hltName.find("HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu17_mu8 = 1;
      }
      if(!(hltName.find("HLT_Mu17_TrkIsoVVL_TkMu8_TrkIsoVVL_DZ_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu17_tkmu8_DZ = 1;
      }
      if(!(hltName.find("HLT_Mu17_TrkIsoVVL_TkMu8_TrkIsoVVL_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu17_tkmu8 = 1;
      }
      if(!(hltName.find("HLT_TkMu17_TrkIsoVVL_TkMu8_TrkIsoVVL_DZ_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_tkmu17_tkmu8_DZ = 1;
      }
      if(!(hltName.find("HLT_TkMu17_TrkIsoVVL_TkMu8_TrkIsoVVL_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_tkmu17_tkmu8 = 1;
      }

      if(!(hltName.find("HLT_Mu23_TrkIsoVVL_Ele12_CaloIdL_TrackIdL_IsoVL_DZ_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu23_el12_DZ = 1;
      }
      if(!(hltName.find("HLT_Mu23_TrkIsoVVL_Ele12_CaloIdL_TrackIdL_IsoVL_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu23_el12 = 1;
      }
      if(!(hltName.find("HLT_Mu8_TrkIsoVVL_Ele23_CaloIdL_TrackIdL_IsoVL_DZ_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu8_el23_DZ = 1;
      }
      if(!(hltName.find("HLT_Mu8_TrkIsoVVL_Ele23_CaloIdL_TrackIdL_IsoVL_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu8_el23 = 1;
      }
      if(!(hltName.find("HLT_Mu12_TrkIsoVVL_Ele23_CaloIdL_TrackIdL_IsoVL_DZ_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu12_el23_DZ = 1;
      }

      if(!(hltName.find("HLT_IsoMu24_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_isomu24 = 1;
      }
      if(!(hltName.find("HLT_IsoTkMu24_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_isotkmu24 = 1;
      }
      if(!(hltName.find("HLT_IsoMu27_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_isomu27 = 1;
      }
      if(!(hltName.find("HLT_Mu50_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_mu50 = 1;
      }

      if(!(hltName.find("HLT_PFMET170_NoiseCleaned_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met1 = 1;
      }
      if(!(hltName.find("HLT_PFMET170_HBHECleaned_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met2 = 1;
      }
      if(!(hltName.find("HLT_PFMET170_JetIdCleaned_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met3 = 1;
      }
      if(!(hltName.find("HLT_PFMET170_NotCleaned_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met4 = 1;
      }
      if(!(hltName.find("HLT_PFMET170_HBHE_BeamHaloCleaned_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met5 = 1;
      }
      if(!(hltName.find("HLT_PFMETNoMu120_NoiseCleaned_PFMHTNoMu120_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met6 = 1;
      }
      if(!(hltName.find("HLT_PFMETNoMu110_NoiseCleaned_PFMHTNoMu110_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met7 = 1;
      }
      if(!(hltName.find("HLT_PFMETNoMu90_NoiseCleaned_PFMHTNoMu90_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met8 = 1;
      }
      if(!(hltName.find("HLT_PFMETNoMu90_PFMHTNoMu90_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met9 = 1;
      }
      if(!(hltName.find("HLT_PFMETNoMu100_PFMHTNoMu100_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met10 = 1;
      }
      if(!(hltName.find("HLT_PFMETNoMu110_PFMHTNoMu110_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met11 = 1;
      }
      if(!(hltName.find("HLT_PFMETNoMu120_PFMHTNoMu120_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met12 = 1;
      }

      if(!(hltName.find("HLT_PFMET200_HBHECleaned_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met1_v2 = 1;
      }
      if(!(hltName.find("HLT_PFMET200_HBHE_BeamHaloCleaned_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met2_v2 = 1;
      }
      if(!(hltName.find("HLT_PFMETTypeOne200_HBHE_BeamHaloCleaned_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met3_v2 = 1;
      }
      if(!(hltName.find("HLT_PFMET120_PFMHT120_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met4_v2 = 1;
      }
      if(!(hltName.find("HLT_PFMET120_PFMHT120_IDTight_PFHT60_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met5_v2 = 1;
      }
      if(!(hltName.find("HLT_PFMETNoMu120_PFMHTNoMu120_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met6_v2 = 1;
      }
      if(!(hltName.find("HLT_PFMETNoMu120_PFMHTNoMu120_IDTight_PFHT60_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met7_v2 = 1;
      }
      if(!(hltName.find("HLT_PFHT500_PFMET100_PFMHT100_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met8_v2 = 1;
      }
      if(!(hltName.find("HLT_PFHT700_PFMET85_PFMHT85_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met9_v2 = 1;
      }
      if(!(hltName.find("HLT_PFHT800_PFMET75_PFMHT75_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met10_v2 = 1;
      }

      if(!(hltName.find("HLT_PFMET300_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met1_v3 = 1;
      }
      if(!(hltName.find("HLT_MET200_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met2_v3 = 1;
      }
      if(!(hltName.find("HLT_PFHT300_PFMET110_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met3_v3 = 1;
      }
      if(!(hltName.find("HLT_PFMET170_HBHECleaned_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met4_v3 = 1;
      }
      if(!(hltName.find("HLT_PFMET120_PFMHT120_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met5_v3 = 1;
      }
      if(!(hltName.find("HLT_PFMETNoMu120_PFMHTNoMu120_IDTight_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_met6_v3 = 1;
      }

    }

    if ((year_==2022 or year_==2023 or year_==2024 or year_==2025 or year_==2026) and hlt_met1<0.5 and hlt_met2<0.5 and hlt_met3<0.5 and hlt_met4<0.5 and hlt_met5<0.5 and hlt_met6<0.5 and hlt_met7<0.5 and hlt_met8<0.5 and hlt_met9<0.5 and hlt_met10<0.5 and hlt_met11<0.5 and hlt_met12<0.5) return;

    if ((year_==2017 or year_==2018) and !hlt_met1_v2 and hlt_met2_v2<0.5 and hlt_met3_v2<0.5 and hlt_met4_v2<0.5 and hlt_met5_v2<0.5 and hlt_met6_v2<0.5 and hlt_met7_v2<0.5 and hlt_met8_v2<0.5 and hlt_met9_v2<0.5 and hlt_met10_v2<0.5) return;

    if ((year_==2016) and hlt_met1_v3<0.5 and hlt_met2_v3<0.5 and hlt_met3_v3<0.5 and hlt_met4_v3<0.5 and hlt_met5_v3<0.5 and hlt_met6_v3<0.5) return;

    h_step->Fill(2);

    //////////
    // PV
    //////////

    Handle<VertexCollection> vertices;
    iEvent.getByToken(vtxToken_, vertices);
    if (vertices->empty()) return; // skip the event if no PV found
    h_step->Fill(3);
    n_pv = vertices->size();
    const reco::Vertex &PV = vertices->front();
    pv_ndof = PV.ndof();
    pv_chi2 = PV.chi2();

    BeamSpot bs;
    Handle<BeamSpot> beamSpotHandle;
    iEvent.getByToken(bsToken_, beamSpotHandle);
    bs = *beamSpotHandle;

    double pv_dx = PV.position().X() - bs.x0();
    double pv_dy = PV.position().Y() - bs.y0();
    pv_d0 = sqrt(pv_dx*pv_dx+pv_dy*pv_dy);
    pv_dz = PV.position().Z() - bs.z0();

    gentop_pt=-1;
    genantitop_pt=-1;
    gentop_eta=99;
    genantitop_eta=99;
    gentop_phi=99;
    genantitop_phi=99;
    if (MC_){
       Handle<GenParticleCollection> pruned;
       iEvent.getByToken(prunedGenToken_,pruned);
       for (size_t i = 0; i < pruned->size(); ++i) {
           const GenParticle &p = (*pruned)[i];
           if (gentop_pt<0 and p.pdgId()==6) gentop_pt=p.pt();
           if (genantitop_pt<0 and p.pdgId()==-6) genantitop_pt=p.pt();
           if (gentop_pt<0 and p.pdgId()==15){ 
	      gentop_pt=p.pt();
              gentop_eta=p.eta();
              gentop_phi=p.phi();
	   }
           if (genantitop_pt<0 and p.pdgId()==-15){ 
	      genantitop_pt=p.pt();
              genantitop_eta=p.eta();
              genantitop_phi=p.phi();
	   }
       }
    }

    //////////
    // muons
    //////////

    Handle<pat::MuonCollection> muons;
    iEvent.getByToken(muonToken_, muons);

    Handle<edm::Association<reco::GenParticleCollection>> mcmapmuons;
    iEvent.getByToken(mcmapmuonToken_, mcmapmuons);

    Handle<reco::CandidateView> candmuons;
    iEvent.getByToken(candmuonToken_, candmuons);

    n_mu = 0;
    int i_mu=-1;
    for (const pat::Muon &mu : *muons) {
	i_mu++;
        if( !mu.isMediumMuon() ) continue;
	if (mu.pt()<5) continue;

	if (MC_){
           reco::GenParticleRef match = (*mcmapmuons)[candmuons->ptrAt(i_mu)];
           mu_genPart[n_mu]=-1;
	   if (match.isNonnull()){
              if (match->isPromptFinalState()) mu_genPart[n_mu]=1;
              else if (match->isDirectPromptTauDecayProductFinalState()) mu_genPart[n_mu]=15;
              else mu_genPart[n_mu]=0;
	   }
        }

        mu_dxy[n_mu] = fabs(mu.innerTrack()->dxy(PV.position()));
	mu_dz[n_mu] = mu.innerTrack()->dz(PV.position());
        mu_sip2d[n_mu]=fabs(mu.dB(pat::Muon::BS2D)/mu.edB(pat::Muon::BS2D));
        mu_sip2dPV[n_mu]=fabs(mu.dB(pat::Muon::PV2D)/mu.edB(pat::Muon::PV2D));
        mu_dbbs2d[n_mu]=fabs(mu.dB(pat::Muon::BS2D));
        mu_pt[n_mu] = mu.pt();
        mu_eta[n_mu] = mu.eta();
        mu_phi[n_mu] = mu.phi();
        mu_charge[n_mu] = mu.charge();
        mu_tight[n_mu] = mu.isTightMuon(PV);
        mu_trigger23[n_mu] = mu.triggered("HLT_Mu23_TrkIsoVVL_Ele12_CaloIdL_TrackIdL_IsoVL_DZ_v*");
        mu_trigger8[n_mu] = mu.triggered("HLT_Mu8_TrkIsoVVL_Ele23_CaloIdL_TrackIdL_IsoVL_DZ_v*");
        mu_triggerIsoMu24[n_mu] = mu.triggered("HLT_IsoMu24_v*");
        mu_pfiso[n_mu] = mu.passed(reco::Muon::PFIsoTight);
        mu_rawiso[n_mu] = (mu.pfIsolationR04().sumChargedHadronPt + TMath::Max(mu.pfIsolationR04().sumNeutralHadronEt + mu.pfIsolationR04().sumPhotonEt - mu.pfIsolationR04().sumPUPt/2,float(0.0)))/mu.pt();
        
        n_mu ++;
        if(n_mu==5) break;
    }

    if(n_mu<1) return;
    h_step->Fill(4);

    vector<TLorentzVector> selected_muons;
    for (unsigned int k=0; k<n_mu; ++k){
	TLorentzVector tmp_mu;
        tmp_mu.SetPtEtaPhiM(mu_pt[k],mu_eta[k],mu_phi[k],0.105);
        selected_muons.push_back(tmp_mu);
    }

    /////////////
    // electrons
    /////////////

    Handle<pat::ElectronCollection> electrons;
    iEvent.getByToken(electronToken_, electrons);

    Handle<edm::Association<reco::GenParticleCollection>> mcmapelectrons;
    iEvent.getByToken(mcmapelectronToken_, mcmapelectrons);

    Handle<reco::CandidateView> candelectrons;
    iEvent.getByToken(candelectronToken_, candelectrons);

    n_el = 0;
    int i_el=-1;
    TLorentzVector tmp_el;
    bool has_overlap=false;
    for (const pat::Electron &el : *electrons) {
        i_el++;
	if (el.pt()<7) continue;

	if ((year_==2016 or year_==2017 or year_==2018) and !el.electronID("mvaEleID-Fall17-iso-V2-wp90")) continue;
	else if ((year_==2022 or year_==2023 or year_==2024 or year_==2025 or year_==2026) and !el.electronID("mvaEleID-RunIIIWinter22-iso-V1-wp90")) continue;

	if (fabs(el.eta())>1.442 and fabs(el.eta())<1.556) continue;
	if (el.gsfTrack()->hitPattern().numberOfLostHits(reco::HitPattern::MISSING_INNER_HITS)>1) continue; 

	tmp_el.SetPtEtaPhiM(el.pt(),el.eta(),el.phi(),0.0);

	has_overlap=false;
	for (unsigned int k=0; k<n_mu; ++k){
	   if (tmp_el.DeltaR(selected_muons[k])<0.3) has_overlap=true;
	}
	if (has_overlap) continue;

	el_genPart[n_el]=-1;
	if (MC_){
           reco::GenParticleRef match = (*mcmapelectrons)[candelectrons->ptrAt(i_el)];
	   if (match.isNonnull()){
	      if (match->isPromptFinalState() and match->pdgId()==22) el_genPart[n_el]=22;
	      else if (match->isPromptFinalState()) el_genPart[n_el]=1;
	      else if (match->isDirectPromptTauDecayProductFinalState()) el_genPart[n_el]=15;
              else el_genPart[n_el]=0;
	   }
	}

	el_dxy[n_el]=fabs(el.gsfTrack()->dxy(PV.position()));
	el_dz[n_el]=el.gsfTrack()->dz(PV.position());
	el_dbbs2d[n_el]=fabs(el.dB(pat::Electron::BS2D));
        el_sip2d[n_el]=fabs(el.dB(pat::Electron::BS2D)/el.edB(pat::Electron::BS2D));
        el_sip2dPV[n_el]=fabs(el.dB(pat::Electron::PV2D)/el.edB(pat::Electron::PV2D));
        el_pt[n_el] = el.pt();
        el_eta[n_el] = el.eta();
        el_sceta[n_el] = el.superCluster()->eta();
        el_phi[n_el] = el.phi();
        el_charge[n_el] = el.charge();
	el_conversionveto[n_el]=el.passConversionVeto();
        el_losthits[n_el]=el.gsfTrack()->hitPattern().numberOfLostHits(reco::HitPattern::MISSING_INNER_HITS);
	el_chargeconsistent[n_el]=el.isGsfCtfScPixChargeConsistent();
	if (year_==2022 or year_==2023 or year_==2024 or year_==2025 or year_==2026){
           el_MVAIDisoWP80[n_el]=el.electronID("mvaEleID-RunIIIWinter22-iso-V1-wp80");
           el_MVAIDisoWP90[n_el]=el.electronID("mvaEleID-RunIIIWinter22-iso-V1-wp90");
	}
	if (year_==2016 or year_==2017 or year_==2018){
	   el_MVAIDisoWP80[n_el]=el.electronID("mvaEleID-Fall17-iso-V2-wp80");
	   el_MVAIDisoWP80[n_el]=el.electronID("mvaEleID-Fall17-iso-V2-wp90");
	}

        el_sieie[n_el]=el.full5x5_sigmaIetaIeta();
        el_eInvMinusPInv[n_el] = (1-el.eSuperClusterOverP())/el.ecalEnergy();
        el_hoe[n_el] = el.hadronicOverEm();

        n_el ++;
        if(n_el==5) break;
    }

    if(n_mu+n_el<2) return;
    h_step->Fill(5);

    h_step->Fill(6);

    h_step->Fill(7);

    bool has_OSemu=false;
    for (unsigned int k=0; k<n_mu; ++k){
      for (unsigned int l=0; l<n_el; ++l){
         if (mu_charge[k]*el_charge[l]<0) has_OSemu=true;
      }
    }

    bool has_OSmumu=false;
    for (unsigned int k=0; k<n_mu-1; ++k){
      for (unsigned int l=k+1; l<n_mu; ++l){
         if (mu_charge[k]*mu_charge[l]<0) has_OSmumu=true;
      }
    }

    if (!has_OSemu and !has_OSmumu) return;

    //////////
    // tracks
    //////////

    Handle<pat::PackedCandidateCollection> pfs;
    iEvent.getByToken(pfToken_, pfs);

    Handle<edm::View<pat::PackedGenParticle>> gp_handle;
    iEvent.getByToken( packedgenToken_, gp_handle );

    Handle<GenParticleCollection> pruned;
    iEvent.getByToken(prunedGenToken_,pruned);

    ntrkfit5_all = 0;
    ntrkfit5_HS = 0;
    ntrkfit5_PU = 0;
    ntrkfit4_all = 0;
    ntrkfit4_HS = 0;
    ntrkfit4_PU = 0;

    TLorentzVector my_mu; my_mu.SetPtEtaPhiM(mu_pt[0],mu_eta[0],mu_phi[0],0.);

    const pat::PackedCandidate* pf1 = nullptr;

    int pv1=-1; 
    bool found1=false;
    for(size_t i = 0; i < pfs->size(); i++) {
       const pat::PackedCandidate & pf = (*pfs)[i];
       if (!std::isnan(pf.phi()) and pf.charge()!=0){
          TLorentzVector recotk; recotk.SetPtEtaPhiM(pf.pt(),pf.eta(),pf.phi(),0);
          if (fabs(pf.pt()-my_mu.Pt())/my_mu.Pt()<0.1 and my_mu.DeltaR(recotk)<0.002) {pf1=&((*pfs)[i]); found1=true;}
       }
    }
    if (found1) pv1 = associatedPVIndex(*pf1, *vertices);

    const pat::PackedCandidate* pfi = nullptr;
    for (unsigned int k=0; k<n_mu; ++k){
       mu_associationQuality[k]=-1; mu_pv[k]=-1;
       TLorentzVector tmp_mu; tmp_mu.SetPtEtaPhiM(mu_pt[k],mu_eta[k],mu_phi[k],0.105);
       for(size_t i = 0; i < pfs->size(); i++) {
          const pat::PackedCandidate & pf = (*pfs)[i];
          if (!std::isnan(pf.phi()) and pf.charge()!=0){
             TLorentzVector recotk; recotk.SetPtEtaPhiM(pf.pt(),pf.eta(),pf.phi(),0);
             if (fabs(pf.pt()-tmp_mu.Pt())/tmp_mu.Pt()<0.1 and tmp_mu.DeltaR(recotk)<0.002) {pfi=&((*pfs)[i]); mu_associationQuality[k]=pf.pvAssociationQuality(); mu_pv[k] = associatedPVIndex(*pfi, *vertices);}
          }
       }
    }
    for (unsigned int k=0; k<n_el; ++k){
       el_associationQuality[k]=-1; el_pv[k]=-1;
       TLorentzVector tmp_el; tmp_el.SetPtEtaPhiM(el_pt[k],el_eta[k],el_phi[k],0.0);
       for(size_t i = 0; i < pfs->size(); i++) {
          const pat::PackedCandidate & pf = (*pfs)[i];
          if (!std::isnan(pf.phi()) and pf.charge()!=0){
             TLorentzVector recotk; recotk.SetPtEtaPhiM(pf.pt(),pf.eta(),pf.phi(),0);
             if (fabs(pf.pt()-tmp_el.Pt())/tmp_el.Pt()<0.1 and tmp_el.DeltaR(recotk)<0.002) {pfi=&((*pfs)[i]); el_associationQuality[k]=pf.pvAssociationQuality(); el_pv[k] = associatedPVIndex(*pfi, *vertices);}
          }
       }
    }

    for(size_t i = 0; i < pfs->size(); i++) {

       const pat::PackedCandidate & pf = (*pfs)[i];

       bool isMatchedToGen=false;

       if (!std::isnan(pf.phi()) and pf.charge()!=0){
          TLorentzVector recotk; recotk.SetPtEtaPhiM(pf.pt(),pf.eta(),pf.phi(),0);
	  if (gp_handle.isValid()){
             for (unsigned int j = 0; j<gp_handle->size(); ++j){
                pat::PackedGenParticle const& pk = gp_handle->at(j);
                TLorentzVector genp; 
                genp.SetPtEtaPhiM(pk.pt(),pk.eta(),pk.phi(),0);
                if (recotk.DeltaR(genp)<0.1 and (fabs(recotk.Pt()-genp.Pt())/recotk.Pt())<0.5){
                   isMatchedToGen=true;
                }
             }
          }

          if(!pf.hasTrackDetails()) continue;
          int pv = associatedPVIndex(pf, *vertices);
          if (pv==pv1 and pf.pt()>0.5 and fabs(pf.eta())<2.5){
             if (pf.pvAssociationQuality()>=5){
		TLorentzVector tmp; tmp.SetPtEtaPhiM(pf.pt(),pf.eta(),pf.phi(),0.);
                ntrkfit5_all++;
                if (isMatchedToGen){ ntrkfit5_HS++; }
                if (!isMatchedToGen){ ntrkfit5_PU++; }
             }
             if (pf.pvAssociationQuality()>=4){
                ntrkfit4_all++;
                if (isMatchedToGen){ ntrkfit4_HS++; }
                if (!isMatchedToGen){ ntrkfit4_PU++; }
             }
          }
       }
    }

    tr->Fill();
}


// ------------ method called once each job just before starting event loop  ------------
void
TrgEffAnlzr::beginJob()
{
}

// ------------ method called once each job just after ending the event loop  ------------
void
TrgEffAnlzr::endJob()
{
}

// ------------ method fills 'descriptions' with the allowed parameters for the module  ------------
void
TrgEffAnlzr::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  edm::ParameterSetDescription desc;
  desc.setUnknown();
  descriptions.addDefault(desc);

}

int TrgEffAnlzr::associatedPVIndex(const pat::PackedCandidate& p,
                      const std::vector<reco::Vertex>& vertices)
{
    int bestIndex = -1;
    float bestDz = 1e9;

    for (size_t i = 0; i < vertices.size(); ++i) {
        const auto& v = vertices[i];
        float dz = std::abs(p.dz(v.position()));
        if (dz < bestDz) {
            bestDz = dz;
            bestIndex = i;
        }
    }
    return bestIndex;
}

//define this as a plug-in
DEFINE_FWK_MODULE(TrgEffAnlzr);
