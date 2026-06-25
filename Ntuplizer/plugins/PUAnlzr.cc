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
#include "TH2D.h"
#include <TTree.h>

#include "pu_lookup_tables.h"

using namespace edm;
using namespace reco;
using namespace std;

#include <vector>
#include <unordered_map>
#include <iostream>
#include <regex>

class PUAnlzr : public edm::one::EDAnalyzer<edm::one::SharedResources>  {
   public:
      explicit PUAnlzr(const edm::ParameterSet&);
      ~PUAnlzr();

      static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);
      static double getPUWeight(const std::string year_str, double trueInteractions);

   private:
      virtual void beginJob() override;
      virtual void analyze(const edm::Event&, const edm::EventSetup&) override;
      virtual void endJob() override;

      // ----------member data ---------------------------
      EDGetTokenT<VertexCollection> vtxToken_;
      EDGetTokenT<pat::MuonCollection> muonToken_;
      EDGetTokenT<pat::PackedCandidateCollection> pfToken_;
      EDGetTokenT<TriggerResults> triggerToken_;
      EDGetTokenT<TriggerResults> metfilterToken_;
      EDGetTokenT<GenEventInfoProduct> generatorLabel_;
      EDGetTokenT<std::vector<PileupSummaryInfo>> pileupSummaryToken_;

      TTree *tr;
      TH1F *h_step;
      TH2D *h_z_ntracks;
      TH2D *h_z_ntracks_1mm;

      bool MC_;
      int year_;
      std::string year_str;

};

PUAnlzr::PUAnlzr(const edm::ParameterSet& iConfig)
 :
    vtxToken_(consumes<VertexCollection>(iConfig.getParameter<InputTag>("vertices"))),
    muonToken_(consumes<pat::MuonCollection>(iConfig.getParameter<edm::InputTag>("muons"))),
    pfToken_(consumes<pat::PackedCandidateCollection>(iConfig.getParameter<edm::InputTag>("pfCands"))),
    triggerToken_(consumes<TriggerResults>(iConfig.getParameter<InputTag>("triggerBitsH"))),
    metfilterToken_(consumes<TriggerResults>(iConfig.getParameter<InputTag>("metfilterBitsH"))),
    generatorLabel_(consumes<GenEventInfoProduct>(iConfig.getParameter<InputTag>("generatorLabel"))),
    pileupSummaryToken_(consumes<std::vector<PileupSummaryInfo>>(iConfig.getParameter<InputTag>("pileupInfo")))
{
   //now do what ever initialization is needed

   MC_ = iConfig.getParameter<bool>("MC");
   year_ = iConfig.getParameter<int>("year");
   year_str = iConfig.getParameter<std::string>("year_str");

   Service<TFileService> fs;
   h_step = fs->make<TH1F>("step", "", 10, 0, 10);
   h_z_ntracks = fs->make<TH2D>("h_z_ntracks", "", 350, -10.5, 10.5, 100, 0, 100);
   h_z_ntracks_1mm = fs->make<TH2D>("h_z_ntracks_1mm", "", 210, -10.5, 10.5, 100, 0, 100);

}


PUAnlzr::~PUAnlzr()
{


}


// ------------ method called for each event  ------------
void
PUAnlzr::analyze(const edm::Event& iEvent, const edm::EventSetup& iSetup)
{
    h_step->Fill(0);

    ///////////////
    // MET filters
    //////////////

    if (year_!=2025 and year_!=2026){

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

    double genWeight=1.0;
    if (MC_){
       Handle<GenEventInfoProduct> genEventInfoHandle;
       iEvent.getByToken(generatorLabel_, genEventInfoHandle);
       if (genEventInfoHandle.isValid()) {
         if (genEventInfoHandle->hasBinningValues())
         genWeight = genEventInfoHandle->weight();
       }

    }

    double trueNumInteractions = -1;
    if (MC_) {
       Handle<std::vector<PileupSummaryInfo>> PupInfo;
       iEvent.getByToken(pileupSummaryToken_, PupInfo);

       for (auto PVI : *PupInfo) {
          int BX = PVI.getBunchCrossing();
          if (BX == 0) {
             trueNumInteractions = PVI.getTrueNumInteractions();
             continue;
          }
       }
    }

    double Pileup_trueNumInteractions = trueNumInteractions;
    double puWeight = 1.0;
    if (MC_) puWeight = getPUWeight(year_str, Pileup_trueNumInteractions);
    //std::cout<<genWeight<<" "<<puWeight<<endl;
    //Pileup_puNumInteractions = puNumInteractions;


    //////////
    // HLT
    //////////

    int hlt_isomu24 = 0;
    Handle<TriggerResults> triggerBitsH;
    iEvent.getByToken(triggerToken_, triggerBitsH);

    const TriggerNames &triggerNames = iEvent.triggerNames( *triggerBitsH );
    for (size_t i_hlt = 0; i_hlt != triggerBitsH->size(); ++i_hlt)
    {
      string hltName = triggerNames.triggerName(i_hlt);

      //if(!(hltName.find("HLT_IsoMu24_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_isomu24 = 1;
      //}
      if (year_==2017){
         if(!(hltName.find("HLT_IsoMu27_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_isomu24 = 1;}
      }
      else {
         if(!(hltName.find("HLT_IsoMu24_v") == string::npos)){      if( triggerBitsH->wasrun(i_hlt) && !triggerBitsH->error(i_hlt) && triggerBitsH->accept(i_hlt )) hlt_isomu24 = 1;}
      }

    }

    if (hlt_isomu24==0) return;

    //////////
    // PV
    //////////
    
    Handle<VertexCollection> vertices;
    iEvent.getByToken(vtxToken_, vertices);
    if (vertices->empty()) return; // skip the event if no PV found
    const reco::Vertex &PV = vertices->front();

    //////////
    // muons
    //////////

    Handle<pat::MuonCollection> muons;
    iEvent.getByToken(muonToken_, muons);

    int n_mu = 0;
    TLorentzVector my_mu1; my_mu1.SetPtEtaPhiM(0.0,0.0,0.0,0.0);
    TLorentzVector my_mu2; my_mu2.SetPtEtaPhiM(0.0,0.0,0.0,0.0);
    float dz1=0.0;
    float dz2=0.0;
    int charge1=0;
    int charge2=0;
    for (const pat::Muon &mu : *muons) {
        if( !mu.isMediumMuon() ) continue;
	if (mu.pt()<10) continue;
        float iso=(mu.pfIsolationR04().sumChargedHadronPt + TMath::Max(mu.pfIsolationR04().sumNeutralHadronEt + mu.pfIsolationR04().sumPhotonEt - mu.pfIsolationR04().sumPUPt/2,float(0.0)))/mu.pt();
        if (iso>0.25) continue;

	if (mu.pt()>26 and my_mu1.Pt()<1){ my_mu1.SetPtEtaPhiM(mu.pt(),mu.eta(),mu.phi(),0.105); dz1=mu.innerTrack()->dz(PV.position()); charge1= mu.charge();}
        else if (mu.pt()>20 and my_mu2.Pt()<1){ my_mu2.SetPtEtaPhiM(mu.pt(),mu.eta(),mu.phi(),0.105); dz2=mu.innerTrack()->dz(PV.position()); charge2= mu.charge();}	

        n_mu ++;
    }

    if(n_mu>2) return;
    if (my_mu1.Pt()<26 or my_mu2.Pt()<20) return;
    if (year_==2017 and my_mu1.Pt()<28) return;
    if (fabs((my_mu1+my_mu2).M()-91.0)>15) return;
    if (charge1*charge2>=0) return;
    float avg_dz = 0.5*(dz1+dz2);

    //////////
    // tracks
    //////////

    Handle<pat::PackedCandidateCollection> pfs;
    iEvent.getByToken(pfToken_, pfs);

    /*for(size_t i = 0; i < pfs->size(); i++) {
       const pat::PackedCandidate & pf = (*pfs)[i];
       if (!std::isnan(pf.phi()) and pf.charge()!=0 and fabs(pf.dz(PV.position())-avg_dz)>1.0 and pf.pt()>0.5 and fabs(pf.eta())<2.5){
	       h_z_ntracks -> Fill(genWeight, PV.position().z() + pf.dz(PV.position()));
       }
    }*/
    std::vector<float> trackZs;

    for(size_t i=0; i<pfs->size(); ++i) {
    
        const pat::PackedCandidate &pf = (*pfs)[i];
    
        if(std::isnan(pf.phi())) continue;
        if(pf.charge()==0) continue;
        if(fabs(pf.dz(PV.position())-avg_dz) <= 1.0) continue;
        if(pf.pt() <= 0.5) continue;
        if(fabs(pf.eta()) >= 2.5) continue;
    
        float z = PV.position().z() + pf.dz(PV.position());
    
        trackZs.push_back(z);
    }
    //std::cout<<trackZs<<std::endl;

    std::vector<int> counts(350,0);

    for(float z : trackZs){
	//std::cout<<z<<std::endl;
    
        int iz = int((z + 10.5)/0.06);
    
        if(iz>=0 && iz<350)
            counts[iz]++;
    }
    //std::cout<<std::endl;

    for(int iz=0; iz<350; ++iz){
	float zcenter=-10.5+iz*0.06;
        h_z_ntracks->Fill(zcenter, counts[iz], genWeight*puWeight);
    }

    // 1mm
    std::vector<int> counts_1mm(210,0);

    for(float z_1mm : trackZs){
        int iz_1mm = int((z_1mm + 10.5)/0.10);

        if(iz_1mm>=0 && iz_1mm<210)
            counts_1mm[iz_1mm]++;
    }

    for(int iz_1mm=0; iz_1mm<210; ++iz_1mm){
        float zcenter_1mm=-10.5+iz_1mm*0.10;
        h_z_ntracks_1mm->Fill(zcenter_1mm, counts_1mm[iz_1mm], genWeight*puWeight);
    }

}


// ------------ method called once each job just before starting event loop  ------------
void
PUAnlzr::beginJob()
{
}

// ------------ method called once each job just after ending the event loop  ------------
void
PUAnlzr::endJob()
{
}

// ------------ method fills 'descriptions' with the allowed parameters for the module  ------------
void
PUAnlzr::fillDescriptions(edm::ConfigurationDescriptions& descriptions) {
  //The following says we do not know what parameters are allowed so do no validation
  // Please change this to state exactly what you do use, even if it is no parameters
  edm::ParameterSetDescription desc;
  desc.setUnknown();
  descriptions.addDefault(desc);

}

double PUAnlzr::getPUWeight(const std::string year_str, double trueInteractions)
{
    int idx = std::clamp(
        static_cast<int>(std::round(trueInteractions)),
        0,
        200);

    if (year_str == "2022-preEE")
        return PU::y2022preEE[idx];

    if (year_str == "2022-postEE")
        return PU::y2022postEE[idx];

    if (year_str == "2023-preBPix")
        return PU::y2023preBPix[idx];

    if (year_str == "2023-postBPix")
        return PU::y2023postBPix[idx];

    if (year_str == "2016-preVFP")
        return PU::y2016preVFP[idx];

    if (year_str == "2016-postVFP")
        return PU::y2016postVFP[idx];

    if (year_str == "2017")
        return PU::y2017[idx];

    if (year_str == "2018")
        return PU::y2018[idx];

    if (year_str == "2024")
        return PU::y2024[idx];

    if (year_str == "2025")
        return PU::y2025[idx];

    throw std::runtime_error("Unknown year");
}

//define this as a plug-in
DEFINE_FWK_MODULE(PUAnlzr);
