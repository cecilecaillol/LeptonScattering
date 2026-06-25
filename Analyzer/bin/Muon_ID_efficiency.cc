#include <TH2F.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <TGraph.h>
#include <TGraphAsymmErrors.h>
#include "TMultiGraph.h"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <utility>
#include <stdio.h>
#include <TF1.h>
#include <TDirectoryFile.h>
#include <TRandom3.h>
#include "TLorentzVector.h"
#include "TString.h"
#include "TLegend.h"
#include "TH1F.h"
#include "TKey.h"
#include "THashList.h"
#include "THStack.h"
#include "TPaveLabel.h"
#include "TFile.h"
#include "TTree.h"
#include "emu_Tree.h"
#include "myHelper.h"

#include "correction.h"
#include <cassert>
#include <filesystem>
#include <iostream>

using namespace std;

namespace fs = filesystem;

double run(const unique_ptr<correction::CorrectionSet> &cset, const string &key,
         const map<string, correction::Variable::Type> &example) {
  correction::Correction::Ref sf = cset->at(key);
  vector<correction::Variable::Type> inputs;
  for (const correction::Variable &input : sf->inputs()) {
    inputs.push_back(example.at(input.name()));
  }
  double result = sf->evaluate(inputs);
  return result;
}

int main(int argc, char** argv) {

    std::string year = *(argv + 1);
    std::string input = *(argv + 2);
    std::string output = *(argv + 3);
    std::string sample = *(argv + 4);
    std::string name = *(argv + 5);

    TFile *f_Double = new TFile(input.c_str());
    cout<<"XXXXXXXXXXXXX "<<input.c_str()<<" XXXXXXXXXXXX"<<endl;
    TTree *arbre = (TTree*) f_Double->Get("demo/tree_mm");

    float ngen=0;
    if (name!="data_obs") {
        TH1F *h_step = (TH1F*) f_Double->Get("demo/step");
	ngen=h_step->GetBinContent(2);
    }
    if (name=="llscat") {
        TH1F *h_step = (TH1F*) f_Double->Get("demo/step");
        ngen=h_step->GetBinContent(1);
    }

    float weight=1.0;
    cout<<"get_xs_weight"<<endl;
    weight=get_xsweight(sample, year, ngen);

    cout.setf(ios::fixed, ios::floatfield);
    cout.precision(10);

    arbre->SetBranchAddress("n_mu", &n_mu);
    arbre->SetBranchAddress("PuppiMET_pt", &PuppiMET_pt);
    arbre->SetBranchAddress("PuppiMET_phi", &PuppiMET_phi);
    arbre->SetBranchAddress("ntrkfit5_HS", &ntrkfit5_HS);
    arbre->SetBranchAddress("ntrkfit5_all", &ntrkfit5_all);
    arbre->SetBranchAddress("ntrkfit5_PU", &ntrkfit5_PU);
    arbre->SetBranchAddress("ntrkfit4_HS", &ntrkfit4_HS);
    arbre->SetBranchAddress("ntrkfit4_all", &ntrkfit4_all);
    arbre->SetBranchAddress("ntrkfit4_PU", &ntrkfit4_PU);

    arbre->SetBranchAddress("mu_sip2d", &mu_sip2d);
    arbre->SetBranchAddress("mu_pv", &mu_pv);
    arbre->SetBranchAddress("mu_associationQuality", &mu_associationQuality);
    arbre->SetBranchAddress("mu_charge", &mu_charge);
    arbre->SetBranchAddress("mu_tight", &mu_tight);
    arbre->SetBranchAddress("mu_genPart", &mu_genPart);
    arbre->SetBranchAddress("mu_rawiso", &mu_rawiso);
   arbre->SetBranchAddress("mu_pt", &mu_pt);
   arbre->SetBranchAddress("mu_eta", &mu_eta);
   arbre->SetBranchAddress("mu_phi", &mu_phi);
   arbre->SetBranchAddress("mu_pfiso", &mu_pfiso);
   arbre->SetBranchAddress("mu_dz", &mu_dz);
   arbre->SetBranchAddress("mu_dxy", &mu_dxy);
   arbre->SetBranchAddress("genWeight", &genWeight);
   arbre->SetBranchAddress("gentop_pt", &gentop_pt);
   arbre->SetBranchAddress("genantitop_pt", &genantitop_pt);
   arbre->SetBranchAddress("gentop_eta", &gentop_eta);
   arbre->SetBranchAddress("genantitop_eta", &genantitop_eta);
   arbre->SetBranchAddress("gentop_phi", &gentop_phi);
   arbre->SetBranchAddress("genantitop_phi", &genantitop_phi);
   arbre->SetBranchAddress("Pileup_trueNumInteractions", &Pileup_trueNumInteractions);

   arbre->SetCacheSize(50*1024*1024);
   arbre->AddBranchToCache("*");
   
   float bins_pt[] = {5,10,20,30,40,50,60,80,100,1000};
   float bins_eta[] = {-2.4,-2.1,-1.8,-1.5,-1.2,-0.9,-0.6,-0.3,0.0,0.3,0.6,0.9,1.2,1.5,1.8,2.1,2.4};
   
   int  binnum_pt = sizeof(bins_pt)/sizeof(Float_t) - 1;
   int  binnum_eta = sizeof(bins_eta)/sizeof(Float_t) - 1;

   TH2F* h_num_medium = new TH2F("h_num_medium","h_num_medium",binnum_eta,bins_eta,binnum_pt,bins_pt); h_num_medium->Sumw2();
   TH2F* h_den_medium = new TH2F("h_den_medium","h_den_medium",binnum_eta,bins_eta,binnum_pt,bins_pt); h_den_medium->Sumw2();
   TH2F* h_num_tight = new TH2F("h_num_tight","h_num_tight",binnum_eta,bins_eta,binnum_pt,bins_pt); h_num_tight->Sumw2();
   TH2F* h_den_tight = new TH2F("h_den_tight","h_den_tight",binnum_eta,bins_eta,binnum_pt,bins_pt); h_den_tight->Sumw2();

   TH1F* h_mll_num = new TH1F("h_mll_num","h_mll_num",30,75,105); h_mll_num->Sumw2();
   TH1F* h_mll_den = new TH1F("h_mll_den","h_mll_den",30,75,105); h_mll_den->Sumw2();

   fs::path fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run3-24CDEReprocessingFGHIPrompt-Summer24-NanoAODv15/2026-04-28/muon_Z.json.gz";
   if (year=="2022-preEE") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run3-22CDSep23-Summer22-NanoAODv12/2026-04-28/muon_Z.json.gz";
   else if (year=="2022-postEE") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run3-22EFGSep23-Summer22EE-NanoAODv12/2026-04-28/muon_Z.json.gz";
   else if (year=="2023-preBPix") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run3-23CSep23-Summer23-NanoAODv12/2026-04-28/muon_Z.json.gz";
   else if (year=="2023-postBPix") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run3-23DSep23-Summer23BPix-NanoAODv12/2026-04-28/muon_Z.json.gz";
   else if (year=="2018") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run2-2018-UL-NanoAODv9/2024-07-02/muon_Z.json.gz";
   else if (year=="2017") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run2-2017-UL-NanoAODv9/2024-07-02/muon_Z.json.gz";
   else if (year=="2016-preVFP") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run2-2016preVFP-UL-NanoAODv9/2024-07-02/muon_Z.json.gz";
   else if (year=="2016-postVFP") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run2-2016postVFP-UL-NanoAODv9/2024-07-02/muon_Z.json.gz";
   else if (year=="2025") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run3-25Prompt-Summer24-NanoAODv15/2026-04-28/muon_Z.json.gz";
   else if (year=="2026") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run3-25Prompt-Summer24-NanoAODv15/2026-04-28/muon_Z.json.gz";
   cout << "Loading JSON file: " << fname_muon << endl;
   assert(fs::exists(fname_muon));
   unique_ptr<correction::CorrectionSet> cset_muon =correction::CorrectionSet::from_file(fname_muon.string());

   fs::path fname_lumi = "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run3-24CDEReprocessingFGHIPrompt-Summer24-NanoAODv15/2026-04-15/puWeights_CDEFGHI.json.gz";
   if (year=="2022-preEE") fname_lumi = "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run3-22CDSep23-Summer22-NanoAODv12/2024-01-31/puWeights.json.gz";
   else if (year=="2022-postEE") fname_lumi = "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run3-22EFGSep23-Summer22EE-NanoAODv12/2024-01-31/puWeights.json.gz";
   else if (year=="2023-preBPix") fname_lumi = "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run3-23CSep23-Summer23-NanoAODv12/2024-01-31/puWeights.json.gz";
   else if (year=="2023-postBPix") fname_lumi = "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run3-23DSep23-Summer23BPix-NanoAODv12/2024-01-31/puWeights.json.gz";
   else if (year=="2018") fname_lumi = "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run2-2018-UL-NanoAODv9/2021-09-10/puWeights.json.gz";
   else if (year=="2017") fname_lumi = "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run2-2017-UL-NanoAODv9/2021-09-10/puWeights.json.gz";
   else if (year=="2016-preVFP") fname_lumi = "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run2-2016preVFP-UL-NanoAODv9/2021-09-10/puWeights.json.gz";
   else if (year=="2016-postVFP") fname_lumi = "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run2-2016postVFP-UL-NanoAODv9/2021-09-10/puWeights.json.gz";
   else if (year=="2025") fname_lumi = "/afs/cern.ch/work/c/ccaillol/LeptonScatteringRun3/CMSSW_15_0_2/src/LeptonScattering/Analyzer/Guillelmo_puweights_2025.json.gz";
   else if (year=="2026") fname_lumi = "/afs/cern.ch/work/c/ccaillol/LeptonScatteringRun3/CMSSW_15_0_2/src/LeptonScattering/Analyzer/Guillelmo_puweights_2025.json.gz";
   cout << "Loading JSON file: " << fname_lumi << endl;
   assert(fs::exists(fname_lumi));
   unique_ptr<correction::CorrectionSet> cset_lumi =correction::CorrectionSet::from_file(fname_lumi.string());

   map<string, correction::Variable::Type> sf_muID{
      {"eta", 1.1},
      {"pt", 34.0},
      {"scale_factors", "nominal"},
   };

   map<string, correction::Variable::Type> sf_lumi{
      {"NumTrueInteractions", 30},
      {"weights", "nominal"},
   };

   float max_mu_sip2d_tight=2.0;
   float max_mu_sip2d_loose=4.0;

   Int_t nentries_wtn = (Int_t) arbre->GetEntries();

   for (Int_t i = 0; i < nentries_wtn; i++) {
	//arbre->LoadTree(i);
        //arbre->GetEntry(i);
        Long64_t centry = arbre->LoadTree(i);
        if (centry < 0) break;
        arbre->GetEntry(i);
        if (i % 10000 == 0) fprintf(stdout, "\r  Processed events: %8d of %8d ", i, nentries_wtn);
        fflush(stdout);

	TLorentzVector my_mu1;
	my_mu1.SetPtEtaPhiM(mu_pt[0], mu_eta[0], mu_phi[0], 0.105);
        TLorentzVector my_mu2;
        my_mu2.SetPtEtaPhiM(mu_pt[1], mu_eta[1], mu_phi[1], 0.105);
	if (my_mu1.DeltaR(my_mu2)<0.5) continue;
	if (fabs((my_mu1+my_mu2).M()-90.15)>15) continue;
	if (mu_charge[0]*mu_charge[1]>0) continue;
        if (mu_pv[0]!=mu_pv[1]) continue;
	if (my_mu1.Pt()<26 and my_mu2.Pt()<26) continue;
	if (fabs(my_mu1.Eta())>2.4 or fabs(my_mu2.Eta())>2.4) continue;

	// Block ID/iso/charge
	bool is_mu1_POGtight=(mu_rawiso[0]<0.15 and mu_associationQuality[0]>=7);
	bool is_mu2_POGtight=(mu_rawiso[1]<0.15 and mu_associationQuality[1]>=7);
	bool is_mu1_customtight=(mu_associationQuality[0]>=7 and mu_sip2d[0]<max_mu_sip2d_tight);
        bool is_mu2_customtight=(mu_associationQuality[1]>=7 and mu_sip2d[1]<max_mu_sip2d_tight);

	bool is_mu1_POGmedium=(mu_rawiso[0]<0.25 and mu_associationQuality[0]>=7);
        bool is_mu2_POGmedium=(mu_rawiso[1]<0.25 and mu_associationQuality[1]>=7);
        bool is_mu1_custommedium=(mu_associationQuality[0]>=7 and mu_sip2d[0]<max_mu_sip2d_loose);
        bool is_mu2_custommedium=(mu_associationQuality[1]>=7 and mu_sip2d[1]<max_mu_sip2d_loose);

        // Block weights
        float aweight=1.0;
        if (name!="data_obs"){
           sf_muID["pt"] = TMath::Max(15.0,my_mu1.Pt());
           sf_muID["eta"] = my_mu1.Eta();
           aweight *= run(cset_muon, "NUM_MediumID_DEN_TrackerMuons", sf_muID);
           if (year=="2024" or year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2025" or year=="2026") aweight *= run(cset_muon, "NUM_TightPFIso_DEN_MediumID", sf_muID);
	   else if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_muon, "NUM_TightRelIso_DEN_MediumID", sf_muID);

           sf_muID["pt"] = TMath::Max(15.0,my_mu2.Pt());
           sf_muID["eta"] = my_mu2.Eta();
           aweight *= run(cset_muon, "NUM_MediumID_DEN_TrackerMuons", sf_muID);
           if (year=="2024" or year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2025" or year=="2026") aweight *= run(cset_muon, "NUM_LoosePFIso_DEN_MediumID", sf_muID);
	   else if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_muon, "NUM_LooseRelIso_DEN_MediumID", sf_muID);

           float pu_nom=1.0;
           sf_lumi["NumTrueInteractions"] = Pileup_trueNumInteractions;
           sf_lumi["weights"] = "nominal";
           if (year=="2024") pu_nom = run(cset_lumi, "Collisions24_CDEFGHI_goldenJSON", sf_lumi);
           else if (year=="2023-postBPix") pu_nom = run(cset_lumi, "Collisions2023_369803_370790_eraD_GoldenJson", sf_lumi);
           else if (year=="2023-preBPix") pu_nom = run(cset_lumi, "Collisions2023_366403_369802_eraBC_GoldenJson", sf_lumi);
           else if (year=="2022-postEE") pu_nom = run(cset_lumi, "Collisions2022_359022_362760_eraEFG_GoldenJson", sf_lumi);
           else if (year=="2022-preEE") pu_nom = run(cset_lumi, "Collisions2022_355100_357900_eraBCD_GoldenJson", sf_lumi);
           else if (year=="2018") pu_nom = run(cset_lumi, "Collisions18_UltraLegacy_goldenJSON", sf_lumi);
           else if (year=="2017") pu_nom = run(cset_lumi, "Collisions17_UltraLegacy_goldenJSON", sf_lumi);
           else if (year=="2016-preVFP" or year=="2016-postVFP") pu_nom = run(cset_lumi, "Collisions16_UltraLegacy_goldenJSON", sf_lumi);
           else if (year=="2025") pu_nom = run(cset_lumi, "Cert_Collisions2025_391658_398903_Golden.json", sf_lumi);
	   else if (year=="2026") pu_nom = run(cset_lumi, "Cert_Collisions2025_391658_398903_Golden.json", sf_lumi);
           aweight = aweight * pu_nom;

        }

	if (is_mu1_POGmedium and is_mu2_POGmedium){
	   h_den_medium->Fill(my_mu1.Eta(),my_mu1.Pt(), weight*aweight);
           h_den_medium->Fill(my_mu2.Eta(),my_mu2.Pt(), weight*aweight);
	   h_mll_den->Fill((my_mu1+my_mu2).M(), 2.0*weight*aweight);
	   if (is_mu1_custommedium){
	      h_num_medium->Fill(my_mu1.Eta(),my_mu1.Pt(), weight*aweight);
	      h_mll_num->Fill((my_mu1+my_mu2).M(), weight*aweight);
	   }
	   if (is_mu2_custommedium){
              h_num_medium->Fill(my_mu2.Eta(),my_mu2.Pt(), weight*aweight);
	      h_mll_num->Fill((my_mu1+my_mu2).M(), weight*aweight);
           }
	}

	if (is_mu1_POGtight and is_mu2_POGtight){
	   h_den_tight->Fill(my_mu1.Eta(),my_mu1.Pt(), weight*aweight);
           h_den_tight->Fill(my_mu2.Eta(),my_mu2.Pt(), weight*aweight);
           if (is_mu1_customtight){
              h_num_tight->Fill(my_mu1.Eta(),my_mu1.Pt(), weight*aweight);
           }
           if (is_mu2_customtight){
              h_num_tight->Fill(my_mu2.Eta(),my_mu2.Pt(), weight*aweight);
           }
	}

    } // end of loop over events
    TFile *fout = TFile::Open(output.c_str(), "RECREATE");
    fout->cd();

    h_num_medium->Write();
    h_den_medium->Write();
    h_num_tight->Write();
    h_den_tight->Write();
    h_mll_num->Write();
    h_mll_den->Write();

    fout->Close();
} 
