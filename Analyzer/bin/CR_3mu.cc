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
    cout<<ngen<<endl;

    float weight=1.0;
    cout<<"get_xs_weight"<<endl;
    weight=get_xsweight(sample, year, ngen);
    cout<<weight<<endl;

    cout.setf(ios::fixed, ios::floatfield);
    cout.precision(10);

    arbre->SetBranchAddress("n_mu", &n_mu);
    arbre->SetBranchAddress("n_el", &n_el);
    arbre->SetBranchAddress("hlt_mu8_el23", &hlt_mu8_el23);
    arbre->SetBranchAddress("hlt_mu23_el12", &hlt_mu23_el12);
    arbre->SetBranchAddress("hlt_isomu24", &hlt_isomu24);
    arbre->SetBranchAddress("hlt_mu17_mu8", &hlt_mu17_mu8);
    arbre->SetBranchAddress("hlt_mu12_el23", &hlt_mu12_el23);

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

    arbre->SetBranchAddress("ntrk_prompt", &ntrk_prompt);
    arbre->SetBranchAddress("ntrk_nonprompt", &ntrk_nonprompt);
    arbre->SetBranchAddress("PuppiMET_pt", &PuppiMET_pt);
    arbre->SetBranchAddress("PuppiMET_phi", &PuppiMET_phi);
    arbre->SetBranchAddress("taug2weight", &taug2weight);
    arbre->SetBranchAddress("ntrk_HS", &ntrk_HS);
    arbre->SetBranchAddress("ntrk_signal", &ntrk_signal);
    arbre->SetBranchAddress("ntrk_all", &ntrk_all);
    arbre->SetBranchAddress("ntrk_PU", &ntrk_PU);
    arbre->SetBranchAddress("ntrkfit5_HS", &ntrkfit5_HS);
    arbre->SetBranchAddress("ntrkfit5_signal", &ntrkfit5_signal);
    arbre->SetBranchAddress("ntrkfit5_all", &ntrkfit5_all);
    arbre->SetBranchAddress("ntrkfit5_PU", &ntrkfit5_PU);
    arbre->SetBranchAddress("ntrkfit4_HS", &ntrkfit4_HS);
    arbre->SetBranchAddress("ntrkfit4_signal", &ntrkfit4_signal);
    arbre->SetBranchAddress("ntrkfit4_all", &ntrkfit4_all);
    arbre->SetBranchAddress("ntrkfit4_PU", &ntrkfit4_PU);
    arbre->SetBranchAddress("qtrkfit5_HS", &qtrkfit5_HS);
    arbre->SetBranchAddress("qtrkfit5_signal", &qtrkfit5_signal);
    arbre->SetBranchAddress("qtrkfit5_all", &qtrkfit5_all);
    arbre->SetBranchAddress("qtrkfit5_PU", &qtrkfit5_PU);
    arbre->SetBranchAddress("qtrkfit4_HS", &qtrkfit4_HS);
    arbre->SetBranchAddress("qtrkfit4_signal", &qtrkfit4_signal);
    arbre->SetBranchAddress("qtrkfit4_all", &qtrkfit4_all);
    arbre->SetBranchAddress("qtrkfit4_PU", &qtrkfit4_PU);
    arbre->SetBranchAddress("pv_dz", &pv_dz);

    arbre->SetBranchAddress("el_conversionveto", &el_conversionveto);
    arbre->SetBranchAddress("el_losthits", &el_losthits);
    arbre->SetBranchAddress("mu_sip2d", &mu_sip2d);
    arbre->SetBranchAddress("mu_pv", &mu_pv);
    arbre->SetBranchAddress("mu_associationQuality", &mu_associationQuality);
    arbre->SetBranchAddress("mu_charge", &mu_charge);
    arbre->SetBranchAddress("mu_tight", &mu_tight);
    arbre->SetBranchAddress("mu_genPart", &mu_genPart);
    arbre->SetBranchAddress("mu_rawiso", &mu_rawiso);
   arbre->SetBranchAddress("el_charge", &el_charge);
   arbre->SetBranchAddress("el_associationQuality", &el_associationQuality);
   arbre->SetBranchAddress("el_pv", &el_pv);
   arbre->SetBranchAddress("el_genPart", &el_genPart);
   arbre->SetBranchAddress("el_trigger", &el_trigger);
   arbre->SetBranchAddress("el_chargeconsistent", &el_chargeconsistent);
   arbre->SetBranchAddress("el_MVAIDisoWP80", &el_MVAIDisoWP80);
   arbre->SetBranchAddress("el_MVAIDisoWP90", &el_MVAIDisoWP90);
   arbre->SetBranchAddress("mu_pt", &mu_pt);
   arbre->SetBranchAddress("mu_eta", &mu_eta);
   arbre->SetBranchAddress("mu_phi", &mu_phi);
   arbre->SetBranchAddress("mu_pfiso", &mu_pfiso);
   arbre->SetBranchAddress("mu_dz", &mu_dz);
   arbre->SetBranchAddress("mu_dxy", &mu_dxy);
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
   arbre->SetBranchAddress("is_DYtauetaumu", &is_DYtauetaumu);
   arbre->SetBranchAddress("is_ZG", &is_ZG);
   arbre->SetBranchAddress("l1prefiring", &l1prefiring);
   arbre->SetBranchAddress("l1prefiring_up", &l1prefiring_up);
   arbre->SetBranchAddress("l1prefiring_down", &l1prefiring_down);
   arbre->SetBranchAddress("scale_weight", &scale_weight);
   arbre->SetBranchAddress("pdf_weight", &pdf_weight);
   arbre->SetBranchAddress("mu_emutrglow", &mu_emutrglow);
   arbre->SetBranchAddress("mu_emutrghigh", &mu_emutrghigh);
   arbre->SetBranchAddress("mu_singlemutrg", &mu_singlemutrg);
   arbre->SetBranchAddress("mu_doublemutrg", &mu_doublemutrg);
   arbre->SetBranchAddress("el_emutrglow", &el_emutrglow);
   arbre->SetBranchAddress("el_emutrghigh", &el_emutrghigh);

   arbre->SetCacheSize(50*1024*1024);
   arbre->AddBranchToCache("*");

   int nbhist=1;
   if (name!="data_obs" and name!="signal") nbhist = 1 + 6+ 100; // nominal + scale + PDF
   if (name!="data_obs") nbhist = nbhist+2; //pileup

   std::vector<TH1F*> h0;
   std::vector<TH1F*> h0_anti0;
   std::vector<TH1F*> h0_anti1;
   std::vector<TH1F*> h0_anti2;
   std::vector<TH1F*> h1;
   std::vector<TH1F*> h1_anti0;
   std::vector<TH1F*> h1_anti1;
   std::vector<TH1F*> h1_anti2;
   std::vector<TH1F*> h2;
   std::vector<TH1F*> h2_anti0;
   std::vector<TH1F*> h2_anti1;
   std::vector<TH1F*> h2_anti2;
   std::vector<TH1F*> h3;
   std::vector<TH1F*> h3_anti0;
   std::vector<TH1F*> h3_anti1;
   std::vector<TH1F*> h3_anti2;
   std::vector<TH1F*> h4;
   std::vector<TH1F*> h4_anti0;
   std::vector<TH1F*> h4_anti1;
   std::vector<TH1F*> h4_anti2;
   std::vector<TH1F*> h5;
   std::vector<TH1F*> h5_anti0;
   std::vector<TH1F*> h5_anti1;
   std::vector<TH1F*> h5_anti2;

   float bins0[] = {0,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8};
   float bins1[] = {0,0.05,0.1,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};
   float bins2[] = {0,1.0};
   float bins3[] = {0,0.05,0.1,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};
   float bins4[] = {0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100,105,110,115,120,125,130,135,140,145,150,155,160,165,170,175,180,185,190,195,200,205,210,215,220,225,230,235,240,245,250};
   float bins5[] = {0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100,105,110,115,120,125,130,135,140,145,150,155,160,165,170,175,180,185,190,195,200,205,210,215,220,225,230,235,240,245,250};

   /*float bins0[] = {0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100,105,110,115,120,125,130,135,140,145,150,155,160,165,170,175,180,185,190,195,200};
   float bins1[] = {0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100,105,110,115,120,125,130,135,140,145,150,155,160,165,170,175,180,185,190,195,200};
   float bins2[] = {0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100,105,110,115,120,125,130,135,140,145,150,155,160,165,170,175,180,185,190,195,200};
   float bins3[] = {0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100,105,110,115,120,125,130,135,140,145,150,155,160,165,170,175,180,185,190,195,200};
   float bins4[] = {0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100,105,110,115,120,125,130,135,140,145,150,155,160,165,170,175,180,185,190,195,200};
   float bins5[] = {0.0,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.1,1.2,1.3,1.4,1.5,1.6,1.7,1.8,1.9,2.0,2.1,2.2,2.3,2.4,2.5,2.6,2.7,2.8,2.9,3.0,3.1,3.2,3.3,3.4,3.5,3.6,3.7,3.8,3.9,4.0,4.1,4.2,4.3,4.4,4.5,4.6,4.7,4.8,4.9,5.0};*/
   //float bins3[] = {-2.5,-2.4,-2.3,-2.2,-2.1,-2.0,-1.9,-1.8,-1.7,-1.6,-1.5,-1.4,-1.3,-1.2,-1.1,-1.0,-0.9,-0.8,-0.7,-0.6,-0.5,-0.4,-0.3,-0.2,-0.1,0.0,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.1,1.2,1.3,1.4,1.5,1.6,1.7,1.8,1.9,2.0,2.1,2.2,2.3,2.4,2.5};
   
   int  binnum0 = sizeof(bins0)/sizeof(Float_t) - 1;
   int  binnum1 = sizeof(bins1)/sizeof(Float_t) - 1;
   int  binnum2 = sizeof(bins2)/sizeof(Float_t) - 1;
   int  binnum3 = sizeof(bins3)/sizeof(Float_t) - 1;
   int  binnum4 = sizeof(bins4)/sizeof(Float_t) - 1;
   int  binnum5 = sizeof(bins5)/sizeof(Float_t) - 1;
   for (int k=0; k<nbhist; ++k){
        ostringstream HN0; HN0 << "h0" << k;
        h0.push_back(new TH1F (HN0.str().c_str(),"InvMa",binnum0,bins0)); h0[k]->Sumw2();
        ostringstream HN1; HN1 << "h1" << k;
        h1.push_back(new TH1F (HN1.str().c_str(),"InvMa",binnum1,bins1)); h1[k]->Sumw2();
        ostringstream HN2; HN2 << "h2" << k;
        h2.push_back(new TH1F (HN2.str().c_str(),"InvMa",binnum2,bins2)); h2[k]->Sumw2();
        ostringstream HN3; HN3 << "h3" << k;
        h3.push_back(new TH1F (HN3.str().c_str(),"InvMa",binnum3,bins3)); h3[k]->Sumw2();
        ostringstream HN4; HN4 << "h4" << k;
        h4.push_back(new TH1F (HN4.str().c_str(),"InvMa",binnum4,bins4)); h4[k]->Sumw2();
        ostringstream HN5; HN5 << "h5" << k;
        h5.push_back(new TH1F (HN5.str().c_str(),"InvMa",binnum5,bins5)); h5[k]->Sumw2();

        ostringstream HN0_anti0; HN0_anti0 << "h0_anti0" << k;
        h0_anti0.push_back(new TH1F (HN0_anti0.str().c_str(),"InvMa",binnum0,bins0)); h0_anti0[k]->Sumw2();
        ostringstream HN1_anti0; HN1_anti0 << "h1_anti0" << k;
        h1_anti0.push_back(new TH1F (HN1_anti0.str().c_str(),"InvMa",binnum1,bins1)); h1_anti0[k]->Sumw2();
        ostringstream HN2_anti0; HN2_anti0 << "h2_anti0" << k;
        h2_anti0.push_back(new TH1F (HN2_anti0.str().c_str(),"InvMa",binnum2,bins2)); h2_anti0[k]->Sumw2();
        ostringstream HN3_anti0; HN3_anti0 << "h3_anti0" << k;
        h3_anti0.push_back(new TH1F (HN3_anti0.str().c_str(),"InvMa",binnum3,bins3)); h3_anti0[k]->Sumw2();
        ostringstream HN4_anti0; HN4_anti0 << "h4_anti0" << k;
        h4_anti0.push_back(new TH1F (HN4_anti0.str().c_str(),"InvMa",binnum4,bins4)); h4_anti0[k]->Sumw2();
        ostringstream HN5_anti0; HN5_anti0 << "h5_anti0" << k;
        h5_anti0.push_back(new TH1F (HN5_anti0.str().c_str(),"InvMa",binnum5,bins5)); h5_anti0[k]->Sumw2();

        ostringstream HN0_anti1; HN0_anti1 << "h0_anti1" << k;
        h0_anti1.push_back(new TH1F (HN0_anti1.str().c_str(),"InvMa",binnum0,bins0)); h0_anti1[k]->Sumw2();
        ostringstream HN1_anti1; HN1_anti1 << "h1_anti1" << k;
        h1_anti1.push_back(new TH1F (HN1_anti1.str().c_str(),"InvMa",binnum1,bins1)); h1_anti1[k]->Sumw2();
        ostringstream HN2_anti1; HN2_anti1 << "h2_anti1" << k;
        h2_anti1.push_back(new TH1F (HN2_anti1.str().c_str(),"InvMa",binnum2,bins2)); h2_anti1[k]->Sumw2();
        ostringstream HN3_anti1; HN3_anti1 << "h3_anti1" << k;
        h3_anti1.push_back(new TH1F (HN3_anti1.str().c_str(),"InvMa",binnum3,bins3)); h3_anti1[k]->Sumw2();
        ostringstream HN4_anti1; HN4_anti1 << "h4_anti1" << k;
        h4_anti1.push_back(new TH1F (HN4_anti1.str().c_str(),"InvMa",binnum4,bins4)); h4_anti1[k]->Sumw2();
        ostringstream HN5_anti1; HN5_anti1 << "h5_anti1" << k;
        h5_anti1.push_back(new TH1F (HN5_anti1.str().c_str(),"InvMa",binnum5,bins5)); h5_anti1[k]->Sumw2();

        ostringstream HN0_anti2; HN0_anti2 << "h0_anti2" << k;
        h0_anti2.push_back(new TH1F (HN0_anti2.str().c_str(),"InvMa",binnum0,bins0)); h0_anti2[k]->Sumw2();
        ostringstream HN1_anti2; HN1_anti2 << "h1_anti2" << k;
        h1_anti2.push_back(new TH1F (HN1_anti2.str().c_str(),"InvMa",binnum1,bins1)); h1_anti2[k]->Sumw2();
        ostringstream HN2_anti2; HN2_anti2 << "h2_anti2" << k;
        h2_anti2.push_back(new TH1F (HN2_anti2.str().c_str(),"InvMa",binnum2,bins2)); h2_anti2[k]->Sumw2();
        ostringstream HN3_anti2; HN3_anti2 << "h3_anti2" << k;
        h3_anti2.push_back(new TH1F (HN3_anti2.str().c_str(),"InvMa",binnum3,bins3)); h3_anti2[k]->Sumw2();
        ostringstream HN4_anti2; HN4_anti2 << "h4_anti2" << k;
        h4_anti2.push_back(new TH1F (HN4_anti2.str().c_str(),"InvMa",binnum4,bins4)); h4_anti2[k]->Sumw2();
        ostringstream HN5_anti2; HN5_anti2 << "h5_anti2" << k;
        h5_anti2.push_back(new TH1F (HN5_anti2.str().c_str(),"InvMa",binnum5,bins5)); h5_anti2[k]->Sumw2();
   }

   TRandom3 rnd(0);

   TString uncertainties[1]={""};

   fs::path fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run3-24CDEReprocessingFGHIPrompt-Summer24-NanoAODv15/2025-12-15/electron.json.gz";
   if (year=="2022-preEE") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run3-22CDSep23-Summer22-NanoAODv12/2025-12-15/electron.json.gz";
   else if (year=="2022-postEE") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run3-22EFGSep23-Summer22EE-NanoAODv12/2025-12-15/electron.json.gz";
   else if (year=="2023-preBPix") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run3-23CSep23-Summer23-NanoAODv12/2025-12-15/electron.json.gz";
   else if (year=="2023-postBPix") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run3-23DSep23-Summer23BPix-NanoAODv12/2025-12-15/electron.json.gz";
   else if (year=="2018") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run2-2018-UL-NanoAODv9/2024-07-02/electron.json.gz";
   else if (year=="2017") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run2-2017-UL-NanoAODv9/2024-07-02/electron.json.gz";
   else if (year=="2016-preVFP") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run2-2016preVFP-UL-NanoAODv9/2024-07-02/electron.json.gz";
   else if (year=="2016-postVFP") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run2-2016postVFP-UL-NanoAODv9/2024-07-02/electron.json.gz";
   else if (year=="2025") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run3-25Prompt-Summer24-NanoAODv15/2026-05-06/electron.json.gz";
   else if (year=="2026") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run3-25Prompt-Summer24-NanoAODv15/2026-05-06/electron.json.gz";//FIXME
   cout << "Loading JSON file: " << fname_electron << endl;
   assert(fs::exists(fname_electron));
   unique_ptr<correction::CorrectionSet> cset_electron =correction::CorrectionSet::from_file(fname_electron.string());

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
   else if (year=="2026") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run3-25Prompt-Summer24-NanoAODv15/2026-04-28/muon_Z.json.gz";//FIXME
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
   else if (year=="2026") fname_lumi = "/afs/cern.ch/work/c/ccaillol/LeptonScatteringRun3/CMSSW_15_0_2/src/LeptonScattering/Analyzer/Guillelmo_puweights_2025.json.gz";//FIXME
   cout << "Loading JSON file: " << fname_lumi << endl;
   assert(fs::exists(fname_lumi));
   unique_ptr<correction::CorrectionSet> cset_lumi =correction::CorrectionSet::from_file(fname_lumi.string());

   map<string, correction::Variable::Type> sf_eID{
      {"year", "2024Prompt"},
      {"ValType", "sf"},
      {"WorkingPoint", "wp80iso"},
      {"eta", 1.1},
      {"pt", 34.0},
   };
   if (year=="2018") sf_eID["year"] = "2018";
   else if (year=="2016-preVFP") sf_eID["year"] = "2016preVFP";
   else if (year=="2016-postVFP") sf_eID["year"] = "2016postVFP";
   else if (year=="2017") sf_eID["year"] = "2017";
   else if (year=="2022-preEE") sf_eID["year"] = "2022Re-recoBCD";
   else if (year=="2022-postEE") sf_eID["year"] = "2022Re-recoE+PromptFG";
   else if (year=="2023-preBPix") sf_eID["year"] = "2023PromptC";
   else if (year=="2023-postBPix") sf_eID["year"] = "2023PromptD";
   else if (year=="2025") sf_eID["year"] = "2025Prompt";
   else if (year=="2026") sf_eID["year"] = "2025Prompt"; //FIXME

   map<string, correction::Variable::Type> sf_muID{
      {"eta", 1.1},
      {"pt", 34.0},
      {"scale_factors", "nominal"},
   };

   map<string, correction::Variable::Type> sf_lumi{
      {"NumTrueInteractions", 30},
      {"weights", "nominal"},
   };

   /*std::string filename_mueff = "output/output_mu_eff_" + year + "/muid_sf.root";
   TFile *f_mueff = new TFile(filename_mueff.c_str(), "READ");
   TH2F *h_muid_medium = (TH2F*) f_mueff->Get("h_sf_muon_tight");*/

   std::string filename_trg = "output/output_trg_eff_" + year + "/trgsf_" + year + ".root";
   TFile *f_trgeff = new TFile(filename_trg.c_str(), "READ");
   TH2F *h_mumu_trg = (TH2F*) f_trgeff->Get("h_trgsf_mm");

   float max_mu_sip2d_tight=2000000.0;
   float max_mu_sip2d_loose=4000000.0;
   float max_el_sip2d_loose=4000000.0;

   Int_t nentries_wtn = (Int_t) arbre->GetEntries();

   for (Int_t i = 0; i < nentries_wtn; i++) {
	//arbre->LoadTree(i);
        //arbre->GetEntry(i);
        Long64_t centry = arbre->LoadTree(i);
        if (centry < 0) break;
        arbre->GetEntry(i);
        if (i % 10000 == 0) fprintf(stdout, "\r  Processed events: %8d of %8d ", i, nentries_wtn);
        fflush(stdout);

	if (n_mu<3) continue;

	TLorentzVector my_mu1;
        TLorentzVector my_mu2;
        TLorentzVector my_mu3;
        TLorentzVector my_mu4;
        TLorentzVector tmp_mu;
        my_mu4.SetPtEtaPhiM(0., 0., 0., 0.);
        int index1=-1; int index2=-1; int index3=-1; int index4=-1;
        for (int k=0; k<n_mu; ++k){
           //if (mu_pt[k]>5 and fabs(mu_eta[k])<2.4 and mu_pfiso[k]>0.50 and mu_sip2d[k]<max_mu_sip2d_tight and mu_associationQuality[k]>=7){
	   if (mu_pt[k]>5 and fabs(mu_eta[k])<2.4 and mu_pfiso[k]>0.50 and mu_associationQuality[k]>=7){
	   //if (mu_pt[k]>5 and fabs(mu_eta[k])<2.4 and mu_pfiso[k]>0.50){
              tmp_mu.SetPtEtaPhiM(mu_pt[k], mu_eta[k], mu_phi[k], 0.105);
              if (index1<0) {index1=k; my_mu1.SetPtEtaPhiM(mu_pt[index1], mu_eta[index1], mu_phi[index1], 0.105);}
              else if (index2<0 and tmp_mu.DeltaR(my_mu1)>0.4) {index2=k; my_mu2.SetPtEtaPhiM(mu_pt[index2], mu_eta[index2], mu_phi[index2], 0.105);}
              else if (index3<0 and tmp_mu.DeltaR(my_mu1)>0.4 and tmp_mu.DeltaR(my_mu2)>0.4) {index3=k; my_mu3.SetPtEtaPhiM(mu_pt[index3], mu_eta[index3], mu_phi[index3], 0.105);}
              else if (index4<0 and tmp_mu.DeltaR(my_mu1)>0.4 and tmp_mu.DeltaR(my_mu2)>0.4 and tmp_mu.DeltaR(my_mu3)>0.4) {index4=k; my_mu4.SetPtEtaPhiM(mu_pt[index4], mu_eta[index4], mu_phi[index4], 0.105);}
           }
        }
        if (index1<0 or index2<0 or index3<0) continue;

        if (mu_pv[index1]!=mu_pv[index2] or mu_pv[index1]!=mu_pv[index3]) continue;
        if (index4>=0 and mu_pv[index1]!=mu_pv[index4]) index4=-1;
        if (fabs(mu_charge[index1]+mu_charge[index2]+mu_charge[index3])==3) continue;
	if (index4>=0 and fabs(mu_charge[index1]+mu_charge[index2]+mu_charge[index3]+mu_charge[index4])!=0) index4=-1;

	// Block ID/iso/charge
	bool is_mu1_isolated=true;//(mu_pfiso[index1]>0.50 and mu_sip2d[index1]<max_mu_sip2d_tight);
        bool is_mu2_isolated=true;//(mu_pfiso[index2]>0.50 and mu_sip2d[index2]<max_mu_sip2d_tight);
        bool is_mu3_isolated=true;//(mu_pfiso[index3]>0.50 and mu_sip2d[index3]<max_mu_sip2d_tight);

	int index_Z1=-1; int index_Z2=-1;
        int has_ZLL=0;
        for (int ii=0; ii<n_mu-1; ++ii){
	   TLorentzVector tmp_mu; tmp_mu.SetPtEtaPhiM(mu_pt[ii], mu_eta[ii], mu_phi[ii], 0.105);
           for (int jj=ii+1; jj<n_mu; ++jj){
              TLorentzVector tmp_mu2; tmp_mu2.SetPtEtaPhiM(mu_pt[jj], mu_eta[jj], mu_phi[jj], 0.105);
              if (mu_rawiso[ii]<0.25 and mu_rawiso[jj]<0.25 and mu_charge[ii]*mu_charge[jj]<0 and tmp_mu.DeltaR(tmp_mu2)>0.4 and fabs((tmp_mu+tmp_mu2).M()-91.15)<15 and mu_pv[ii]==mu_pv[jj] and mu_associationQuality[ii]>=-7 and mu_associationQuality[jj]>=-7 and mu_sip2d[ii]<max_mu_sip2d_loose and mu_pt[ii]>5 and fabs(mu_eta[ii])<2.4 and mu_sip2d[jj]<max_mu_sip2d_loose and mu_pt[jj]>5 and fabs(mu_eta[jj])<2.4){
                 has_ZLL=has_ZLL+1;
	 	 index_Z1=ii;
	  	 index_Z2=jj;
              }
	   }
	}

	/*int has_Y=0;
        for (int ii=0; ii<n_mu-1; ++ii){
           TLorentzVector tmp_mu; tmp_mu.SetPtEtaPhiM(mu_pt[ii], mu_eta[ii], mu_phi[ii], 0.105);
           for (int jj=ii+1; jj<n_mu; ++jj){
              TLorentzVector tmp_mu2; tmp_mu2.SetPtEtaPhiM(mu_pt[jj], mu_eta[jj], mu_phi[jj], 0.105);
              if (mu_rawiso[ii]<0.25 and mu_rawiso[jj]<0.25 and mu_charge[ii]*mu_charge[jj]<0 and tmp_mu.DeltaR(tmp_mu2)>0.4 and fabs((tmp_mu+tmp_mu2).M()-9.9)<0.6 and mu_pv[ii]==mu_pv[jj] and mu_associationQuality[ii]>=-7 and mu_associationQuality[jj]>=-7 and mu_sip2d[ii]<max_mu_sip2d_loose and mu_pt[ii]>5 and fabs(mu_eta[ii])<2.4 and mu_sip2d[jj]<max_mu_sip2d_loose and mu_pt[jj]>5 and fabs(mu_eta[jj])<2.4){
                 has_Y=has_Y+1;
              }
           }
        }
	if (has_Y>0) continue;*/

        int n_extrael=0;
        for (int ii=0; ii<n_el; ++ii){
           TLorentzVector tmp_el; tmp_el.SetPtEtaPhiM(el_pt[ii], el_eta[ii], el_phi[ii], 0.0);
           if (el_conversionveto[ii] and el_MVAIDisoWP90[ii] and my_mu1.DeltaR(tmp_el)>0.4 and my_mu2.DeltaR(tmp_el)>0.4 and mu_pv[index1]==el_pv[ii] and el_associationQuality[ii]>=-5 and el_sip2d[ii]<max_el_sip2d_loose and el_pt[ii]>7 and fabs(el_eta[ii])<2.5){
              n_extrael++;
	   }
        }
	if (n_extrael>0) continue;

        int n_extramu=0;
        for (int ii=0; ii<n_mu; ++ii){
           TLorentzVector tmp_mu; tmp_mu.SetPtEtaPhiM(mu_pt[ii], mu_eta[ii], mu_phi[ii], 0.0);
           if (mu_rawiso[ii]<0.25 and my_mu1.DeltaR(tmp_mu)>0.4 and my_mu2.DeltaR(tmp_mu)>0.4 and my_mu3.DeltaR(tmp_mu)>0.4 and mu_pv[index1]==mu_pv[ii] and mu_associationQuality[ii]>=-7 and mu_sip2d[ii]<max_mu_sip2d_loose and mu_pt[ii]>5 and fabs(mu_eta[ii])<2.4){
              n_extramu++;
           }
        }

	// Block trigger 
        bool is_singlemu=false;
        //bool is_doublemu=false;

	if (year=="2026" or year=="2024" or year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2025"){
           is_singlemu=(hlt_isomu24);
           //is_doublemu = (hlt_mu17_mu8_DZ_mass3p8 or hlt_mu17_mu8_DZ_mass8);
	}
	else if (year=="2016-preVFP" or year=="2016-postVFP"){
	   is_singlemu=(hlt_isomu24 or hlt_isotkmu24);
           //is_doublemu = (hlt_mu17_mu8_DZ or hlt_mu17_mu8 or hlt_mu17_tkmu8 or hlt_mu17_tkmu8_DZ or hlt_tkmu17_tkmu8 or hlt_tkmu17_tkmu8_DZ);
	}
	else if (year=="2017"){
           is_singlemu=(hlt_isomu27);
           //is_doublemu = (hlt_mu17_mu8_DZ_mass3p8 or hlt_mu17_mu8_DZ_mass8);
        }
	else if (year=="2018"){
           is_singlemu=(hlt_isomu24);
           //is_doublemu = (hlt_mu17_mu8_DZ_mass3p8);
        }
	if (!mu_singlemutrg[index1] and !mu_singlemutrg[index2] and !mu_singlemutrg[index3]) is_singlemu=false;
	//if (!(mu_doublemutrg[index1] and mu_doublemutrg[index2]) and !(mu_doublemutrg[index2] and mu_doublemutrg[index3]) and !(mu_doublemutrg[index1] and mu_doublemutrg[index3])) is_doublemu = false;

        //if (sample=="DoubleMuon" and (is_singlemu or !is_doublemu)) continue;
        //if (sample=="SingleMuon" and !is_singlemu) continue;
	//cout<<is_singlemu<<is_doublemu<<" "<<my_mu1.Pt()<<" "<<my_mu2.Pt()<<" "<<my_mu3.Pt()<<endl;
        //if (!is_singlemu and !is_doublemu) continue;
	if (!is_singlemu) continue; //FIXME

        // Block weights
        float aweight=1.0;
        float pu_nom = 1.0;
        float pu_up=1.0;
        float pu_down=1.0;
        if (name!="data_obs"){

	   if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight = aweight * l1prefiring;
	   
	   //aweight = aweight * h_mumu_trg->GetBinContent(h_mumu_trg->GetXaxis()->FindBin(my_mu1.Pt()),h_mumu_trg->GetYaxis()->FindBin(my_mu2.Pt()));

           sf_muID["pt"] = TMath::Max(15.0,my_mu1.Pt());
           sf_muID["eta"] = my_mu1.Eta();
           aweight *= run(cset_muon, "NUM_MediumID_DEN_TrackerMuons", sf_muID);
           if (year=="2024" or year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2025" or year=="2026") aweight *= run(cset_muon, "NUM_TightPFIso_DEN_MediumID", sf_muID);
	   else if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_muon, "NUM_TightRelIso_DEN_MediumID", sf_muID);
	   //aweight = aweight* h_muid_medium->GetBinContent(h_muid_medium->GetXaxis()->FindBin(my_mu1.Eta()),h_muid_medium->GetYaxis()->FindBin(my_mu1.Pt()));

           sf_muID["pt"] = TMath::Max(15.0,my_mu2.Pt());
           sf_muID["eta"] = my_mu2.Eta();
           aweight *= run(cset_muon, "NUM_MediumID_DEN_TrackerMuons", sf_muID);
           if (year=="2024" or year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2025" or year=="2026") aweight *= run(cset_muon, "NUM_TightPFIso_DEN_MediumID", sf_muID);
	   else if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_muon, "NUM_TightRelIso_DEN_MediumID", sf_muID);
	   //aweight = aweight* h_muid_medium->GetBinContent(h_muid_medium->GetXaxis()->FindBin(my_mu2.Eta()),h_muid_medium->GetYaxis()->FindBin(my_mu2.Pt()));

           sf_muID["pt"] = TMath::Max(15.0,my_mu3.Pt());
           sf_muID["eta"] = my_mu3.Eta();
           aweight *= run(cset_muon, "NUM_MediumID_DEN_TrackerMuons", sf_muID);
           if (year=="2024" or year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2025" or year=="2026") aweight *= run(cset_muon, "NUM_TightPFIso_DEN_MediumID", sf_muID);
	   else if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_muon, "NUM_TightRelIso_DEN_MediumID", sf_muID);
	   //aweight = aweight* h_muid_medium->GetBinContent(h_muid_medium->GetXaxis()->FindBin(my_mu3.Eta()),h_muid_medium->GetYaxis()->FindBin(my_mu3.Pt()));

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
	   else if (year=="2026") pu_nom = run(cset_lumi, "Cert_Collisions2025_391658_398903_Golden.json", sf_lumi); //FIXME

           sf_lumi["weights"] = "down";
           if (year=="2024") pu_down = run(cset_lumi, "Collisions24_CDEFGHI_goldenJSON", sf_lumi);
           else if (year=="2023-postBPix") pu_down = run(cset_lumi, "Collisions2023_369803_370790_eraD_GoldenJson", sf_lumi);
           else if (year=="2023-preBPix") pu_down = run(cset_lumi, "Collisions2023_366403_369802_eraBC_GoldenJson", sf_lumi);
           else if (year=="2022-postEE") pu_down = run(cset_lumi, "Collisions2022_359022_362760_eraEFG_GoldenJson", sf_lumi);
           else if (year=="2022-preEE") pu_down = run(cset_lumi, "Collisions2022_355100_357900_eraBCD_GoldenJson", sf_lumi);
           else if (year=="2018") pu_down = run(cset_lumi, "Collisions18_UltraLegacy_goldenJSON", sf_lumi);
           else if (year=="2017") pu_down = run(cset_lumi, "Collisions17_UltraLegacy_goldenJSON", sf_lumi);
           else if (year=="2016-preVFP" or year=="2016-postVFP") pu_down = run(cset_lumi, "Collisions16_UltraLegacy_goldenJSON", sf_lumi);
           else if (year=="2025") pu_down = run(cset_lumi, "Cert_Collisions2025_391658_398903_Golden.json", sf_lumi);
	   else if (year=="2026") pu_down = run(cset_lumi, "Cert_Collisions2025_391658_398903_Golden.json", sf_lumi); //FIXME

           sf_lumi["weights"] = "up";
           if (year=="2024") pu_up = run(cset_lumi, "Collisions24_CDEFGHI_goldenJSON", sf_lumi);
           else if (year=="2023-postBPix") pu_up = run(cset_lumi, "Collisions2023_369803_370790_eraD_GoldenJson", sf_lumi);
           else if (year=="2023-preBPix") pu_up = run(cset_lumi, "Collisions2023_366403_369802_eraBC_GoldenJson", sf_lumi);
           else if (year=="2022-postEE") pu_up = run(cset_lumi, "Collisions2022_359022_362760_eraEFG_GoldenJson", sf_lumi);
           else if (year=="2022-preEE") pu_up = run(cset_lumi, "Collisions2022_355100_357900_eraBCD_GoldenJson", sf_lumi);
           else if (year=="2018") pu_up = run(cset_lumi, "Collisions18_UltraLegacy_goldenJSON", sf_lumi);
           else if (year=="2017") pu_up = run(cset_lumi, "Collisions17_UltraLegacy_goldenJSON", sf_lumi);
           else if (year=="2016-preVFP" or year=="2016-postVFP") pu_up = run(cset_lumi, "Collisions16_UltraLegacy_goldenJSON", sf_lumi);
           else if (year=="2025") pu_up = run(cset_lumi, "Cert_Collisions2025_391658_398903_Golden.json", sf_lumi);
	   else if (year=="2026") pu_up = run(cset_lumi, "Cert_Collisions2025_391658_398903_Golden.json", sf_lumi); //FIXME

           aweight = aweight * pu_nom;

           aweight=aweight*genWeight;
        }

	// Starting loop over uncertainties
	TLorentzVector save_mu1=my_mu1;
        TLorentzVector save_mu2=my_mu2;
        TLorentzVector save_mu3=my_mu3;

        for (int k=0; k<nbhist; ++k){
           my_mu1=save_mu1;
           my_mu2=save_mu2;
           my_mu3=save_mu3;
	   float weight2=1.0;
           if (k==3) weight2 = scale_weight[0];
           else if (k==4) weight2 = scale_weight[1];
           else if (k==5) weight2 = scale_weight[3];
           else if (k==6) weight2 = scale_weight[5];
           else if (k==7) weight2 = scale_weight[7];
           else if (k==8) weight2 = scale_weight[8];
           else if (k>8 and k<109) weight2 = pdf_weight[k-9];
           if (weight2<=0.5 or weight2>=2.5) weight2=1.0;

           if (k==1) weight2 = pu_up/pu_nom;
           else if (k==2) weight2 = pu_down/pu_nom;

	   //if (my_mu1.Pt()<18 or my_mu2.Pt()<18 or my_mu3.Pt()<18) continue; //FIXME
	   if (my_mu1.Pt()<15 or my_mu2.Pt()<15 or my_mu3.Pt()<15) continue;
	   if (my_mu1.Pt()<26 and my_mu2.Pt()<26 and my_mu3.Pt()<26) continue;
	   if (year=="2017" and my_mu1.Pt()<28 and my_mu2.Pt()<28 and my_mu3.Pt()<28) continue;

           //if (my_mu1.Pt()<13 and my_mu2.Pt()<13 and my_mu3.Pt()<13) continue;
           //if (my_mu1.Pt()<18 and my_mu2.Pt()<18 and my_mu3.Pt()<18) continue;
	   //if (my_mu1.Pt()<18) continue;
           //if ((my_mu1.Pt()<9 and my_mu2.Pt()<9) or (my_mu2.Pt()<9 and my_mu3.Pt()<9) or (my_mu1.Pt()<9 and my_mu3.Pt()<9)) continue;


	   if ((my_mu1+my_mu2).M()<4 or (my_mu1+my_mu3).M()<4 or (my_mu2+my_mu3).M()<4) continue;
	   if (index4>=0 and ((my_mu1+my_mu4).M()<4 or (my_mu2+my_mu4).M()<4 or (my_mu3+my_mu4).M()<4)) index4=-1;
	   float m3l=(my_mu1+my_mu2+my_mu3).M();

           float mt = TMass_F(my_mu1.Pt(), my_mu1.Px(), my_mu1.Py(), PuppiMET_pt, PuppiMET_phi);
	   if ((index_Z1==index1 and index_Z2==index2) or (index_Z1==index2 and index_Z2==index1)) mt = TMass_F(my_mu3.Pt(), my_mu3.Px(), my_mu3.Py(), PuppiMET_pt, PuppiMET_phi);
           if ((index_Z1==index1 and index_Z2==index3) or (index_Z1==index3 and index_Z2==index1)) mt = TMass_F(my_mu2.Pt(), my_mu2.Px(), my_mu2.Py(), PuppiMET_pt, PuppiMET_phi);
           float ptbalance = (my_mu1+my_mu2+my_mu3).Pt()/(my_mu1.Pt()+my_mu2.Pt()+my_mu3.Pt());
           if (index4>=0) {
              ptbalance = (my_mu1+my_mu2+my_mu3+my_mu4).Pt()/(my_mu1.Pt()+my_mu2.Pt()+my_mu3.Pt()+my_mu4.Pt());
           }

           int ntrk=-1;
           /*if (name=="llscat" and rnd.Rndm()<40.3) {
              ntrk=ntrkfit5_PU+ntrkfit5_signal; 
	   }*/
           if (name=="data_obs"){ 
              ntrk=ntrkfit5_all; 
	   }
           else {
	      ntrk=ntrkfit5_HS+ntrkfit5_PU; 
	   }

           bool is_cat0=(n_extramu==0 and has_ZLL==1 and mt>50 and ntrk<3); 
           bool is_cat1=(n_extramu==0 and has_ZLL==1 and mt>50); 
           bool is_cat2=(index4>=0 and has_ZLL==2 and ntrk<3);
           bool is_cat3=(index4>=0 and has_ZLL==2);
           bool is_cat4=(index4<0 and has_ZLL==0 and ntrk<3);
           bool is_cat5=(index4<0 and has_ZLL==0);

	   float var0 = ptbalance;
           float var1 = ptbalance; 
           float var2 = ptbalance;
           float var3 = ptbalance;
           float var4 = m3l;
           float var5 = m3l;

	   /*bool is_cat0=(n_extramu==0 and has_ZLL==1 and mt>50 and ptbalance<10 and ntrk>-10);
           bool is_cat1=(n_extramu==0 and has_ZLL==1 and mt>50);
           bool is_cat2=(n_extramu==0 and has_ZLL==1 and mt>50);
           bool is_cat3=(n_extramu==0 and has_ZLL==1 and mt>50);
           bool is_cat4=(n_extramu==0 and has_ZLL==1 and mt>50);
           bool is_cat5=(n_extramu==0 and has_ZLL==1 and mt>50);

           float var0 = (my_mu1+my_mu2+my_mu3).M();
           float var1 = mt;
           float var2 = (my_mu1+my_mu2).M();
           float var3 = (my_mu2+my_mu3).M();
           float var4 = PuppiMET_pt;
           float var5 = my_mu1.DeltaR(my_mu2);*/

	   if (is_mu1_isolated and is_mu2_isolated and is_mu3_isolated){
	     if (is_cat0) h0[k]->Fill(var0,weight*aweight*weight2);
             if (is_cat1) h1[k]->Fill(var1,weight*aweight*weight2);
             if (is_cat2) h2[k]->Fill(var2,weight*aweight*weight2);
             if (is_cat3) h3[k]->Fill(var3,weight*aweight*weight2);
             if (is_cat4) h4[k]->Fill(var4,weight*aweight*weight2);
             if (is_cat5) h5[k]->Fill(var5,weight*aweight*weight2);
	   }

	   float mu3fr=0.0;
	   float wfr3=mu3fr;

           float mufr2=0.0;
           float wfr2=mufr2;

	   if (!is_mu2_isolated and !is_mu2_isolated){
             if (is_cat0) h0_anti0[k]->Fill(var0,weight*aweight*weight2*wfr3*wfr2);
             if (is_cat1) h1_anti0[k]->Fill(var1,weight*aweight*weight2*wfr3*wfr2);
             if (is_cat2) h2_anti0[k]->Fill(var2,weight*aweight*weight2*wfr3*wfr2);
             if (is_cat3) h3_anti0[k]->Fill(var3,weight*aweight*weight2*wfr3*wfr2);
             if (is_cat4) h4_anti0[k]->Fill(var4,weight*aweight*weight2*wfr3*wfr2);
             if (is_cat5) h5_anti0[k]->Fill(var5,weight*aweight*weight2*wfr3*wfr2);
	   }

           if (!is_mu3_isolated and is_mu2_isolated){
             if (is_cat0) h0_anti1[k]->Fill(var0,weight*aweight*weight2*wfr3);
             if (is_cat1) h1_anti1[k]->Fill(var1,weight*aweight*weight2*wfr3);
             if (is_cat2) h2_anti1[k]->Fill(var2,weight*aweight*weight2*wfr3);
             if (is_cat3) h3_anti1[k]->Fill(var3,weight*aweight*weight2*wfr3);
             if (is_cat4) h4_anti1[k]->Fill(var4,weight*aweight*weight2*wfr3);
             if (is_cat5) h5_anti1[k]->Fill(var5,weight*aweight*weight2*wfr3);
           }

           if (is_mu3_isolated and !is_mu2_isolated){

             if (is_cat0) h0_anti2[k]->Fill(var0,weight*aweight*weight2*wfr2);
             if (is_cat1) h1_anti2[k]->Fill(var1,weight*aweight*weight2*wfr2);
             if (is_cat2) h2_anti2[k]->Fill(var2,weight*aweight*weight2*wfr2);
             if (is_cat3) h3_anti2[k]->Fill(var3,weight*aweight*weight2*wfr2);
             if (is_cat4) h4_anti2[k]->Fill(var4,weight*aweight*weight2*wfr2);
             if (is_cat5) h5_anti2[k]->Fill(var5,weight*aweight*weight2*wfr2);
           }
	}

    } // end of loop over events
    TFile *fout = TFile::Open(output.c_str(), "RECREATE");
    fout->cd();

    cout<<h0[0]->Integral()<<" "<<h1[0]->Integral()<<" "<<h2[0]->Integral()<<" "<<h3[0]->Integral()<<" "<<h4[0]->Integral()<<" "<<h5[0]->Integral()<<" "<<endl;

    bool isMC=(name!="data_obs");
    WriteHistToFileEMu(fout, h0, name, "cr3m_0", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h0_anti0, name, "cr3m_0_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0_anti1, name, "cr3m_0_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0_anti2, name, "cr3m_0_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1, name, "cr3m_1", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h1_anti0, name, "cr3m_1_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1_anti1, name, "cr3m_1_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1_anti2, name, "cr3m_1_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2, name, "cr3m_2", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h2_anti0, name, "cr3m_2_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2_anti1, name, "cr3m_2_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2_anti2, name, "cr3m_2_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3, name, "cr3m_3", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h3_anti0, name, "cr3m_3_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3_anti1, name, "cr3m_3_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3_anti2, name, "cr3m_3_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4, name, "cr3m_4", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h4_anti0, name, "cr3m_4_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4_anti1, name, "cr3m_4_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4_anti2, name, "cr3m_4_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5, name, "cr3m_5", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h5_anti0, name, "cr3m_5_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5_anti1, name, "cr3m_5_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5_anti2, name, "cr3m_5_anti2", uncertainties, isMC, nbhist, true, year);

    fout->Close();
} 
