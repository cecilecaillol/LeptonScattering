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
    TTree *arbre = (TTree*) f_Double->Get("demo/tree_trg");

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
    arbre->SetBranchAddress("n_el", &n_el);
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

   arbre->SetBranchAddress("el_conversionveto", &el_conversionveto);
   arbre->SetBranchAddress("el_losthits", &el_losthits);
   arbre->SetBranchAddress("el_charge", &el_charge);
   arbre->SetBranchAddress("el_pv", &el_pv);
   arbre->SetBranchAddress("el_associationQuality", &el_associationQuality);
   arbre->SetBranchAddress("el_genPart", &el_genPart);
   arbre->SetBranchAddress("el_trigger", &el_trigger);
   arbre->SetBranchAddress("el_chargeconsistent", &el_chargeconsistent);
   arbre->SetBranchAddress("el_MVAIDisoWP80", &el_MVAIDisoWP80);
   arbre->SetBranchAddress("el_MVAIDisoWP90", &el_MVAIDisoWP90);
   arbre->SetBranchAddress("el_pt", &el_pt);
   arbre->SetBranchAddress("el_eta", &el_eta);
   arbre->SetBranchAddress("el_phi", &el_phi);
   arbre->SetBranchAddress("el_dxy", &el_dxy);
   arbre->SetBranchAddress("el_sip2d", &el_sip2d);
   arbre->SetBranchAddress("el_dz", &el_dz);

   arbre->SetBranchAddress("genWeight", &genWeight);
   arbre->SetBranchAddress("gentop_pt", &gentop_pt);
   arbre->SetBranchAddress("genantitop_pt", &genantitop_pt);
   arbre->SetBranchAddress("gentop_eta", &gentop_eta);
   arbre->SetBranchAddress("genantitop_eta", &genantitop_eta);
   arbre->SetBranchAddress("gentop_phi", &gentop_phi);
   arbre->SetBranchAddress("genantitop_phi", &genantitop_phi);
   arbre->SetBranchAddress("Pileup_trueNumInteractions", &Pileup_trueNumInteractions);

   arbre->SetBranchAddress("hlt_mu8_el23", &hlt_mu8_el23);
    arbre->SetBranchAddress("hlt_mu23_el12", &hlt_mu23_el12);
    arbre->SetBranchAddress("hlt_isomu24", &hlt_isomu24);
    arbre->SetBranchAddress("hlt_el23_el12", &hlt_el23_el12);
    arbre->SetBranchAddress("hlt_el25_el25", &hlt_el25_el25);
    arbre->SetBranchAddress("hlt_mu17_mu8", &hlt_mu17_mu8);
    arbre->SetBranchAddress("hlt_mu12_el23", &hlt_mu12_el23);
    arbre->SetBranchAddress("hlt_mu9_mu9_el9", &hlt_mu9_mu9_el9);
    arbre->SetBranchAddress("hlt_el32", &hlt_el32);

    // 2017 triggers
    arbre->SetBranchAddress("hlt_isomu27", &hlt_isomu27);
    arbre->SetBranchAddress("hlt_mu23_el12_DZ", &hlt_mu23_el12_DZ);
    arbre->SetBranchAddress("hlt_mu8_el23_DZ", &hlt_mu8_el23_DZ);
    arbre->SetBranchAddress("hlt_mu17_mu8_DZ_mass3p8", &hlt_mu17_mu8_DZ_mass3p8);
    arbre->SetBranchAddress("hlt_mu17_mu8_DZ_mass8", &hlt_mu17_mu8_DZ_mass8);

    arbre->SetBranchAddress("hlt_mu17_mu8_DZ", &hlt_mu17_mu8_DZ);
    arbre->SetBranchAddress("hlt_mu17_tkmu8", &hlt_mu17_tkmu8);
    arbre->SetBranchAddress("hlt_mu17_tkmu8_DZ", &hlt_mu17_tkmu8_DZ);
    arbre->SetBranchAddress("hlt_tkmu17_tkmu8", &hlt_tkmu17_tkmu8);
    arbre->SetBranchAddress("hlt_tkmu17_tkmu8_DZ", &hlt_tkmu17_tkmu8_DZ);

    arbre->SetBranchAddress("hlt_isotkmu24", &hlt_isotkmu24);
    arbre->SetBranchAddress("hlt_tm_12_10_5", &hlt_tm_12_10_5);

   
   float bins_pt1[] = {5,15,25,40,60,80,200};
   float bins_pt2[] = {5,15,25,40,60,80,200};
   int  binnum_pt1 = sizeof(bins_pt1)/sizeof(Float_t) - 1;
   int  binnum_pt2 = sizeof(bins_pt2)/sizeof(Float_t) - 1;

   float bins_pt1em[] = {10,15,25,40,60,80,200};
   float bins_pt2em[] = {10,15,25,40,60,80,200};
   int  binnum_pt1em = sizeof(bins_pt1em)/sizeof(Float_t) - 1;
   int  binnum_pt2em = sizeof(bins_pt2em)/sizeof(Float_t) - 1;

   float bins_pt3[] = {5,24,50,70,200};
   float bins_pt4[] = {5,24,40,70,200};
   int  binnum_pt3 = sizeof(bins_pt3)/sizeof(Float_t) - 1;
   int  binnum_pt4 = sizeof(bins_pt4)/sizeof(Float_t) - 1;

   float bins_pt5[] = {7,24,40,80,200};
   float bins_pt6[] = {7,24,40,80,200};
   int  binnum_pt5 = sizeof(bins_pt5)/sizeof(Float_t) - 1;
   int  binnum_pt6 = sizeof(bins_pt6)/sizeof(Float_t) - 1;

   TH2F* h_num_mm = new TH2F("h_num_mm","h_num_mm",binnum_pt1,bins_pt1,binnum_pt2,bins_pt2); h_num_mm->Sumw2();
   TH2F* h_den_mm = new TH2F("h_den_mm","h_den_mm",binnum_pt1,bins_pt1,binnum_pt2,bins_pt2); h_den_mm->Sumw2();
   TH2F* h_num_em = new TH2F("h_num_em","h_num_em",binnum_pt1em,bins_pt1em,binnum_pt2em,bins_pt2em); h_num_em->Sumw2();
   TH2F* h_den_em = new TH2F("h_den_em","h_den_em",binnum_pt1em,bins_pt1em,binnum_pt2em,bins_pt2em); h_den_em->Sumw2();
   TH2F* h_num_mmm = new TH2F("h_num_mmm","h_num_mmm",binnum_pt3,bins_pt3,binnum_pt4,bins_pt4); h_num_mmm->Sumw2();
   TH2F* h_den_mmm = new TH2F("h_den_mmm","h_den_mmm",binnum_pt3,bins_pt3,binnum_pt4,bins_pt4); h_den_mmm->Sumw2();
   TH2F* h_num_eem = new TH2F("h_num_eem","h_num_eem",binnum_pt5,bins_pt5,binnum_pt6,bins_pt6); h_num_eem->Sumw2();
   TH2F* h_den_eem = new TH2F("h_den_eem","h_den_eem",binnum_pt5,bins_pt5,binnum_pt6,bins_pt6); h_den_eem->Sumw2();
   TH2F* h_num_emm = new TH2F("h_num_emm","h_num_emm",binnum_pt3,bins_pt3,binnum_pt4,bins_pt4); h_num_emm->Sumw2();
   TH2F* h_den_emm = new TH2F("h_den_emm","h_den_emm",binnum_pt3,bins_pt3,binnum_pt4,bins_pt4); h_den_emm->Sumw2();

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
   float max_el_sip2d_tight=2.0;
   float max_el_sip2d_loose=4.0;

   Int_t nentries_wtn = (Int_t) arbre->GetEntries();

   for (Int_t i = 0; i < nentries_wtn; i++) {
	arbre->LoadTree(i);
        arbre->GetEntry(i);
        if (i % 10000 == 0) fprintf(stdout, "\r  Processed events: %8d of %8d ", i, nentries_wtn);
        fflush(stdout);

	TLorentzVector my_mu1;
	if (n_mu>0) my_mu1.SetPtEtaPhiM(mu_pt[0], mu_eta[0], mu_phi[0], 0.105);
        TLorentzVector my_mu2;
        if (n_mu>1) my_mu2.SetPtEtaPhiM(mu_pt[1], mu_eta[1], mu_phi[1], 0.105);
	TLorentzVector my_mu3;
        if (n_mu>1) my_mu3.SetPtEtaPhiM(mu_pt[2], mu_eta[2], mu_phi[2], 0.105);
	TLorentzVector my_el1;
        if (n_el>0) my_el1.SetPtEtaPhiM(el_pt[0], el_eta[0], el_phi[0], 0.);
        TLorentzVector my_el2;
        if (n_el>1) my_el2.SetPtEtaPhiM(el_pt[1], el_eta[1], el_phi[1], 0.);
	if (n_mu>0 and fabs(my_mu1.Eta())>2.4) continue;
	if (n_mu>1 and fabs(my_mu2.Eta())>2.4) continue;
	if (n_mu>2 and fabs(my_mu3.Eta())>2.4) continue;

	bool is_mu1_isolated=true;
	bool is_mu2_isolated=true;
	bool is_mu3_isolated=true;
	bool is_el1_isolated=true;
	bool is_el2_isolated=true;
	is_mu1_isolated=(mu_pfiso[0]>0.5 and mu_associationQuality[0]>=7 and mu_sip2d[0]<max_mu_sip2d_tight);
	is_mu2_isolated=(mu_pfiso[1]>0.5 and mu_associationQuality[1]>=7 and mu_sip2d[1]<max_mu_sip2d_tight);
	is_mu3_isolated=(mu_pfiso[2]>0.5 and mu_associationQuality[2]>=7 and mu_sip2d[2]<max_mu_sip2d_tight);
	is_el1_isolated=(el_MVAIDisoWP80[0] and el_associationQuality[0]>=5 and el_sip2d[0]<max_el_sip2d_tight);
	is_el2_isolated=(el_MVAIDisoWP80[1] and el_associationQuality[1]>=5 and el_sip2d[1]<max_el_sip2d_tight);

	bool is_mm = (PuppiMET_pt>50 and n_mu==2 and n_el==0 and mu_charge[0]*mu_charge[1]<0 and (my_mu1+my_mu2).M()>20 and is_mu1_isolated and is_mu2_isolated and my_mu1.Pt()>5 and my_mu2.Pt()>5);
	bool is_em = (PuppiMET_pt>50 and n_mu==1 and n_el==1 and mu_charge[0]*el_charge[0]<0 and (my_el1+my_mu1).M()>20 and is_mu1_isolated and is_el1_isolated and my_mu1.Pt()>5 and my_el1.Pt()>7 and (my_mu1.Pt()>24 or my_el1.Pt()>24));
	bool is_emm = (n_mu>=2 and n_el>=1 and mu_charge[0]*mu_charge[1]<0 and (my_mu1+my_mu2).M()>20 and is_mu1_isolated and is_mu2_isolated and is_el1_isolated and (my_mu1.Pt()>18 or my_el1.Pt()>24));
	bool is_eem = (n_mu==1 and n_el==2 and el_charge[0]*el_charge[1]<0 and (my_el1+my_el2).M()>20 and is_mu1_isolated and is_el1_isolated and is_el2_isolated and (my_mu1.Pt()>24 or my_el1.Pt()>24) and my_mu1.Pt()>13);
	bool is_mmm = (n_mu>=3 and n_el==0 and abs(mu_charge[0]+mu_charge[1]+mu_charge[2])!=3 and (my_mu1+my_mu2).M()>20 and (my_mu1+my_mu3).M()>20 and (my_mu2+my_mu3).M()>20 and is_mu1_isolated and is_mu2_isolated and is_mu3_isolated and (my_mu1.Pt()>13 or my_mu2.Pt()>13 or my_mu3.Pt()>13));

	bool pass_trg_mm = (hlt_isomu24 or hlt_mu17_mu8_DZ_mass3p8);

        if (year=="2026" or year=="2024" or year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2025") pass_trg_mm = (hlt_isomu24 or hlt_mu17_mu8_DZ_mass3p8 or hlt_mu17_mu8_DZ_mass8);
        else if (year=="2016-preVFP" or year=="2016-postVFP") pass_trg_mm = (hlt_isomu24 or hlt_isotkmu24 or hlt_mu17_mu8_DZ or hlt_mu17_mu8 or hlt_mu17_tkmu8 or hlt_mu17_tkmu8_DZ or hlt_tkmu17_tkmu8 or hlt_tkmu17_tkmu8_DZ);
        else if (year=="2017") pass_trg_mm = (hlt_isomu27 or hlt_mu17_mu8_DZ_mass3p8 or hlt_mu17_mu8_DZ_mass8);
        else if (year=="2018") pass_trg_mm = (hlt_isomu24 or hlt_mu17_mu8_DZ_mass3p8);

	bool pass_trg_em = (hlt_mu8_el23_DZ or hlt_mu23_el12_DZ or hlt_isomu24);
	if (year=="2016-postVFP" and name=="data_obs") pass_trg_em = (hlt_mu8_el23_DZ or hlt_mu23_el12_DZ or hlt_isomu24 or hlt_isotkmu24);
	else if (year=="2016-preVFP" or (year=="2016-postVFP" and name!="data_obs")) pass_trg_em = (hlt_mu8_el23 or hlt_mu23_el12 or hlt_isomu24 or hlt_isotkmu24); 
	else if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026") pass_trg_em =(hlt_mu8_el23_DZ or hlt_mu12_el23_DZ or hlt_mu23_el12_DZ or hlt_mu23_el12 or hlt_isomu24);
        else if (year=="2017") pass_trg_em = (hlt_mu8_el23_DZ or hlt_mu23_el12_DZ or hlt_isomu27);

	bool pass_trg_emm = (hlt_mu8_el23_DZ or hlt_mu23_el12_DZ or hlt_isomu24 or hlt_mu17_mu8_DZ_mass3p8);
	bool pass_trg_eem = (hlt_mu8_el23_DZ or hlt_mu23_el12_DZ or hlt_isomu24);
	bool pass_trg_mmm = (hlt_isomu24 or hlt_mu17_mu8_DZ_mass3p8 or hlt_tm_12_10_5);

        // Block weights
        float aweight=1.0;
        if (name!="data_obs"){
           sf_muID["pt"] = TMath::Max(10.0,my_mu1.Pt());
	   if (year!="2024") sf_muID["pt"] = TMath::Max(15.0,my_mu1.Pt());
           sf_muID["eta"] = my_mu1.Eta();
           if (n_mu>0){ 
		   aweight *= run(cset_muon, "NUM_MediumID_DEN_TrackerMuons", sf_muID);
                   if (year=="2024" or year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2025" or year=="2026") aweight *= run(cset_muon, "NUM_TightPFIso_DEN_MediumID", sf_muID);
	           if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_muon, "NUM_TightRelIso_DEN_MediumID", sf_muID);
	   }

           sf_muID["pt"] = TMath::Max(10.0,my_mu2.Pt());
	   if (year!="2024") sf_muID["pt"] = TMath::Max(15.0,my_mu2.Pt());
           sf_muID["eta"] = my_mu2.Eta();
           if (n_mu>1){
		  aweight *= run(cset_muon, "NUM_MediumID_DEN_TrackerMuons", sf_muID);
                  if (year=="2024" or year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2025" or year=="2026") aweight *= run(cset_muon, "NUM_TightPFIso_DEN_MediumID", sf_muID);
	          if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_muon, "NUM_TightRelIso_DEN_MediumID", sf_muID);
	   }

           sf_lumi["NumTrueInteractions"] = Pileup_trueNumInteractions;
           if (year=="2024") aweight *= run(cset_lumi, "Collisions24_BCDEFGHI_goldenJSON", sf_lumi);
	   else if (year=="2023-postBPix") aweight *= run(cset_lumi, "Collisions2023_369803_370790_eraD_GoldenJson", sf_lumi);
	   else if (year=="2023-preBPix") aweight *= run(cset_lumi, "Collisions2023_366403_369802_eraBC_GoldenJson", sf_lumi);
	   else if (year=="2022-postEE") aweight *= run(cset_lumi, "Collisions2022_359022_362760_eraEFG_GoldenJson", sf_lumi);
	   else if (year=="2022-preEE") aweight *= run(cset_lumi, "Collisions2022_355100_357900_eraBCD_GoldenJson", sf_lumi);
           else if (year=="2018") aweight *= run(cset_lumi, "Collisions18_UltraLegacy_goldenJSON", sf_lumi);
	   else if (year=="2017") aweight *= run(cset_lumi, "Collisions17_UltraLegacy_goldenJSON", sf_lumi);
	   else if (year=="2016-preVFP" or year=="2016-postVFP") aweight *= run(cset_lumi, "Collisions16_UltraLegacy_goldenJSON", sf_lumi);

        }

	if (is_mm){
	   h_den_mm->Fill(my_mu1.Pt(),my_mu2.Pt(),weight*aweight);
	   if (pass_trg_mm) h_num_mm->Fill(my_mu1.Pt(),my_mu2.Pt(),weight*aweight);
	}
	if (is_mmm){
           h_den_mmm->Fill(my_mu1.Pt(),my_mu2.Pt(),weight*aweight);
           if (pass_trg_mmm) h_num_mmm->Fill(my_mu1.Pt(),my_mu2.Pt(),weight*aweight);
        }
	if (is_em){
           h_den_em->Fill(my_mu1.Pt(),my_el1.Pt(),weight*aweight);
           if (pass_trg_em) h_num_em->Fill(my_mu1.Pt(),my_el1.Pt(),weight*aweight);
        }
	if (is_eem){
           h_den_eem->Fill(my_mu1.Pt(),my_el1.Pt(),weight*aweight);
           if (pass_trg_eem) h_num_eem->Fill(my_mu1.Pt(),my_el1.Pt(),weight*aweight);
        }
	if (is_emm){
           h_den_emm->Fill(my_mu1.Pt(),my_el1.Pt(),weight*aweight);
           if (pass_trg_emm) h_num_emm->Fill(my_mu1.Pt(),my_el1.Pt(),weight*aweight);
        }

    } // end of loop over events
    TFile *fout = TFile::Open(output.c_str(), "RECREATE");
    fout->cd();

    h_num_mm->Write();
    h_den_mm->Write();
    h_num_em->Write();
    h_den_em->Write();
    h_num_eem->Write();
    h_den_eem->Write();
    h_num_mmm->Write();
    h_den_mmm->Write();
    h_num_emm->Write();
    h_den_emm->Write();

    fout->Close();
} 
