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
#include "DataFormats/Common/interface/ValueMap.h"

#include "FWCore/Common/interface/TriggerNames.h"
#include "DataFormats/Common/interface/TriggerResults.h"
#include "DataFormats/PatCandidates/interface/TriggerObjectStandAlone.h"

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

class SSMMAnlzr : public edm::one::EDAnalyzer<edm::one::SharedResources>  {
   public:
      explicit SSMMAnlzr(const edm::ParameterSet&);
      ~SSMMAnlzr();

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
      EDGetTokenT<std::vector<pat::TriggerObjectStandAlone>> triggerObjectsToken_;
      EDGetTokenT<BeamSpot> bsToken_;
      EDGetTokenT<GenEventInfoProduct> generatorLabel_;
      EDGetTokenT<std::vector<PileupSummaryInfo>> pileupSummaryToken_;
      EDGetTokenT<std::vector<pat::MET>> metToken_;
      std::vector<edm::InputTag> lheLabel_;
      std::vector<edm::EDGetTokenT<LHEEventProduct>> lheTag_;
      EDGetTokenT<double> prefiringWeightToken_;
      EDGetTokenT<double> prefiringWeightUpToken_;
      EDGetTokenT<double> prefiringWeightDownToken_;

      TTree *tr;
      TH1F *h_step;

      bool MC_;
      int year_;
      size_t n_mu, n_el, n_pv, pv_ntrk2, pv_ntrk3, pv_nmu,
	     ntrk_prompt, ntrk_nonprompt, ntrk_HS, ntrk_PU, ntrk_all, ntrk_signal, is_DYtauetaumu, is_ZG,
             ntrkfit5_HS, ntrkfit5_PU, ntrkfit5_all, ntrkfit5_signal,
             ntrkfit4_HS, ntrkfit4_PU, ntrkfit4_all, ntrkfit4_signal,
             qtrkfit5_HS, qtrkfit5_PU, qtrkfit5_all, qtrkfit5_signal,
             qtrkfit4_HS, qtrkfit4_PU, qtrkfit4_all, qtrkfit4_signal;
      double pttrkfit5_HS, pttrkfit5_PU, pttrkfit5_all, pttrkfit5_signal,
             etatrkfit5_HS, etatrkfit5_PU, etatrkfit5_all, etatrkfit5_signal,
             phitrkfit5_HS, phitrkfit5_PU, phitrkfit5_all, phitrkfit5_signal;

      size_t hlt_mu23_el12, hlt_mu23_el12_DZ, hlt_mu12_el23_DZ, hlt_mu8_el23, hlt_mu8_el23_DZ, hlt_isomu24, hlt_mu50, hlt_isotkmu24, hlt_isomu27, hlt_mu17_mu8, hlt_mu17_mu8_DZ, hlt_mu17_tkmu8, hlt_mu17_tkmu8_DZ, hlt_tkmu17_tkmu8, hlt_tkmu17_tkmu8_DZ, hlt_mu17_mu8_DZ_mass3p8, hlt_mu17_mu8_DZ_mass8, hlt_tm_12_10_5 = 0;

      int el_conversionveto[5], el_losthits[5], mu_doublemutrg[5], mu_emutrglow[5], mu_emutrghigh[5], mu_singlemutrg[5], mu_charge[5], mu_tight[5],el_charge[5], el_trigger[5], el_chargeconsistent[5], el_emutrglow[5], el_emutrghigh[5];
      int el_MVAIDisoWP80[5],el_MVAIDisoWP90[5],el_MVAIDisoWPHZZ[5],el_MVAIDisoWPLoose[5], mu_pfiso[5], el_genPart[5], mu_genPart[5], mu_pv[5], el_pv[5], mu_associationQuality[5], el_associationQuality[5];
      double mu_pt[5], mu_eta[5], mu_phi[5], mu_dxy[5], mu_dz[5], mu_rawiso[5], mu_sip2d[5], mu_sip2dPV[5], mu_dbbs2d[5], 
             el_pt[5], el_eta[5], el_sceta[5], el_phi[5], el_dxy[5], el_dz[5], el_sip2d[5], el_sip2dPV[5], el_dbbs2d[5], el_eInvMinusPInv[5], el_sieie[5], el_hoe[5],
	     pv_d0, pv_dz, pv_ndof, pv_chi2, pv_z, 
         pt_2mu, pt_3mu_s, pt_3mu_v, mass_2mu, dphi_2mu, pv_charge, pt_vector, pt_scalar; // deta_trk; // pt2trk_1mm, pt2trk_3mm;
      float trksignal_pt[4], trksignal_eta[4], trksignal_phi[4];
      int trksignal_q[4];
      float trkPU_pt[4], trkPU_eta[4], trkPU_phi[4];
      int trkPU_q[4];
      float trkHS_pt[4], trkHS_eta[4], trkHS_phi[4];
      int trkHS_q[4];
      float trkall_pt[4], trkall_eta[4], trkall_phi[4];
      int trkall_q[4];
      float genWeight=1.0;
      float gentop_pt, genantitop_pt, gentop_eta, genantitop_eta, gentop_phi, genantitop_phi;
      float Pileup_trueNumInteractions = -1;
      int Pileup_puNumInteractions = -1;
      float PuppiMET_pt, PuppiMET_phi;
      float taug2weight=1.0;
      float l1prefiring=1.0;
      float l1prefiring_up=1.0;
      float l1prefiring_down=1.0;
      int Flag_ecalBadCalibFilter=0;
      float scale_weight[9];
      float pdf_weight[100];

      int dressed_pdgId[4];
      float dressed_pt[4], dressed_eta[4], dressed_phi[4];
      int fid_ntracks;

};

SSMMAnlzr::SSMMAnlzr(const edm::ParameterSet& iConfig)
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
    triggerObjectsToken_(consumes<std::vector<pat::TriggerObjectStandAlone>>(iConfig.getParameter<InputTag>("triggerObjectsH"))),
    bsToken_(consumes<BeamSpot>(iConfig.getParameter<InputTag>("beamSpotHandle"))),
    generatorLabel_(consumes<GenEventInfoProduct>(iConfig.getParameter<InputTag>("generatorLabel"))),
    pileupSummaryToken_(consumes<std::vector<PileupSummaryInfo>>(iConfig.getParameter<InputTag>("pileupInfo"))),
    metToken_(consumes<std::vector<pat::MET>>(iConfig.getParameter<InputTag>("mets"))),
    lheLabel_(iConfig.getParameter<std::vector<edm::InputTag>>("lheInfo")),
    lheTag_(edm::vector_transform(lheLabel_,
                                      [this](const edm::InputTag& tag) { return mayConsume<LHEEventProduct>(tag); })),
    prefiringWeightToken_(consumes<double>(iConfig.getParameter<InputTag>("prefiring"))),
    prefiringWeightUpToken_(consumes<double>(iConfig.getParameter<InputTag>("prefiringup"))),
    prefiringWeightDownToken_(consumes<double>(iConfig.getParameter<InputTag>("prefiringdown")))

{
   //now do what ever initialization is needed

   MC_ = iConfig.getParameter<bool>("MC");
   year_ = iConfig.getParameter<int>("year");

   Service<TFileService> fs;
   h_step = fs->make<TH1F>("step", "", 10, 0, 10);
   tr = fs->make<TTree>("tree_mm", "");
   tr->Branch("n_mu", &n_mu, "n_mu/I");
   tr->Branch("mu_pt", mu_pt, "mu_pt[n_mu]/D");
   tr->Branch("mu_eta", mu_eta, "mu_eta[n_mu]/D");
   tr->Branch("mu_phi", mu_phi, "mu_phi[n_mu]/D");
   tr->Branch("mu_charge", mu_charge, "mu_charge[n_mu]/I");
   tr->Branch("mu_genPart", mu_genPart, "mu_genPart[n_mu]/I");
   tr->Branch("mu_tight", mu_tight, "mu_tight[n_mu]/I");
   tr->Branch("mu_pv", mu_pv, "mu_pv[n_mu]/I");
   tr->Branch("mu_associationQuality", mu_associationQuality, "mu_associationQuality[n_mu]/I");
   tr->Branch("mu_emutrghigh", mu_emutrghigh, "mu_emutrghigh[n_mu]/I");
   tr->Branch("mu_emutrglow", mu_emutrglow, "mu_emutrglow[n_mu]/I");
   tr->Branch("mu_doublemutrg", mu_doublemutrg, "mu_doublemutrg[n_mu]/I");
   tr->Branch("mu_singlemutrg", mu_singlemutrg, "mu_singlemutrg[n_mu]/I");
   tr->Branch("mu_pfiso", mu_pfiso, "mu_pfiso[n_mu]/I");
   tr->Branch("mu_rawiso", mu_rawiso, "mu_rawiso[n_mu]/D");
   tr->Branch("mu_dxy", mu_dxy, "mu_dxy[n_mu]/D");
   tr->Branch("mu_dz", mu_dz, "mu_dz[n_mu]/D");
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
   tr->Branch("el_pv", el_pv, "el_pv[n_el]/I");
   tr->Branch("el_emutrglow", el_emutrglow, "el_emutrglow[n_el]/I");
   tr->Branch("el_emutrghigh", el_emutrghigh, "el_emutrghigh[n_el]/I");
   tr->Branch("el_associationQuality", el_associationQuality, "el_associationQuality[n_el]/I");
   tr->Branch("el_trigger", el_trigger, "el_trigger[n_el]/I");
   tr->Branch("el_conversionveto", el_conversionveto, "el_conversionveto[n_el]/I");
   tr->Branch("el_losthits", el_losthits, "el_losthits[n_el]/I");
   tr->Branch("el_MVAIDisoWP80", el_MVAIDisoWP80, "el_MVAIDisoWP80[n_el]/I");
   tr->Branch("el_MVAIDisoWP90", el_MVAIDisoWP90, "el_MVAIDisoWP90[n_el]/I");
   tr->Branch("el_chargeconsistent", el_chargeconsistent, "el_chargeconsistent[n_el]/I");

   tr->Branch("pv_dz", &pv_dz, "pv_dz/D");
   tr->Branch("pv_z", &pv_z, "pv_z/D");
   tr->Branch("ntrk_prompt", &ntrk_prompt, "ntrk_prompt/I");
   tr->Branch("ntrk_nonprompt", &ntrk_nonprompt, "ntrk_nonprompt/I");
   tr->Branch("ntrk_HS", &ntrk_HS, "ntrk_HS/I");
   tr->Branch("ntrk_signal", &ntrk_signal, "ntrk_signal/I");
   tr->Branch("ntrk_all", &ntrk_all, "ntrk_all/I");
   tr->Branch("ntrk_PU", &ntrk_PU, "ntrk_PU/I");
   tr->Branch("ntrkfit5_HS", &ntrkfit5_HS, "ntrkfit5_HS/I");
   tr->Branch("ntrkfit5_signal", &ntrkfit5_signal, "ntrkfit5_signal/I");
   tr->Branch("ntrkfit5_all", &ntrkfit5_all, "ntrkfit5_all/I");
   tr->Branch("ntrkfit5_PU", &ntrkfit5_PU, "ntrkfit5_PU/I");
   tr->Branch("ntrkfit4_HS", &ntrkfit4_HS, "ntrkfit4_HS/I");
   tr->Branch("ntrkfit4_signal", &ntrkfit4_signal, "ntrkfit4_signal/I");
   tr->Branch("ntrkfit4_all", &ntrkfit4_all, "ntrkfit4_all/I");
   tr->Branch("ntrkfit4_PU", &ntrkfit4_PU, "ntrkfit4_PU/I");
   tr->Branch("qtrkfit5_HS", &qtrkfit5_HS, "qtrkfit5_HS/I");
   tr->Branch("qtrkfit5_signal", &qtrkfit5_signal, "qtrkfit5_signal/I");
   tr->Branch("qtrkfit5_all", &qtrkfit5_all, "qtrkfit5_all/I");
   tr->Branch("qtrkfit5_PU", &qtrkfit5_PU, "qtrkfit5_PU/I");
   tr->Branch("pttrkfit5_HS", &pttrkfit5_HS, "pttrkfit5_HS/D");
   tr->Branch("pttrkfit5_signal", &pttrkfit5_signal, "pttrkfit5_signal/D");
   tr->Branch("pttrkfit5_all", &pttrkfit5_all, "pttrkfit5_all/D");
   tr->Branch("pttrkfit5_PU", &pttrkfit5_PU, "pttrkfit5_PU/D");
   tr->Branch("etatrkfit5_HS", &etatrkfit5_HS, "etatrkfit5_HS/D");
   tr->Branch("etatrkfit5_signal", &etatrkfit5_signal, "etatrkfit5_signal/D");
   tr->Branch("etatrkfit5_all", &etatrkfit5_all, "etatrkfit5_all/D");
   tr->Branch("etatrkfit5_PU", &etatrkfit5_PU, "etatrkfit5_PU/D");
   tr->Branch("phitrkfit5_HS", &phitrkfit5_HS, "phitrkfit5_HS/D");
   tr->Branch("phitrkfit5_signal", &phitrkfit5_signal, "phitrkfit5_signal/D");
   tr->Branch("phitrkfit5_all", &phitrkfit5_all, "phitrkfit5_all/D");
   tr->Branch("phitrkfit5_PU", &phitrkfit5_PU, "phitrkfit5_PU/D");
   tr->Branch("qtrkfit4_HS", &qtrkfit4_HS, "qtrkfit4_HS/I");
   tr->Branch("qtrkfit4_signal", &qtrkfit4_signal, "qtrkfit4_signal/I");
   tr->Branch("qtrkfit4_all", &qtrkfit4_all, "qtrkfit4_all/I");
   tr->Branch("qtrkfit4_PU", &qtrkfit4_PU, "qtrkfit4_PU/I");

   tr->Branch("trksignal_pt", trksignal_pt, "trksignal_pt[4]/F");
   tr->Branch("trksignal_eta", trksignal_eta, "trksignal_eta[4]/F");
   tr->Branch("trksignal_phi", trksignal_phi, "trksignal_phi[4]/F");
   tr->Branch("trksignal_q", trksignal_q, "trksignal_q[4]/I");
   tr->Branch("trkPU_pt", trkPU_pt, "trkPU_pt[4]/F");
   tr->Branch("trkPU_eta", trkPU_eta, "trkPU_eta[4]/F");
   tr->Branch("trkPU_phi", trkPU_phi, "trkPU_phi[4]/F");
   tr->Branch("trkPU_q", trkPU_q, "trkPU_q[4]/I");
   tr->Branch("trkHS_pt", trkHS_pt, "trkHS_pt[4]/F");
   tr->Branch("trkHS_eta", trkHS_eta, "trkHS_eta[4]/F");
   tr->Branch("trkHS_phi", trkHS_phi, "trkHS_phi[4]/F");
   tr->Branch("trkHS_q", trkHS_q, "trkHS_q[4]/I");
   tr->Branch("trkall_pt", trkall_pt, "trkall_pt[4]/F");
   tr->Branch("trkall_eta", trkall_eta, "trkall_eta[4]/F");
   tr->Branch("trkall_phi", trkall_phi, "trkall_phi[4]/F");
   tr->Branch("trkall_q", trkall_q, "trkall_q[4]/I");

   tr->Branch("scale_weight", scale_weight, "scale_weight[9]/F");
   tr->Branch("pdf_weight", pdf_weight, "pdf_weight[100]/F");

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

   tr->Branch("is_DYtauetaumu", &is_DYtauetaumu, "is_DYtauetaumu/I");
   tr->Branch("is_ZG", &is_ZG, "is_ZG/I");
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

   tr->Branch("taug2weight", &taug2weight, "taug2weight/F");

   tr->Branch("Flag_ecalBadCalibFilter", &Flag_ecalBadCalibFilter, "Flag_ecalBadCalibFilter/I");

   tr->Branch("l1prefiring", &l1prefiring, "l1prefiring/F");
   tr->Branch("l1prefiring_up", &l1prefiring_up, "l1prefiring_up/F");
   tr->Branch("l1prefiring_down", &l1prefiring_down, "l1prefiring_down/F");

   tr->Branch("dressed_pt", &dressed_pt, "dressed_pt[4]/F");
   tr->Branch("dressed_eta", &dressed_eta, "dressed_eta[4]/F");
   tr->Branch("dressed_phi", &dressed_phi, "dressed_phi[4]/F");
   tr->Branch("dressed_pdgId", &dressed_pdgId, "dressed_pdgId[4]/I");

   tr->Branch("fid_ntracks", &fid_ntracks, "fid_ntracks/I");

}


SSMMAnlzr::~SSMMAnlzr()
{


}


// ------------ method called for each event  ------------
void
SSMMAnlzr::analyze(const edm::Event& iEvent, const edm::EventSetup& iSetup)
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

    l1prefiring =1.0;
    l1prefiring_up =1.0;
    l1prefiring_down =1.0;

    if (MC_){
        edm::Handle<double> prefiringWeight;
        edm::Handle<double> prefiringWeightUp;
        edm::Handle<double> prefiringWeightDown;
        
        iEvent.getByToken(prefiringWeightToken_, prefiringWeight);
        iEvent.getByToken(prefiringWeightUpToken_, prefiringWeightUp);
        iEvent.getByToken(prefiringWeightDownToken_, prefiringWeightDown);
        
        l1prefiring      = prefiringWeight.isValid()     ? *prefiringWeight     : 1.0;
        l1prefiring_up   = prefiringWeightUp.isValid()   ? *prefiringWeightUp   : 1.0;
        l1prefiring_down = prefiringWeightDown.isValid() ? *prefiringWeightDown : 1.0;
    }

    ///////////////////
    // tau g2 weight //
    // ////////////////
    edm::Handle<LHEEventProduct> lheInfo;
    for (const auto& lheTag : lheTag_) {
      iEvent.getByToken(lheTag, lheInfo);
      if (lheInfo.isValid()) {
        break;
      }
    }

    if (MC_ and lheInfo.isValid()) {
       int index_scale=0;
       int index_pdf=0;

       double normWeight = lheInfo->originalXWGTUP();
       std::vector<gen::WeightsInfo> weights = lheInfo->weights();
       for (const auto& weight: weights)
       {
           const std::string& s = weight.id;

           if (!s.empty() && std::all_of(s.begin(), s.end(), ::isdigit)) {
              int id = std::stoi(s);

	      if (id >= 1001 && id <= 1009){ 
	         scale_weight[index_scale]=weight.wgt/normWeight;
	         index_scale++;
	      }
              else if (id>=2001 and id<=2100){ 
                 pdf_weight[index_pdf]=weight.wgt/normWeight;
                 index_pdf++;
              }
	  }
       }
    }

    ///////////////
    // MET filters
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

       //FIXME need to rerun Flag_ecalBadCalibFilter for 2022 and 2023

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

    Handle<TriggerResults> triggerBitsH;
    iEvent.getByToken(triggerToken_, triggerBitsH);

    Handle<std::vector<pat::TriggerObjectStandAlone>> triggerObjects;
    iEvent.getByToken(triggerObjectsToken_, triggerObjects);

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

    }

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
    pv_z = PV.position().Z();

    gentop_pt=-1;
    genantitop_pt=-1;
    gentop_eta=99;
    genantitop_eta=99;
    gentop_phi=99;
    genantitop_phi=99;
    is_DYtauetaumu=0;
    is_ZG=0;
    bool is_taue=false;
    bool is_taumu=false;
    bool is_22fromq=false;
    bool is_23fromq=false;
    if (MC_){
       Handle<GenParticleCollection> pruned;
       iEvent.getByToken(prunedGenToken_,pruned);
       for (size_t i = 0; i < pruned->size(); ++i) {
           const GenParticle &p = (*pruned)[i];
           const Candidate * mom = p.mother();
	   //if (fabs(p.pdgId())<2000) std::cout<<p.pdgId()<<" "<<mom->pdgId()<<" "<<p.pt()<<std::endl;
	   if (fabs(p.pdgId())==22 and fabs(mom->pdgId())==23) is_ZG=1;
           if (fabs(p.pdgId())==22 and (fabs(mom->pdgId())<6 or fabs(mom->pdgId())==21)) is_22fromq=true;
           if (fabs(p.pdgId())==23 and (fabs(mom->pdgId())<6 or fabs(mom->pdgId())==21)) is_23fromq=true;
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
	   if (fabs(p.pdgId())==11 and fabs(mom->pdgId())==15) is_taue=true;
           if (fabs(p.pdgId())==13 and fabs(mom->pdgId())==15) is_taumu=true;
       }
    }
    if (is_22fromq && is_23fromq) is_ZG=1;
    if (is_taue && is_taumu) is_DYtauetaumu=1;

    ////////////////////
    // dressed leptons 
    ////////////////////
    fid_ntracks=0;
    for (int l = 0; l<4; ++l){
       dressed_pdgId[l]=0;
       dressed_pt[l]=0;
       dressed_eta[l]=-10;
       dressed_phi[l]=-10;
    }
    if (MC_){
        int k=0;
        edm::Handle<reco::GenParticleCollection> prunedH;
        iEvent.getByToken(prunedGenToken_, prunedH);

        edm::Handle<edm::View<pat::PackedGenParticle>> packedH;
        iEvent.getByToken(packedgenToken_, packedH);

        std::vector<math::XYZTLorentzVector> dressedElectrons;
        std::vector<math::XYZTLorentzVector> dressedMuons;

        for (const auto& gp : *prunedH) {

            const int pdgId = gp.pdgId();

            // only electrons and muons
            if (fabs(pdgId) != 11 && fabs(pdgId) != 13)
                continue;

            // keep prompt final-state leptons
            // (includes direct prompt tau decay products if needed)
            if (!(gp.isPromptFinalState() ||
                  gp.isDirectPromptTauDecayProductFinalState()))
                continue;

            // initialize dressed four-vector with the bare lepton
            math::XYZTLorentzVector dressedP4 = gp.p4();

            // loop over stable packed gen particles to collect photons
            for (const auto& pg : *packedH) {

                // photons only
                if (pg.pdgId() != 22)
                    continue;

                // stable only
                if (pg.status() != 1)
                    continue;

                // prompt photons only (avoid hadron-decay photons)
                if (!pg.isPromptFinalState())
                    continue;

                // dress if inside cone
                const double dR = reco::deltaR(
                    gp.eta(), gp.phi(),
                    pg.eta(), pg.phi()
                );

                if (dR < 0.1)
                    dressedP4 += pg.p4();
            }

            // store dressed leptons
            if (fabs(pdgId) == 11)
                dressedElectrons.push_back(dressedP4);

            if (fabs(pdgId) == 13)
                dressedMuons.push_back(dressedP4);

            //if (fabs(pdgId) == 13 or fabs(pdgId) == 11) cout<<pdgId<<" "<<dressedP4.pt()<<" "<<dressedP4.eta()<<endl;
            if (k<4 and (fabs(pdgId) == 13 or fabs(pdgId) == 11)){
               dressed_pdgId[k]=pdgId;
               dressed_pt[k]=dressedP4.pt();
               dressed_eta[k]=dressedP4.eta();
               dressed_phi[k]=dressedP4.phi();
               ++k;
            }
        }
        for (const auto& pg : *packedH) {
            if (pg.charge() == 0) continue;
            if (pg.pt() <= 0.5) continue;
            if (std::abs(pg.eta()) >= 2.5) continue;
            if (pg.status() != 1) continue;

            bool overlapsLepton = false;

            // check dressed electrons
            for (const auto& ele : dressedElectrons) {
                if (reco::deltaR(pg.eta(), pg.phi(), ele.eta(), ele.phi()) < 0.02) {
                    overlapsLepton = true;
                    break;
                }
            }

            // check dressed muons
            if (!overlapsLepton) {
                for (const auto& mu : dressedMuons) {
                    if (reco::deltaR(pg.eta(), pg.phi(), mu.eta(), mu.phi()) < 0.02) {
                        overlapsLepton = true;
                        break;
                    }
                }
            }

            if (overlapsLepton) continue;

            fid_ntracks++;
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
        float iso=(mu.pfIsolationR04().sumChargedHadronPt + TMath::Max(mu.pfIsolationR04().sumNeutralHadronEt + mu.pfIsolationR04().sumPhotonEt - mu.pfIsolationR04().sumPUPt/2,float(0.0)))/mu.pt();
        if (iso>0.4) continue;//new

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

        mu_emutrghigh[n_mu] = mu.triggered("HLT_Mu23_TrkIsoVVL_Ele12_CaloIdL_TrackIdL_IsoVL_DZ_v*") or mu.triggered("HLT_Mu23_TrkIsoVVL_Ele12_CaloIdL_TrackIdL_IsoVL_v*");
        mu_emutrglow[n_mu] = mu.triggered("HLT_Mu8_TrkIsoVVL_Ele23_CaloIdL_TrackIdL_IsoVL_DZ_v*") or mu.triggered("HLT_Mu8_TrkIsoVVL_Ele23_CaloIdL_TrackIdL_IsoVL_v*") or mu.triggered("HLT_Mu12_TrkIsoVVL_Ele23_CaloIdL_TrackIdL_IsoVL_DZ_v*");
        mu_doublemutrg[n_mu] = mu.triggered("HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_DZ_Mass3p8_v*") or mu.triggered("HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_DZ_Mass8_v*");
	if (year_==2016) mu_doublemutrg[n_mu] = mu.triggered("HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_DZ_v*") or mu.triggered("HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_v*") or mu.triggered("HLT_Mu17_TrkIsoVVL_TkMu8_TrkIsoVVL_DZ_v*") or mu.triggered("HLT_Mu17_TrkIsoVVL_TkMu8_TrkIsoVVL_v*") or mu.triggered("HLT_TkMu17_TrkIsoVVL_TkMu8_TrkIsoVVL_DZ_v*") or mu.triggered("HLT_TkMu17_TrkIsoVVL_TkMu8_TrkIsoVVL_v*");
	else if (year_==2018) mu_doublemutrg[n_mu] = mu.triggered("HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_DZ_Mass3p8_v*");
        mu_singlemutrg[n_mu] = mu.triggered("HLT_IsoMu24_v*");
        if (year_==2016) mu_singlemutrg[n_mu] = mu.triggered("HLT_IsoMu24_v*") or mu.triggered("HLT_IsoTkMu24_v*");
        else if (year_==2017) mu.triggered("HLT_IsoMu27_v*");

        mu_pfiso[n_mu] = mu.passed(reco::Muon::PFIsoTight);
        mu_rawiso[n_mu] = (mu.pfIsolationR04().sumChargedHadronPt + TMath::Max(mu.pfIsolationR04().sumNeutralHadronEt + mu.pfIsolationR04().sumPhotonEt - mu.pfIsolationR04().sumPUPt/2,float(0.0)))/mu.pt();
        
        n_mu ++;
        if(n_mu==5) break;
    }

    if(n_mu<2) return;
    h_step->Fill(4);

    vector<TLorentzVector> selected_muons;
    for (unsigned int k=0; k<n_mu; ++k){
	TLorentzVector tmp_mu;
        tmp_mu.SetPtEtaPhiM(mu_pt[k],mu_eta[k],mu_phi[k],0.105);
        selected_muons.push_back(tmp_mu);
    }

    bool has_SSmumu=false;
    for (unsigned int k=0; k<n_mu-1; ++k){
      for (unsigned int l=k+1; l<n_mu; ++l){
         if (mu_charge[k]*mu_charge[l]>0) has_SSmumu=true;
      }
    }
    if (!has_SSmumu) return;

    bool has_pt17=false;
    for (unsigned int k=0; k<n_mu; ++k){
      if (mu_pt[k]>=17) has_pt17=true;
    }
    if (!has_pt17) return;


    //if (n_mu==2 and (mu_pt[0]<17 or mu_pt[1]<17)) return; //new
    h_step->Fill(5);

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
	if (el.gsfTrack()->hitPattern().numberOfLostHits(reco::HitPattern::MISSING_INNER_HITS)>1) continue; //at most one missing hit 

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
           el_MVAIDisoWP90[n_el]=el.electronID("mvaEleID-Fall17-iso-V2-wp90");
	}

        el_sieie[n_el]=el.full5x5_sigmaIetaIeta();
        el_eInvMinusPInv[n_el] = (1-el.eSuperClusterOverP())/el.ecalEnergy();
        el_hoe[n_el] = el.hadronicOverEm();

        bool isMatched_low = false;
        bool isMatched_high = false;
        for (auto obj : *triggerObjects) {
            obj.unpackPathNames(triggerNames);
            for (const auto& pathName : obj.pathNames()) {
                if (pathName.find("HLT_Mu23_TrkIsoVVL_Ele12_CaloIdL_TrackIdL_IsoVL") != std::string::npos) {
                    if (!obj.hasPathName(pathName, true, true)) continue;
                    if (reco::deltaR(el.eta(), el.phi(), obj.eta(), obj.phi()) < 0.1) {
                        isMatched_low = true;
                        break;
                    }
                }
                if (pathName.find("HLT_Mu8_TrkIsoVVL_Ele23_CaloIdL_TrackIdL_IsoVL") != std::string::npos or pathName.find("HLT_Mu12_TrkIsoVVL_Ele23_CaloIdL_TrackIdL_IsoVL_DZ_") != std::string::npos) {
                    if (!obj.hasPathName(pathName, true, true)) continue;
                    if (reco::deltaR(el.eta(), el.phi(), obj.eta(), obj.phi()) < 0.1) {
                        isMatched_high = true;
                        break;
                    }
                }
            }
        }
        el_emutrglow[n_el] = isMatched_low;
        el_emutrghigh[n_el] = isMatched_high;

        n_el ++;
        if(n_el==5) break;
    }

    h_step->Fill(6);

    //////////
    // tracks
    //////////

    Handle<pat::PackedCandidateCollection> pfs;
    iEvent.getByToken(pfToken_, pfs);

    // packedGenParticles collection
    Handle<edm::View<pat::PackedGenParticle>> gp_handle;
    iEvent.getByToken( packedgenToken_, gp_handle );

    Handle<GenParticleCollection> pruned;
    iEvent.getByToken(prunedGenToken_,pruned);

    TLorentzVector p4trkfit5_all; p4trkfit5_all.SetPtEtaPhiM(0.0,0.0,0.0,0.0);
    TLorentzVector p4trkfit5_HS; p4trkfit5_HS.SetPtEtaPhiM(0.0,0.0,0.0,0.0);
    TLorentzVector p4trkfit5_PU; p4trkfit5_PU.SetPtEtaPhiM(0.0,0.0,0.0,0.0);
    TLorentzVector p4trkfit5_signal; p4trkfit5_signal.SetPtEtaPhiM(0.0,0.0,0.0,0.0);
    ntrk_prompt = 0;
    ntrk_nonprompt = 0;
    ntrk_all = 0;
    ntrk_HS = 0;
    ntrk_PU = 0;
    ntrk_signal=0;
    ntrkfit5_all = 0;
    ntrkfit5_HS = 0;
    ntrkfit5_PU = 0;
    ntrkfit5_signal=0;
    ntrkfit4_all = 0;
    ntrkfit4_HS = 0;
    ntrkfit4_PU = 0;
    ntrkfit4_signal=0;
    qtrkfit5_all = 0;
    qtrkfit5_HS = 0;
    qtrkfit5_PU = 0;
    qtrkfit5_signal=0;
    qtrkfit4_all = 0;
    qtrkfit4_HS = 0;
    qtrkfit4_PU = 0;
    qtrkfit4_signal=0;

    float mumu_dz=(mu_dz[0]+mu_dz[1])/2;
    TLorentzVector my_mu1; my_mu1.SetPtEtaPhiM(mu_pt[0],mu_eta[0],mu_phi[0],0.);
    TLorentzVector my_mu2; my_mu2.SetPtEtaPhiM(mu_pt[1],mu_eta[1],mu_phi[1],0.);

    const pat::PackedCandidate* pf1 = nullptr;
    const pat::PackedCandidate* pf2 = nullptr;

    int pv1=-1; int pv2=-1;
    bool found1=false;
    bool found2=false;
    for(size_t i = 0; i < pfs->size(); i++) {
       const pat::PackedCandidate & pf = (*pfs)[i];
       if (!std::isnan(pf.phi()) and pf.charge()!=0){
          TLorentzVector recotk; recotk.SetPtEtaPhiM(pf.pt(),pf.eta(),pf.phi(),0);
          if (fabs(pf.pt()-my_mu2.Pt())/my_mu2.Pt()<0.1 and my_mu2.DeltaR(recotk)<0.002) {pf2=&((*pfs)[i]); found2=true;}
          if (fabs(pf.pt()-my_mu1.Pt())/my_mu1.Pt()<0.1 and my_mu1.DeltaR(recotk)<0.002) {pf1=&((*pfs)[i]); found1=true;}
       }
    }
    if (found1) pv1 = associatedPVIndex(*pf1, *vertices);
    if (found2) pv2 = associatedPVIndex(*pf2, *vertices);
    if (found1 and found2 and pv1!=pv2) return;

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

    for (int i = 0; i<4; ++i){ // initialize individual tracks
       trkPU_pt[i] = 0.0;
       trkPU_eta[i] = 99.0;
       trkPU_phi[i] = 99.0;
       trkPU_q[i] = 0;

       trkHS_pt[i] = 0.0;
       trkHS_eta[i] = 99.0;
       trkHS_phi[i] = 99.0;
       trkHS_q[i] = 0;

       trksignal_pt[i] = 0.0;
       trksignal_eta[i] = 99.0;
       trksignal_phi[i] = 99.0;
       trksignal_q[i] = 0;

       trkall_pt[i] = 0.0;
       trkall_eta[i] = 99.0;
       trkall_phi[i] = 99.0;
       trkall_q[i] = 0;
    }

    for(size_t i = 0; i < pfs->size(); i++) {

       const pat::PackedCandidate & pf = (*pfs)[i];

       bool isMatchedToGen=false;
       bool isMatchedToEM=false;
       bool isMatchedTo4L=false;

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
          if (pruned.isValid()){
             for (size_t k = 0; k < pruned->size(); ++k) {
                const GenParticle &p = (*pruned)[k];
                TLorentzVector genp;
                genp.SetPtEtaPhiM(p.pt(),p.eta(),p.phi(),0);
                if (p.status()==1 and (fabs(p.pdgId())==11 or fabs(p.pdgId())==13) and recotk.DeltaR(genp)<0.1 and (fabs(recotk.Pt()-genp.Pt())/recotk.Pt())<0.5){
                   isMatchedTo4L=true;
                }
             }
          }

          if (fabs(pf.pt()-my_mu2.Pt())/my_mu2.Pt()<0.1 and my_mu2.DeltaR(recotk)<0.002) {isMatchedToEM=true;}
          if (fabs(pf.pt()-my_mu1.Pt())/my_mu1.Pt()<0.1 and my_mu1.DeltaR(recotk)<0.002) {isMatchedToEM=true;}

          if(!pf.hasTrackDetails()) continue;
	  if (!isMatchedToEM and fabs(pf.dz(PV.position())-mumu_dz)<0.05 and pf.pt()>0.5 and fabs(pf.eta())<2.5){
             if (fabs(pf.dz(PV.position())-mumu_dz)<0.05 && fabs(pf.dxy(PV.position()))<0.02) ntrk_prompt++;
             if (fabs(pf.dz(PV.position())-mumu_dz)<0.05 && fabs(pf.dxy(PV.position()))>0.02) ntrk_nonprompt++;
	     if (fabs(pf.dz(PV.position())-mumu_dz)<0.05) ntrk_all++;
             if (fabs(pf.dz(PV.position())-mumu_dz)<0.05 and isMatchedToGen) ntrk_HS++;
             if (fabs(pf.dz(PV.position())-mumu_dz)<0.05 and !isMatchedToGen) ntrk_PU++;
             if (fabs(pf.dz(PV.position())-mumu_dz)<0.05 and isMatchedTo4L) ntrk_signal++;
	  }
          int pv = associatedPVIndex(pf, *vertices);
          if (pv==pv1 and !isMatchedToEM and pf.pt()>0.5 and fabs(pf.eta())<2.5){
             if (pf.pvAssociationQuality()>=5){
		TLorentzVector tmp; tmp.SetPtEtaPhiM(pf.pt(),pf.eta(),pf.phi(),0.);
                ntrkfit5_all++;
                qtrkfit5_all = qtrkfit5_all + pf.charge();
		p4trkfit5_all = p4trkfit5_all + tmp;
		if (trkall_pt[0]<0.1){ trkall_pt[0]=pf.pt(); trkall_eta[0]=pf.eta(); trkall_phi[0]=pf.phi(); trkall_q[0]=pf.charge();}
		else if (trkall_pt[1]<0.1){ trkall_pt[1]=pf.pt(); trkall_eta[1]=pf.eta(); trkall_phi[1]=pf.phi(); trkall_q[1]=pf.charge();}
		else if (trkall_pt[2]<0.1){ trkall_pt[2]=pf.pt(); trkall_eta[2]=pf.eta(); trkall_phi[2]=pf.phi(); trkall_q[2]=pf.charge();}
		else if (trkall_pt[3]<0.1){ trkall_pt[3]=pf.pt(); trkall_eta[3]=pf.eta(); trkall_phi[3]=pf.phi(); trkall_q[3]=pf.charge();}

                if (isMatchedToGen){ 
		   ntrkfit5_HS++; 
		   qtrkfit5_HS = qtrkfit5_HS + pf.charge(); 
		   p4trkfit5_HS = p4trkfit5_HS + tmp;
		   if (trkHS_pt[0]<0.1){ trkHS_pt[0]=pf.pt(); trkHS_eta[0]=pf.eta(); trkHS_phi[0]=pf.phi(); trkHS_q[0]=pf.charge();}
                   else if (trkHS_pt[1]<0.1){ trkHS_pt[1]=pf.pt(); trkHS_eta[1]=pf.eta(); trkHS_phi[1]=pf.phi(); trkHS_q[1]=pf.charge();}
                   else if (trkHS_pt[2]<0.1){ trkHS_pt[2]=pf.pt(); trkHS_eta[2]=pf.eta(); trkHS_phi[2]=pf.phi(); trkHS_q[2]=pf.charge();}
                   else if (trkHS_pt[3]<0.1){ trkHS_pt[3]=pf.pt(); trkHS_eta[3]=pf.eta(); trkHS_phi[3]=pf.phi(); trkHS_q[3]=pf.charge();}
		}

                if (!isMatchedToGen){ 
		   ntrkfit5_PU++; 
		   qtrkfit5_PU = qtrkfit5_PU + pf.charge(); 
		   p4trkfit5_PU = p4trkfit5_PU + tmp;
		   if (trkPU_pt[0]<0.1){ trkPU_pt[0]=pf.pt(); trkPU_eta[0]=pf.eta(); trkPU_phi[0]=pf.phi(); trkPU_q[0]=pf.charge();}
                   else if (trkPU_pt[1]<0.1){ trkPU_pt[1]=pf.pt(); trkPU_eta[1]=pf.eta(); trkPU_phi[1]=pf.phi(); trkPU_q[1]=pf.charge();}
                   else if (trkPU_pt[2]<0.1){ trkPU_pt[2]=pf.pt(); trkPU_eta[2]=pf.eta(); trkPU_phi[2]=pf.phi(); trkPU_q[2]=pf.charge();}
                   else if (trkPU_pt[3]<0.1){ trkPU_pt[3]=pf.pt(); trkPU_eta[3]=pf.eta(); trkPU_phi[3]=pf.phi(); trkPU_q[3]=pf.charge();}
		}

                if (isMatchedTo4L){ 
		   ntrkfit5_signal++; 
		   qtrkfit5_signal = qtrkfit5_signal + pf.charge(); 
		   p4trkfit5_signal = p4trkfit5_signal + tmp;
		   if (trksignal_pt[0]<0.1){ trksignal_pt[0]=pf.pt(); trksignal_eta[0]=pf.eta(); trksignal_phi[0]=pf.phi(); trksignal_q[0]=pf.charge();}
                   else if (trksignal_pt[1]<0.1){ trksignal_pt[1]=pf.pt(); trksignal_eta[1]=pf.eta(); trksignal_phi[1]=pf.phi(); trksignal_q[1]=pf.charge();}
                   else if (trksignal_pt[2]<0.1){ trksignal_pt[2]=pf.pt(); trksignal_eta[2]=pf.eta(); trksignal_phi[2]=pf.phi(); trksignal_q[2]=pf.charge();}
                   else if (trksignal_pt[3]<0.1){ trksignal_pt[3]=pf.pt(); trksignal_eta[3]=pf.eta(); trksignal_phi[3]=pf.phi(); trksignal_q[3]=pf.charge();}
		}

             }
             if (pf.pvAssociationQuality()>=4){
                ntrkfit4_all++;
                qtrkfit4_all = qtrkfit4_all + pf.charge();
                if (isMatchedToGen){ ntrkfit4_HS++; qtrkfit4_HS = qtrkfit4_HS + pf.charge();}
                if (!isMatchedToGen){ ntrkfit4_PU++; qtrkfit4_PU = qtrkfit4_PU + pf.charge();}
                if (isMatchedTo4L){ ntrkfit4_signal++; qtrkfit4_signal = qtrkfit4_signal + pf.charge();}
             }
          }
       }
    }
    pttrkfit5_all = p4trkfit5_all.Pt();
    etatrkfit5_all = p4trkfit5_all.Eta();
    phitrkfit5_all = p4trkfit5_all.Phi();
    pttrkfit5_signal = p4trkfit5_signal.Pt();
    etatrkfit5_signal = p4trkfit5_signal.Eta();
    phitrkfit5_signal = p4trkfit5_signal.Phi();
    pttrkfit5_PU = p4trkfit5_PU.Pt();
    etatrkfit5_PU = p4trkfit5_PU.Eta();
    phitrkfit5_PU = p4trkfit5_PU.Phi();
    pttrkfit5_HS = p4trkfit5_HS.Pt();
    etatrkfit5_HS = p4trkfit5_HS.Eta();
    phitrkfit5_HS = p4trkfit5_HS.Phi();

    tr->Fill();

}


// ------------ method called once each job just before starting event loop  ------------
void
SSMMAnlzr::beginJob()
{
}

// ------------ method called once each job just after ending the event loop  ------------
void
SSMMAnlzr::endJob()
{
}

// ------------ method fills 'descriptions' with the allowed parameters for the module  ------------
void
SSMMAnlzr::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  //The following says we do not know what parameters are allowed so do no validation
  // Please change this to state exactly what you do use, even if it is no parameters
  edm::ParameterSetDescription desc;
  desc.setUnknown();
  descriptions.addDefault(desc);

}

int SSMMAnlzr::associatedPVIndex(const pat::PackedCandidate& p,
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
DEFINE_FWK_MODULE(SSMMAnlzr);
