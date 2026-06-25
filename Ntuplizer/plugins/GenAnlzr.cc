// -*- C++ -*-
//
// Package:    MyAnalyzer/GenAnlzr
// Class:      GenAnlzr
//
/**\class GenAnlzr GenAnlzr.cc MyAnalyzer/GenAnlzr/plugins/GenAnlzr.cc

 Description: [one line class summary]

 Implementation:
     [Notes on implementation]
*/
//
// Original Author:  Jian Wang
//         Created:  Wed, 28 Jun 2023 09:01:56 GMT
//
//


// system include files
#include <memory>
#include <algorithm>
#include <vector>

// user include files
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/one/EDAnalyzer.h"

#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"

#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "FWCore/Utilities/interface/InputTag.h"

#include "DataFormats/VertexReco/interface/Vertex.h"
#include "DataFormats/VertexReco/interface/VertexFwd.h"
#include "DataFormats/BeamSpot/interface/BeamSpot.h"
#include "DataFormats/PatCandidates/interface/Muon.h"
#include "DataFormats/PatCandidates/interface/Electron.h"
#include "DataFormats/PatCandidates/interface/PackedCandidate.h"
#include "DataFormats/HepMCCandidate/interface/GenParticle.h"
#include "DataFormats/Candidate/interface/Candidate.h"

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

//
// class declaration
//

// If the analyzer does not use TFileService, please remove
// the template argument to the base class so the class inherits
// from  edm::one::EDAnalyzer<>
// This will improve performance in multithreaded jobs.


class GenAnlzr : public edm::one::EDAnalyzer<edm::one::SharedResources>  {
   public:
      explicit GenAnlzr(const edm::ParameterSet&);
      ~GenAnlzr();

      static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);


   private:
      virtual void beginJob() override;
      virtual void analyze(const edm::Event&, const edm::EventSetup&) override;
      virtual void endJob() override;

      // ----------member data ---------------------------
      EDGetTokenT<GenParticleCollection> prunedGenToken_;

      bool MC_;

      TTree *tr;
      TH1F *h_step;

      float pt1;
      float eta1;
      float phi1;
      int q1;
      int pdgid1;
      float pt2;
      float eta2;
      float phi2;
      int q2;
      int pdgid2;
      float pt3;
      float eta3;
      float phi3;
      int q3;
      int pdgid3;
      float pt4;
      float eta4;
      float phi4;
      int q4;
      int pdgid4;

};

//
// constants, enums and typedefs
//

//
// static data member definitions
//

//
// constructors and destructor
//
GenAnlzr::GenAnlzr(const edm::ParameterSet& iConfig)
 :
    prunedGenToken_(consumes<GenParticleCollection>(iConfig.getParameter<InputTag>("pruned")))
{
   //now do what ever initialization is needed

   MC_ = iConfig.getParameter<bool>("MC");

   Service<TFileService> fs;
   h_step = fs->make<TH1F>("step", "", 10, 0, 10);
   tr = fs->make<TTree>("tree_gen", "");
   tr->Branch("pt1", &pt1, "pt1/F");
   tr->Branch("eta1", &eta1, "eta1/F");
   tr->Branch("phi1", &phi1, "phi1/F");
   tr->Branch("q1", &q1, "q1/I");
   tr->Branch("pdgid1", &pdgid1, "pdgid1/I");
   tr->Branch("pt2", &pt2, "pt2/F");
   tr->Branch("eta2", &eta2, "eta2/F");
   tr->Branch("phi2", &phi2, "phi2/F");
   tr->Branch("q2", &q2, "q2/I");
   tr->Branch("pdgid2", &pdgid2, "pdgid2/I");
   tr->Branch("pt3", &pt3, "pt3/F");
   tr->Branch("eta3", &eta3, "eta3/F");
   tr->Branch("phi3", &phi3, "phi3/F");
   tr->Branch("q3", &q3, "q3/I");
   tr->Branch("pdgid3", &pdgid3, "pdgid3/I");
   tr->Branch("pt4", &pt4, "pt4/F");
   tr->Branch("eta4", &eta4, "eta4/F");
   tr->Branch("phi4", &phi4, "phi4/F");
   tr->Branch("q4", &q4, "q4/I");
   tr->Branch("pdgid4", &pdgid4, "pdgid4/I");

}


GenAnlzr::~GenAnlzr()
{

   // do anything here that needs to be done at desctruction time
   // (e.g. close files, deallocate resources etc.)

}


//
// member functions
//

// ------------ method called for each event  ------------
void
GenAnlzr::analyze(const edm::Event& iEvent, const edm::EventSetup& iSetup)
{

    /*TLorentzVector lep1; lep1.SetPtEtaPhiM(0,0,0,0);
    TLorentzVector lep2; lep2.SetPtEtaPhiM(0,0,0,0);
    TLorentzVector lep3; lep3.SetPtEtaPhiM(0,0,0,0);
    TLorentzVector lep4; lep4.SetPtEtaPhiM(0,0,0,0);

    int pdg1=0; int pdg2=0; int pdg3=0; int pdg4=0;

    Handle<GenParticleCollection> pruned;
    iEvent.getByToken(prunedGenToken_,pruned);
    for (size_t i = 0; i < pruned->size(); ++i) {
        const GenParticle &p = (*pruned)[i];
        const Candidate * mom = p.mother();
        if (mom) cout<<p.pdgId()<<"    "<<p.pt()<<"    "<<p.eta()<<" "<<p.phi()<<" "<<p.status()<<" "<<mom->pdgId()<<" ("<<mom->pt()<<", "<<mom->eta()<<", "<<mom->phi()<<")"<<endl;
        else cout<<p.pdgId()<<"    "<<p.pt()<<"    "<<p.eta()<<" "<<p.phi()<<" "<<p.status()<<" no mother"<<endl;
	if (mom and (fabs(p.pdgId())==11 or fabs(p.pdgId())==13) and mom->pdgId()==22){
	   if (p.pt()>lep1.Pt()){ lep1.SetPtEtaPhiM(p.pt(),p.eta(),p.phi(),p.mass()); pdg1=p.pdgId();}
	   else if (lep2.Pt()){ lep2.SetPtEtaPhiM(p.pt(),p.eta(),p.phi(),p.mass()); pdg2=p.pdgId();}
           else if (lep3.Pt()){ lep3.SetPtEtaPhiM(p.pt(),p.eta(),p.phi(),p.mass()); pdg3=p.pdgId();}
           else if (lep4.Pt()){ lep4.SetPtEtaPhiM(p.pt(),p.eta(),p.phi(),p.mass()); pdg4=p.pdgId();}
        }
    }
    cout<<endl;*/

    Handle<GenParticleCollection> pruned;
    iEvent.getByToken(prunedGenToken_, pruned);
    
    std::vector<const GenParticle*> selected;
    
    for (size_t i = 0; i < pruned->size(); ++i) {
        const GenParticle& p = (*pruned)[i];
        const Candidate* mom = p.mother();

        //if (mom) cout<<p.pdgId()<<"    "<<p.pt()<<"    "<<p.eta()<<" "<<p.phi()<<" "<<p.status()<<" "<<mom->pdgId()<<" ("<<mom->pt()<<", "<<mom->eta()<<", "<<mom->phi()<<")"<<endl;
        //else cout<<p.pdgId()<<"    "<<p.pt()<<"    "<<p.eta()<<" "<<p.phi()<<" "<<p.status()<<" no mother"<<endl;
    
        if (mom &&
            (std::abs(p.pdgId()) == 11 || std::abs(p.pdgId()) == 13) &&
            (mom->pdgId() == 22 or std::abs(mom->pdgId()) == 2)) {
            selected.push_back(&p);
        }
    }
    //cout<<endl;
    
    // sort by descending pt
    std::sort(selected.begin(), selected.end(),
              [](const GenParticle* a, const GenParticle* b) {
                  return a->pt() > b->pt();
              });
    
    if (selected.size() >= 4) {
        pt1 = selected[0]->pt();
        pt2 = selected[1]->pt();
        pt3 = selected[2]->pt();
        pt4 = selected[3]->pt();
	eta1 = selected[0]->eta();
        eta2 = selected[1]->eta();
        eta3 = selected[2]->eta();
        eta4 = selected[3]->eta();
	phi1 = selected[0]->phi();
        phi2 = selected[1]->phi();
        phi3 = selected[2]->phi();
        phi4 = selected[3]->phi();
        q1 = selected[0]->charge();
        q2 = selected[1]->charge();
        q3 = selected[2]->charge();
        q4 = selected[3]->charge();
	pdgid1 = selected[0]->pdgId();
        pdgid2 = selected[1]->pdgId();
        pdgid3 = selected[2]->pdgId();
        pdgid4 = selected[3]->pdgId();
    }

    tr->Fill();

}


// ------------ method called once each job just before starting event loop  ------------
void
GenAnlzr::beginJob()
{
}

// ------------ method called once each job just after ending the event loop  ------------
void
GenAnlzr::endJob()
{
}

// ------------ method fills 'descriptions' with the allowed parameters for the module  ------------
void
GenAnlzr::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  //The following says we do not know what parameters are allowed so do no validation
  // Please change this to state exactly what you do use, even if it is no parameters
  edm::ParameterSetDescription desc;
  desc.setUnknown();
  descriptions.addDefault(desc);

  //Specify that only 'tracks' is allowed
  //To use, remove the default given above and uncomment below
  //ParameterSetDescription desc;
  //desc.addUntracked<edm::InputTag>("tracks","ctfWithMaterialTracks");
  //descriptions.addDefault(desc);
}

//define this as a plug-in
DEFINE_FWK_MODULE(GenAnlzr);
