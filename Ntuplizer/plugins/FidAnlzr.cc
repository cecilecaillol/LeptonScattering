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


class FidAnlzr : public edm::one::EDAnalyzer<edm::one::SharedResources>  {
   public:
      explicit FidAnlzr(const edm::ParameterSet&);
      ~FidAnlzr();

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
      float genWeight=1.0;
      int dressed_pdgId[4];
      float dressed_pt[4], dressed_eta[4], dressed_phi[4];
      int fid_ntracks;

};

FidAnlzr::FidAnlzr(const edm::ParameterSet& iConfig)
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

   MC_ = iConfig.getParameter<bool>("MC");
   year_ = iConfig.getParameter<int>("year");

   Service<TFileService> fs;
   h_step = fs->make<TH1F>("step", "", 10, 0, 10);
   tr = fs->make<TTree>("tree_fid", "");
   tr->Branch("genWeight", &genWeight, "genWeight/F");
   tr->Branch("dressed_pt", &dressed_pt, "dressed_pt[4]/F");
   tr->Branch("dressed_eta", &dressed_eta, "dressed_eta[4]/F");
   tr->Branch("dressed_phi", &dressed_phi, "dressed_phi[4]/F");
   tr->Branch("dressed_pdgId", &dressed_pdgId, "dressed_pdgId[4]/I");
   tr->Branch("fid_ntracks", &fid_ntracks, "fid_ntracks/I");

}


FidAnlzr::~FidAnlzr()
{


}

void
FidAnlzr::analyze(const edm::Event& iEvent, const edm::EventSetup& iSetup)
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

    tr->Fill();
}


// ------------ method called once each job just before starting event loop  ------------
void
FidAnlzr::beginJob()
{
}

// ------------ method called once each job just after ending the event loop  ------------
void
FidAnlzr::endJob()
{
}

// ------------ method fills 'descriptions' with the allowed parameters for the module  ------------
void
FidAnlzr::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  edm::ParameterSetDescription desc;
  desc.setUnknown();
  descriptions.addDefault(desc);

}

int FidAnlzr::associatedPVIndex(const pat::PackedCandidate& p,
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
DEFINE_FWK_MODULE(FidAnlzr);
