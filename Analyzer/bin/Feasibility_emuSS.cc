#include "TH2F.h"
#include <TStyle.h>
#include <TCanvas.h>
#include <TGraph.h>
#include <TGraphAsymmErrors.h>
#include "TGraphErrors.h"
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
    TTree *arbre = (TTree*) f_Double->Get("demo/tree_em");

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
    weight=get_xsweight(sample, year, ngen);

    cout.setf(ios::fixed, ios::floatfield);
    cout.precision(10);

    arbre->SetBranchAddress("n_mu", &n_mu);
    arbre->SetBranchAddress("n_el", &n_el);
    arbre->SetBranchAddress("hlt_mu8_el23", &hlt_mu8_el23);
    arbre->SetBranchAddress("hlt_mu23_el12", &hlt_mu23_el12);
    arbre->SetBranchAddress("hlt_isomu24", &hlt_isomu24);
    arbre->SetBranchAddress("hlt_mu8_el23_DZ", &hlt_mu8_el23_DZ);
    arbre->SetBranchAddress("hlt_mu23_el12_DZ", &hlt_mu23_el12_DZ);
    arbre->SetBranchAddress("hlt_isotkmu24", &hlt_isotkmu24);
    arbre->SetBranchAddress("hlt_isomu27", &hlt_isomu27);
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
    arbre->SetBranchAddress("pttrkfit5_HS", &pttrkfit5_HS);
    arbre->SetBranchAddress("pttrkfit5_signal", &pttrkfit5_signal);
    arbre->SetBranchAddress("pttrkfit5_all", &pttrkfit5_all);
    arbre->SetBranchAddress("pttrkfit5_PU", &pttrkfit5_PU);
    arbre->SetBranchAddress("etatrkfit5_HS", &etatrkfit5_HS);
    arbre->SetBranchAddress("etatrkfit5_signal", &etatrkfit5_signal);
    arbre->SetBranchAddress("etatrkfit5_all", &etatrkfit5_all);
    arbre->SetBranchAddress("etatrkfit5_PU", &etatrkfit5_PU);
    arbre->SetBranchAddress("phitrkfit5_HS", &phitrkfit5_HS);
    arbre->SetBranchAddress("phitrkfit5_signal", &phitrkfit5_signal);
    arbre->SetBranchAddress("phitrkfit5_all", &phitrkfit5_all);
    arbre->SetBranchAddress("phitrkfit5_PU", &phitrkfit5_PU);
    arbre->SetBranchAddress("pv_dz", &pv_dz);
    arbre->SetBranchAddress("pv_z", &pv_z);

    arbre->SetBranchAddress("el_conversionveto", &el_conversionveto);
    arbre->SetBranchAddress("el_losthits", &el_losthits);
    arbre->SetBranchAddress("mu_pv", &mu_pv);
    arbre->SetBranchAddress("mu_associationQuality", &mu_associationQuality);
    arbre->SetBranchAddress("mu_charge", &mu_charge);
    arbre->SetBranchAddress("mu_tight", &mu_tight);
    arbre->SetBranchAddress("mu_genPart", &mu_genPart);
    arbre->SetBranchAddress("mu_rawiso", &mu_rawiso);
    arbre->SetBranchAddress("mu_sip2d", &mu_sip2d);
   arbre->SetBranchAddress("el_charge", &el_charge);
   arbre->SetBranchAddress("el_pv", &el_pv);
   arbre->SetBranchAddress("el_associationQuality", &el_associationQuality);
   arbre->SetBranchAddress("el_genPart", &el_genPart);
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

   arbre->SetBranchAddress("dressed_pdgId", &dressed_pdgId);
   arbre->SetBranchAddress("dressed_pt", &dressed_pt);
   arbre->SetBranchAddress("dressed_eta", &dressed_eta);
   arbre->SetBranchAddress("dressed_phi", &dressed_phi);
   arbre->SetBranchAddress("fid_ntracks", &fid_ntracks);

   int nbhist=1;

   if (name!="data_obs" and name!="signal") nbhist = 1 + 6+ 100; // nominal + scale + PDF
   if (name!="data_obs") nbhist = nbhist+2; //pileup
   if (name=="VG") nbhist = nbhist+2; //ZGcorr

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
   std::vector<TH1F*> h6;
   std::vector<TH1F*> h6_anti0;
   std::vector<TH1F*> h6_anti1;
   std::vector<TH1F*> h6_anti2;
   std::vector<TH1F*> h7;
   std::vector<TH1F*> h7_anti0;
   std::vector<TH1F*> h7_anti1;
   std::vector<TH1F*> h7_anti2;
   std::vector<TH1F*> h8;
   std::vector<TH1F*> h8_anti0;
   std::vector<TH1F*> h8_anti1;
   std::vector<TH1F*> h8_anti2;

   std::vector<TH1F*> h0R;
   std::vector<TH1F*> h0R_anti0;
   std::vector<TH1F*> h0R_anti1;
   std::vector<TH1F*> h0R_anti2;
   std::vector<TH1F*> h1R;
   std::vector<TH1F*> h1R_anti0;
   std::vector<TH1F*> h1R_anti1;
   std::vector<TH1F*> h1R_anti2;
   std::vector<TH1F*> h2R;
   std::vector<TH1F*> h2R_anti0;
   std::vector<TH1F*> h2R_anti1;
   std::vector<TH1F*> h2R_anti2;
   std::vector<TH1F*> h3R;
   std::vector<TH1F*> h3R_anti0;
   std::vector<TH1F*> h3R_anti1;
   std::vector<TH1F*> h3R_anti2;
   std::vector<TH1F*> h4R;
   std::vector<TH1F*> h4R_anti0;
   std::vector<TH1F*> h4R_anti1;
   std::vector<TH1F*> h4R_anti2;
   std::vector<TH1F*> h5R;
   std::vector<TH1F*> h5R_anti0;
   std::vector<TH1F*> h5R_anti1;
   std::vector<TH1F*> h5R_anti2;
   std::vector<TH1F*> h6R;
   std::vector<TH1F*> h6R_anti0;
   std::vector<TH1F*> h6R_anti1;
   std::vector<TH1F*> h6R_anti2;
   std::vector<TH1F*> h7R;
   std::vector<TH1F*> h7R_anti0;
   std::vector<TH1F*> h7R_anti1;
   std::vector<TH1F*> h7R_anti2;
   std::vector<TH1F*> h8R;
   std::vector<TH1F*> h8R_anti0;
   std::vector<TH1F*> h8R_anti1;
   std::vector<TH1F*> h8R_anti2;

   std::vector<TH1F*> h0OS;
   std::vector<TH1F*> h1OS;
   std::vector<TH1F*> h2OS;
   std::vector<TH1F*> h3OS;
   std::vector<TH1F*> h4OS;
   std::vector<TH1F*> h5OS;
   std::vector<TH1F*> h6OS;
   std::vector<TH1F*> h7OS;
   std::vector<TH1F*> h8OS;

   float bins0[] = {0,0.025,0.05,0.075,0.1,0.125,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};
   float bins1[] = {0,0.025,0.05,0.075,0.1,0.125,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};
   float bins2[] = {0,0.025,0.05,0.075,0.1,0.125,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};
   float bins3[] = {0,0.025,0.05,0.075,0.1,0.125,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};
   float bins4[] = {0,0.025,0.05,0.075,0.1,0.125,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};
   float bins5[] = {0,0.025,0.05,0.075,0.1,0.125,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};
   float bins6[] = {0,0.025,0.05,0.075,0.1,0.125,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};
   float bins7[] = {0,0.025,0.05,0.075,0.1,0.125,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};
   float bins8[] = {0,0.025,0.05,0.075,0.1,0.125,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8,0.85,0.9,0.95,1.0};

   int  binnum0 = sizeof(bins0)/sizeof(Float_t) - 1;
   int  binnum1 = sizeof(bins1)/sizeof(Float_t) - 1;
   int  binnum2 = sizeof(bins2)/sizeof(Float_t) - 1;
   int  binnum3 = sizeof(bins3)/sizeof(Float_t) - 1;
   int  binnum4 = sizeof(bins4)/sizeof(Float_t) - 1;
   int  binnum5 = sizeof(bins5)/sizeof(Float_t) - 1;
   int  binnum6 = sizeof(bins6)/sizeof(Float_t) - 1;
   int  binnum7 = sizeof(bins7)/sizeof(Float_t) - 1;
   int  binnum8 = sizeof(bins8)/sizeof(Float_t) - 1;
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
        ostringstream HN6; HN6 << "h6" << k;
        h6.push_back(new TH1F (HN6.str().c_str(),"InvMa",binnum6,bins6)); h6[k]->Sumw2();
        ostringstream HN7; HN7 << "h7" << k;
        h7.push_back(new TH1F (HN7.str().c_str(),"InvMa",binnum7,bins7)); h7[k]->Sumw2();
        ostringstream HN8; HN8 << "h8" << k;
        h8.push_back(new TH1F (HN8.str().c_str(),"InvMa",binnum8,bins8)); h8[k]->Sumw2();

        ostringstream HN0OS; HN0OS << "h0OS" << k;
        h0OS.push_back(new TH1F (HN0OS.str().c_str(),"InvMa",binnum0,bins0)); h0OS[k]->Sumw2();
        ostringstream HN1OS; HN1OS << "h1OS" << k;
        h1OS.push_back(new TH1F (HN1OS.str().c_str(),"InvMa",binnum1,bins1)); h1OS[k]->Sumw2();
        ostringstream HN2OS; HN2OS << "h2OS" << k;
        h2OS.push_back(new TH1F (HN2OS.str().c_str(),"InvMa",binnum2,bins2)); h2OS[k]->Sumw2();
        ostringstream HN3OS; HN3OS << "h3OS" << k;
        h3OS.push_back(new TH1F (HN3OS.str().c_str(),"InvMa",binnum3,bins3)); h3OS[k]->Sumw2();
        ostringstream HN4OS; HN4OS << "h4OS" << k;
        h4OS.push_back(new TH1F (HN4OS.str().c_str(),"InvMa",binnum4,bins4)); h4OS[k]->Sumw2();
        ostringstream HN5OS; HN5OS << "h5OS" << k;
        h5OS.push_back(new TH1F (HN5OS.str().c_str(),"InvMa",binnum5,bins5)); h5OS[k]->Sumw2();
        ostringstream HN6OS; HN6OS << "h6OS" << k;
        h6OS.push_back(new TH1F (HN6OS.str().c_str(),"InvMa",binnum6,bins6)); h6OS[k]->Sumw2();
        ostringstream HN7OS; HN7OS << "h7OS" << k;
        h7OS.push_back(new TH1F (HN7OS.str().c_str(),"InvMa",binnum7,bins7)); h7OS[k]->Sumw2();
        ostringstream HN8OS; HN8OS << "h8OS" << k;
        h8OS.push_back(new TH1F (HN8OS.str().c_str(),"InvMa",binnum8,bins8)); h8OS[k]->Sumw2();

        ostringstream HN0R; HN0R << "h0R" << k;
        h0R.push_back(new TH1F (HN0R.str().c_str(),"InvMa",binnum0,bins0)); h0R[k]->Sumw2();
        ostringstream HN1R; HN1R << "h1R" << k;
        h1R.push_back(new TH1F (HN1R.str().c_str(),"InvMa",binnum1,bins1)); h1R[k]->Sumw2();
        ostringstream HN2R; HN2R << "h2R" << k;
        h2R.push_back(new TH1F (HN2R.str().c_str(),"InvMa",binnum2,bins2)); h2R[k]->Sumw2();
        ostringstream HN3R; HN3R << "h3R" << k;
        h3R.push_back(new TH1F (HN3R.str().c_str(),"InvMa",binnum3,bins3)); h3R[k]->Sumw2();
        ostringstream HN4R; HN4R << "h4R" << k;
        h4R.push_back(new TH1F (HN4R.str().c_str(),"InvMa",binnum4,bins4)); h4R[k]->Sumw2();
        ostringstream HN5R; HN5R << "h5R" << k;
        h5R.push_back(new TH1F (HN5R.str().c_str(),"InvMa",binnum5,bins5)); h5R[k]->Sumw2();
        ostringstream HN6R; HN6R << "h6R" << k;
        h6R.push_back(new TH1F (HN6R.str().c_str(),"InvMa",binnum6,bins6)); h6R[k]->Sumw2();
        ostringstream HN7R; HN7R << "h7R" << k;
        h7R.push_back(new TH1F (HN7R.str().c_str(),"InvMa",binnum7,bins7)); h7R[k]->Sumw2();
        ostringstream HN8R; HN8R << "h8R" << k;
        h8R.push_back(new TH1F (HN8R.str().c_str(),"InvMa",binnum8,bins8)); h8R[k]->Sumw2();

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
        ostringstream HN6_anti0; HN6_anti0 << "h6_anti0" << k;
        h6_anti0.push_back(new TH1F (HN6_anti0.str().c_str(),"InvMa",binnum6,bins6)); h6_anti0[k]->Sumw2();
        ostringstream HN7_anti0; HN7_anti0 << "h7_anti0" << k;
        h7_anti0.push_back(new TH1F (HN7_anti0.str().c_str(),"InvMa",binnum7,bins7)); h7_anti0[k]->Sumw2();
        ostringstream HN8_anti0; HN8_anti0 << "h8_anti0" << k;
        h8_anti0.push_back(new TH1F (HN8_anti0.str().c_str(),"InvMa",binnum8,bins8)); h8_anti0[k]->Sumw2();

        ostringstream HN0R_anti0; HN0R_anti0 << "h0R_anti0" << k;
        h0R_anti0.push_back(new TH1F (HN0R_anti0.str().c_str(),"InvMa",binnum0,bins0)); h0R_anti0[k]->Sumw2();
        ostringstream HN1R_anti0; HN1R_anti0 << "h1R_anti0" << k;
        h1R_anti0.push_back(new TH1F (HN1R_anti0.str().c_str(),"InvMa",binnum1,bins1)); h1R_anti0[k]->Sumw2();
        ostringstream HN2R_anti0; HN2R_anti0 << "h2R_anti0" << k;
        h2R_anti0.push_back(new TH1F (HN2R_anti0.str().c_str(),"InvMa",binnum2,bins2)); h2R_anti0[k]->Sumw2();
        ostringstream HN3R_anti0; HN3R_anti0 << "h3R_anti0" << k;
        h3R_anti0.push_back(new TH1F (HN3R_anti0.str().c_str(),"InvMa",binnum3,bins3)); h3R_anti0[k]->Sumw2();
        ostringstream HN4R_anti0; HN4R_anti0 << "h4R_anti0" << k;
        h4R_anti0.push_back(new TH1F (HN4R_anti0.str().c_str(),"InvMa",binnum4,bins4)); h4R_anti0[k]->Sumw2();
        ostringstream HN5R_anti0; HN5R_anti0 << "h5R_anti0" << k;
        h5R_anti0.push_back(new TH1F (HN5R_anti0.str().c_str(),"InvMa",binnum5,bins5)); h5R_anti0[k]->Sumw2();
        ostringstream HN6R_anti0; HN6R_anti0 << "h6R_anti0" << k;
        h6R_anti0.push_back(new TH1F (HN6R_anti0.str().c_str(),"InvMa",binnum6,bins6)); h6R_anti0[k]->Sumw2();
        ostringstream HN7R_anti0; HN7R_anti0 << "h7R_anti0" << k;
        h7R_anti0.push_back(new TH1F (HN7R_anti0.str().c_str(),"InvMa",binnum7,bins7)); h7R_anti0[k]->Sumw2();
        ostringstream HN8R_anti0; HN8R_anti0 << "h8R_anti0" << k;
        h8R_anti0.push_back(new TH1F (HN8R_anti0.str().c_str(),"InvMa",binnum8,bins8)); h8R_anti0[k]->Sumw2();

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
        ostringstream HN6_anti1; HN6_anti1 << "h6_anti1" << k;
        h6_anti1.push_back(new TH1F (HN6_anti1.str().c_str(),"InvMa",binnum6,bins6)); h6_anti1[k]->Sumw2();
        ostringstream HN7_anti1; HN7_anti1 << "h7_anti1" << k;
        h7_anti1.push_back(new TH1F (HN7_anti1.str().c_str(),"InvMa",binnum7,bins7)); h7_anti1[k]->Sumw2();
        ostringstream HN8_anti1; HN8_anti1 << "h8_anti1" << k;
        h8_anti1.push_back(new TH1F (HN8_anti1.str().c_str(),"InvMa",binnum8,bins8)); h8_anti1[k]->Sumw2();

        ostringstream HN0R_anti1; HN0R_anti1 << "h0R_anti1" << k;
        h0R_anti1.push_back(new TH1F (HN0R_anti1.str().c_str(),"InvMa",binnum0,bins0)); h0R_anti1[k]->Sumw2();
        ostringstream HN1R_anti1; HN1R_anti1 << "h1R_anti1" << k;
        h1R_anti1.push_back(new TH1F (HN1R_anti1.str().c_str(),"InvMa",binnum1,bins1)); h1R_anti1[k]->Sumw2();
        ostringstream HN2R_anti1; HN2R_anti1 << "h2R_anti1" << k;
        h2R_anti1.push_back(new TH1F (HN2R_anti1.str().c_str(),"InvMa",binnum2,bins2)); h2R_anti1[k]->Sumw2();
        ostringstream HN3R_anti1; HN3R_anti1 << "h3R_anti1" << k;
        h3R_anti1.push_back(new TH1F (HN3R_anti1.str().c_str(),"InvMa",binnum3,bins3)); h3R_anti1[k]->Sumw2();
        ostringstream HN4R_anti1; HN4R_anti1 << "h4R_anti1" << k;
        h4R_anti1.push_back(new TH1F (HN4R_anti1.str().c_str(),"InvMa",binnum4,bins4)); h4R_anti1[k]->Sumw2();
        ostringstream HN5R_anti1; HN5R_anti1 << "h5R_anti1" << k;
        h5R_anti1.push_back(new TH1F (HN5R_anti1.str().c_str(),"InvMa",binnum5,bins5)); h5R_anti1[k]->Sumw2();
        ostringstream HN6R_anti1; HN6R_anti1 << "h6R_anti1" << k;
        h6R_anti1.push_back(new TH1F (HN6R_anti1.str().c_str(),"InvMa",binnum6,bins6)); h6R_anti1[k]->Sumw2();
        ostringstream HN7R_anti1; HN7R_anti1 << "h7R_anti1" << k;
        h7R_anti1.push_back(new TH1F (HN7R_anti1.str().c_str(),"InvMa",binnum7,bins7)); h7R_anti1[k]->Sumw2();
        ostringstream HN8R_anti1; HN8R_anti1 << "h8R_anti1" << k;
        h8R_anti1.push_back(new TH1F (HN8R_anti1.str().c_str(),"InvMa",binnum8,bins8)); h8R_anti1[k]->Sumw2();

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
        ostringstream HN6_anti2; HN6_anti2 << "h6_anti2" << k;
        h6_anti2.push_back(new TH1F (HN6_anti2.str().c_str(),"InvMa",binnum6,bins6)); h6_anti2[k]->Sumw2();
        ostringstream HN7_anti2; HN7_anti2 << "h7_anti2" << k;
        h7_anti2.push_back(new TH1F (HN7_anti2.str().c_str(),"InvMa",binnum7,bins7)); h7_anti2[k]->Sumw2();
        ostringstream HN8_anti2; HN8_anti2 << "h8_anti2" << k;
        h8_anti2.push_back(new TH1F (HN8_anti2.str().c_str(),"InvMa",binnum8,bins8)); h8_anti2[k]->Sumw2();

        ostringstream HN0R_anti2; HN0R_anti2 << "h0R_anti2" << k;
        h0R_anti2.push_back(new TH1F (HN0R_anti2.str().c_str(),"InvMa",binnum0,bins0)); h0R_anti2[k]->Sumw2();
        ostringstream HN1R_anti2; HN1R_anti2 << "h1R_anti2" << k;
        h1R_anti2.push_back(new TH1F (HN1R_anti2.str().c_str(),"InvMa",binnum1,bins1)); h1R_anti2[k]->Sumw2();
        ostringstream HN2R_anti2; HN2R_anti2 << "h2R_anti2" << k;
        h2R_anti2.push_back(new TH1F (HN2R_anti2.str().c_str(),"InvMa",binnum2,bins2)); h2R_anti2[k]->Sumw2();
        ostringstream HN3R_anti2; HN3R_anti2 << "h3R_anti2" << k;
        h3R_anti2.push_back(new TH1F (HN3R_anti2.str().c_str(),"InvMa",binnum3,bins3)); h3R_anti2[k]->Sumw2();
        ostringstream HN4R_anti2; HN4R_anti2 << "h4R_anti2" << k;
        h4R_anti2.push_back(new TH1F (HN4R_anti2.str().c_str(),"InvMa",binnum4,bins4)); h4R_anti2[k]->Sumw2();
        ostringstream HN5R_anti2; HN5R_anti2 << "h5R_anti2" << k;
        h5R_anti2.push_back(new TH1F (HN5R_anti2.str().c_str(),"InvMa",binnum5,bins5)); h5R_anti2[k]->Sumw2();
        ostringstream HN6R_anti2; HN6R_anti2 << "h6R_anti2" << k;
        h6R_anti2.push_back(new TH1F (HN6R_anti2.str().c_str(),"InvMa",binnum6,bins6)); h6R_anti2[k]->Sumw2();
        ostringstream HN7R_anti2; HN7R_anti2 << "h7R_anti2" << k;
        h7R_anti2.push_back(new TH1F (HN7R_anti2.str().c_str(),"InvMa",binnum7,bins7)); h7R_anti2[k]->Sumw2();
        ostringstream HN8R_anti2; HN8R_anti2 << "h8R_anti2" << k;
        h8R_anti2.push_back(new TH1F (HN8R_anti2.str().c_str(),"InvMa",binnum8,bins8)); h8R_anti2[k]->Sumw2();

   }

   TRandom3 rnd(0);

   TFile *f_ZGcorr = new TFile("ZGcorr_run2.root");
   if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026") f_ZGcorr = new TFile("ZGcorr_run3.root");
   TF1* function_ZGcorr = (TF1*) f_ZGcorr->Get("fit_function");

   TFile *f_chargemisid=new TFile("measured_ele_chargemisid_2018.root");
   if (year=="2016-preVFP") f_chargemisid = new TFile("measured_ele_chargemisid_2016-preVFP.root");
   else if (year=="2016-postVFP") f_chargemisid = new TFile("measured_ele_chargemisid_2016-postVFP.root");
   else if (year=="2017") f_chargemisid = new TFile("measured_ele_chargemisid_2017.root");
   else if (year=="2018") f_chargemisid = new TFile("measured_ele_chargemisid_2018.root");
   else if (year=="2022-preEE") f_chargemisid = new TFile("measured_ele_chargemisid_2022-preEE.root");
   else if (year=="2022-postEE") f_chargemisid = new TFile("measured_ele_chargemisid_2022-postEE.root");
   else if (year=="2023-preBPix") f_chargemisid = new TFile("measured_ele_chargemisid_2023-preBPix.root");
   else if (year=="2023-postBPix") f_chargemisid = new TFile("measured_ele_chargemisid_2023-postBPix.root");
   else if (year=="2024") f_chargemisid = new TFile("measured_ele_chargemisid_2024.root");
   else if (year=="2025") f_chargemisid = new TFile("measured_ele_chargemisid_2025.root");
   else if (year=="2026") f_chargemisid = new TFile("measured_ele_chargemisid_2025.root");
   TH2F* h_chargemisid=(TH2F*) f_chargemisid->Get("e_chargemisid");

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
   else if (year=="2026") fname_electron = "/cvmfs/cms-griddata.cern.ch/cat/metadata/EGM/Run3-25Prompt-Summer24-NanoAODv15/2026-05-06/electron.json.gz"; //FIXME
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
   else if (year=="2026") fname_muon = "/cvmfs/cms-griddata.cern.ch/cat/metadata/MUO/Run3-25Prompt-Summer24-NanoAODv15/2026-04-28/muon_Z.json.gz"; //FIXME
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
   else if (year=="2026") fname_lumi = "/afs/cern.ch/work/c/ccaillol/LeptonScatteringRun3/CMSSW_15_0_2/src/LeptonScattering/Analyzer/Guillelmo_puweights_2025.json.gz"; //FIXME
   cout << "Loading JSON file: " << fname_lumi << endl;
   assert(fs::exists(fname_lumi));
   unique_ptr<correction::CorrectionSet> cset_lumi =correction::CorrectionSet::from_file(fname_lumi.string());

   map<string, correction::Variable::Type> sf_eID{
      {"year", "2024Prompt"},
      {"ValType", "sf"},
      {"WorkingPoint", "wp80iso"},
      {"eta", 1.1},
      {"pt", 34.0},
      {"phi", 0.0},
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

    map<string, correction::Variable::Type> sf_eReco{
      {"year", "2024Prompt"},
      {"ValType", "sf"},
      {"WorkingPoint", "Reco20to75"},
      {"eta", 1.1},
      {"pt", 34.0},
      {"phi", 0.0},
   };
   if (year=="2018") sf_eReco["year"] = "2018";
   else if (year=="2016-preVFP") sf_eReco["year"] = "2016preVFP";
   else if (year=="2016-postVFP") sf_eReco["year"] = "2016postVFP";
   else if (year=="2017") sf_eReco["year"] = "2017";
   else if (year=="2022-preEE") sf_eReco["year"] = "2022Re-recoBCD";
   else if (year=="2022-postEE") sf_eReco["year"] = "2022Re-recoE+PromptFG";
   else if (year=="2023-preBPix") sf_eReco["year"] = "2023PromptC";
   else if (year=="2023-postBPix") sf_eReco["year"] = "2023PromptD";
   else if (year=="2025") sf_eReco["year"] = "2025Prompt";
   else if (year=="2026") sf_eReco["year"] = "2025Prompt"; //FIXME

   map<string, correction::Variable::Type> sf_muID{
      {"eta", 1.1},
      {"pt", 34.0},
      {"scale_factors", "nominal"},
   };

   map<string, correction::Variable::Type> sf_lumi{
      {"NumTrueInteractions", 30},
      {"weights", "nominal"},
   };

   std::string filename_mueff = "output/output_mu_eff_" + year + "/muid_sf.root";
   TFile *f_mueff = new TFile(filename_mueff.c_str(), "READ");
   TH2F *h_muid_tight = (TH2F*) f_mueff->Get("h_sf_muon_tight");

   std::string filename_eleff = "output/output_el_eff_" + year + "/muid_sf.root";
   TFile *f_eleff = new TFile(filename_eleff.c_str(), "READ");
   TH2F *h_elid_tight = (TH2F*) f_eleff->Get("h_sf_electron_tight");

   std::string filename_trg = "output/output_trg_eff_" + year + "/trgsf_" + year + ".root";
   TFile *f_trgeff = new TFile(filename_trg.c_str(), "READ");
   TH2F *h_emu_trg = (TH2F*) f_trgeff->Get("h_trgsf_em");

   std::string filename_pueff = "putrack_weights" + year + ".root";
   TFile *f_pueff = new TFile(filename_pueff.c_str(), "READ");
   TGraphErrors *g_ntrackspu0 = (TGraphErrors*) f_pueff->Get("ntracks0");
   TGraphErrors *g_ntrackspu1 = (TGraphErrors*) f_pueff->Get("ntracks1");
   TGraphErrors *g_ntrackspu2 = (TGraphErrors*) f_pueff->Get("ntracks2");

   float max_mu_sip2d_tight=2.0;
   float max_mu_sip2d_loose=400000.0;
   float max_el_sip2d_tight=2.0;
   float max_el_sip2d_loose=400000.0;

   TH1F* h_cutflow = new TH1F("h_cutflow","h_cutflow",17,0,17); h_cutflow->Sumw2();
   TH1F* h_ptbalance1 = new TH1F("h_ptbalance1","h_ptbalance1",10,0,0.2); h_ptbalance1->Sumw2();
   TH1F* h_ptbalance1_corr = new TH1F("h_ptbalance1_corr","h_ptbalance1_corr",10,0,0.2); h_ptbalance1_corr->Sumw2();
   TH1F* h_ptbalance1_corrv2 = new TH1F("h_ptbalance1_corrv2","h_ptbalance1_corrv2",10,0,0.2); h_ptbalance1_corrv2->Sumw2();
   TH1F* h_ptbalance2 = new TH1F("h_ptbalance2","h_ptbalance2",10,0,0.2); h_ptbalance2->Sumw2();
   TH1F* h_ptbalance2_corr = new TH1F("h_ptbalance2_corr","h_ptbalance2_corr",10,0,0.2); h_ptbalance2_corr->Sumw2();

   Int_t nentries_wtn = (Int_t) arbre->GetEntries();

   for (Int_t i = 0; i < nentries_wtn; i++) {
	arbre->LoadTree(i);
        arbre->GetEntry(i);
        if (i % 10000 == 0) fprintf(stdout, "\r  Processed events: %8d of %8d ", i, nentries_wtn);
        fflush(stdout);

	h_cutflow->Fill(0.5,weight); 

        if (name=="signal_fid" or name=="signal_nonfid"){
           bool is_fiducial = true;
           if (sample=="mpmp_sda" or sample=="mpmp_el") is_fiducial=false;//only mumu scattering
	   int idx_el=-1; int idx_mu=-1; float tmp_pt_el=0; float tmp_pt_mu=0;
	   for (int k=0; k<4; ++k){
		   if (fabs(dressed_pdgId[k])==11 and dressed_pt[k]>tmp_pt_el){ idx_el=k; tmp_pt_el=dressed_pt[k];}
		   if (fabs(dressed_pdgId[k])==13 and dressed_pt[k]>tmp_pt_mu){ idx_mu=k; tmp_pt_mu=dressed_pt[k];}
	   }
           TLorentzVector my_genmu; my_genmu.SetPtEtaPhiM(dressed_pt[idx_mu],dressed_eta[idx_mu],dressed_phi[idx_mu], 0.105);
           TLorentzVector my_genel; my_genel.SetPtEtaPhiM(dressed_pt[idx_el],dressed_eta[idx_el],dressed_phi[idx_el], 0.0);
           if (dressed_pdgId[idx_mu]*dressed_pdgId[idx_el]<0) is_fiducial=false; // leading muons are SS
           if (dressed_pt[idx_mu]<24 and dressed_pt[idx_el]<24) is_fiducial=false; // leading muon pt
           if (dressed_pt[idx_mu]<13 or dressed_pt[idx_el]<13) is_fiducial=false; // second muon pt
           if (fabs(dressed_eta[idx_mu])>2.4) is_fiducial=false; // leading muon eta
           if (fabs(dressed_eta[idx_el])>2.5) is_fiducial=false; // second muon eta
           if ((my_genmu+my_genel).M()<4) is_fiducial=false; // invariant mass of leading muons
           if (my_genmu.DeltaR(my_genel)<1.0) is_fiducial=false; // DeltaR between leading muons
           if (fid_ntracks>0) is_fiducial=false; // no other track than the four leptons
           if (name=="signal_fid" and not is_fiducial) continue;
           if (name=="signal_nonfid" and is_fiducial) continue;
        }

	TLorentzVector my_mu;
	my_mu.SetPtEtaPhiM(mu_pt[0], mu_eta[0], mu_phi[0], 0.105);
        TLorentzVector my_ele;
        my_ele.SetPtEtaPhiM(el_pt[0], el_eta[0], el_phi[0], 0.);
	if (fabs(my_mu.Eta())>2.4) continue; 
        if (fabs(my_ele.Eta())>1.4442 and fabs(my_ele.Eta())<1.5660) continue;
        if (fabs(my_ele.Eta())>2.5) continue; 
	if (my_mu.DeltaR(my_ele)<1.0) continue;
	h_cutflow->Fill(1.5,weight);
	if (mu_pv[0]!=el_pv[0]) continue;
	h_cutflow->Fill(2.5,weight);
        //if (mu_associationQuality[0]<7 or el_associationQuality[0]<5) continue;
	//h_cutflow->Fill(3.5,weight);
	//if (mu_sip2d[0]>max_mu_sip2d_tight or el_sip2d[0]>max_el_sip2d_tight) continue;
	//h_cutflow->Fill(4.5,weight);

	// Trigger block
        bool is_mu8ele23=false;
        bool is_mu23ele12=false;
        bool is_isomu=false;
        if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026"){
           is_mu8ele23=(hlt_mu8_el23_DZ or hlt_mu12_el23_DZ);
           is_mu23ele12=(hlt_mu23_el12_DZ or hlt_mu23_el12);
           is_isomu=(hlt_isomu24);
        }
        else if (year=="2018"){
           is_mu8ele23=(hlt_mu8_el23_DZ);
           is_mu23ele12=(hlt_mu23_el12_DZ);
           is_isomu=(hlt_isomu24);
        }
        else if (year=="2017"){
           is_mu8ele23=(hlt_mu8_el23_DZ);
           is_mu23ele12=(hlt_mu23_el12_DZ);
           is_isomu=(hlt_isomu27);
        }
        else if (year=="2016-postVFP" and name=="data_obs"){
           is_mu8ele23=(hlt_mu8_el23_DZ);
           is_mu23ele12=(hlt_mu23_el12_DZ);
           is_isomu=(hlt_isomu24 or hlt_isotkmu24);
        }
        else if (year=="2016-preVFP" or (year=="2016-postVFP" and name!="data_obs")){
           is_mu8ele23=(hlt_mu8_el23);
           is_mu23ele12=(hlt_mu23_el12);
           is_isomu=(hlt_isomu24 or hlt_isotkmu24);
        }

        if (!mu_singlemutrg[0]) is_isomu=false;
	if (!is_mu8ele23 and !is_mu23ele12 and !is_isomu) continue;
	if (sample=="MuonEG" and is_isomu) continue;
        if ((sample=="SingleMuon" or sample=="Muon") and !is_isomu) continue;
	h_cutflow->Fill(3.5,weight);

	// Block ID/iso/charge
	bool is_ele_isolated=(el_MVAIDisoWP80[0] and el_associationQuality[0]>=5 and el_sip2d[0]<max_el_sip2d_tight and el_conversionveto[0] and el_chargeconsistent[0]);
	bool is_mu_isolated=(mu_pfiso[0]>0.50 and mu_associationQuality[0]>=7 and mu_sip2d[0]<max_mu_sip2d_tight);
	bool is_SS = (mu_charge[0]*el_charge[0]>0);

	bool has_extralepton=false;
        for (int ii=1; ii<n_mu; ++ii){
           TLorentzVector tmp_mu; tmp_mu.SetPtEtaPhiM(mu_pt[ii], mu_eta[ii], mu_phi[ii], 0.105);
           if (mu_rawiso[ii]<0.25 and my_mu.DeltaR(tmp_mu)>0.4 and my_ele.DeltaR(tmp_mu)>0.4 and mu_pv[0]==mu_pv[ii] and mu_sip2d[ii]<max_mu_sip2d_loose and mu_pt[ii]>5 and fabs(mu_eta[ii])<2.4 and mu_associationQuality[ii]>=7){
		has_extralepton=true;
           }
        }
        for (int ii=1; ii<n_el; ++ii){
           TLorentzVector tmp_el; tmp_el.SetPtEtaPhiM(el_pt[ii], el_eta[ii], el_phi[ii], 0.0);
           if (el_MVAIDisoWP90[ii] and my_mu.DeltaR(tmp_el)>0.4 and my_ele.DeltaR(tmp_el)>0.4 and mu_pv[0]==el_pv[ii] and el_sip2d[ii]<max_el_sip2d_loose and el_pt[ii]>7 and fabs(el_eta[ii])<2.5 and el_associationQuality[ii]>=5){
	      has_extralepton=true;
	   }
        }
	if (has_extralepton) continue; 
	h_cutflow->Fill(4.5,weight);

        // Block weights
	float ptbalance=(my_ele+my_mu).Pt()/(my_ele.Pt()+my_mu.Pt());
        float aweight=1.0;
        float pu_nom = 1.0;
        float pu_up=1.0;
        float pu_down=1.0;
        if (name!="data_obs"){
           if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight = aweight * l1prefiring;
	   if (name=="VG") aweight = aweight * function_ZGcorr->Eval(ptbalance);

	   aweight = aweight * h_emu_trg->GetBinContent(h_emu_trg->GetXaxis()->FindBin(my_mu.Pt()),h_emu_trg->GetYaxis()->FindBin(my_ele.Pt()));

	   sf_eID["pt"] = TMath::Max(10.0,my_ele.Pt());
	   sf_eID["eta"] = my_ele.Eta();
	   sf_eID["phi"] = my_ele.Phi();
	   if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026") aweight *= run(cset_electron, "Electron-ID-SF", sf_eID);
	   else if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_electron, "UL-Electron-ID-SF", sf_eID);
	   aweight = aweight* h_elid_tight->GetBinContent(h_elid_tight->GetXaxis()->FindBin(my_ele.Eta()),h_elid_tight->GetYaxis()->FindBin(my_ele.Pt()));

	   //e RECO
	   sf_eReco["pt"] = TMath::Max(10.0,my_ele.Pt());
           sf_eReco["eta"] = my_ele.Eta();
           sf_eReco["phi"] = my_ele.Phi();
	   if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018"){
	      if (my_ele.Pt()<20) sf_eReco["WorkingPoint"] = "RecoBelow20";
	      else sf_eReco["WorkingPoint"] = "RecoAbove20";
	      aweight *= run(cset_electron, "UL-Electron-ID-SF", sf_eReco);
	   }
	   else { 
	      if (year!="2025" and year!="2026" and my_ele.Pt()<20){ sf_eReco["WorkingPoint"] = "RecoBelow20"; aweight *= run(cset_electron, "Electron-ID-SF", sf_eReco);}
	      else if (my_ele.Pt()>=20 and my_ele.Pt()<75){ sf_eReco["WorkingPoint"] = "Reco20to75"; aweight *= run(cset_electron, "Electron-ID-SF", sf_eReco);}
	      else if (my_ele.Pt()>=75){ sf_eReco["WorkingPoint"] = "RecoAbove75"; aweight *= run(cset_electron, "Electron-ID-SF", sf_eReco);}
	   }

	   sf_muID["pt"] = TMath::Max(15.0,my_mu.Pt());
           sf_muID["eta"] = my_mu.Eta();
           aweight *= run(cset_muon, "NUM_MediumID_DEN_TrackerMuons", sf_muID);
	   if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026") aweight *= run(cset_muon, "NUM_TightPFIso_DEN_MediumID", sf_muID);
	   else if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_muon, "NUM_TightRelIso_DEN_MediumID", sf_muID);
	   aweight = aweight* h_muid_tight->GetBinContent(h_muid_tight->GetXaxis()->FindBin(my_mu.Eta()),h_muid_tight->GetYaxis()->FindBin(my_mu.Pt()));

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
	   else if (year=="2026") pu_nom = run(cset_lumi, "Cert_Collisions2025_391658_398903_Golden.json", sf_lumi);//FIXME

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

           if (name!="llscat") aweight=aweight*genWeight;
        }

	// Starting loop over uncertainties
	TLorentzVector save_mu=my_mu;
        TLorentzVector save_ele=my_ele;

        for (int k=0; k<nbhist; ++k){
           my_mu=save_mu;
	   my_ele=save_ele;

	   float weight2=1.0;
	   if (k==3) weight2 = scale_weight[0];
	   else if (k==4) weight2 = scale_weight[1];
	   else if (k==5) weight2 = scale_weight[3];
	   else if (k==6) weight2 = scale_weight[5];
	   else if (k==7) weight2 = scale_weight[7];
	   else if (k==8) weight2 = scale_weight[8];
	   else if (k>8 and k<109) weight2 = pdf_weight[k-9];
	   if (weight2<=0.5 or weight2>=2.5) weight2=1.0;

	   if (name=="VG"){
	      if (k==109) weight2= 1.0/function_ZGcorr->Eval(ptbalance);
	      else if (k==110) weight2= function_ZGcorr->Eval(ptbalance);
	   }

           if (k==1) weight2 = pu_up/pu_nom;
           else if (k==2) weight2 = pu_down/pu_nom;

           if (k==0) h_cutflow->Fill(5.5,weight*aweight);
	   if (my_ele.Pt()<13) continue; 
           if (my_mu.Pt()<13) continue;  
	   if (k==0) h_cutflow->Fill(6.5,weight*aweight);
           if (my_ele.Pt()<24 and my_mu.Pt()<24) continue;
	   if (k==0) h_cutflow->Fill(7.5,weight*aweight);
	   float mvis=(my_ele+my_mu).M();
	   if (mvis<4) continue;
	   if (k==0) h_cutflow->Fill(8.5,weight*aweight);

           int ntrk=-1;
	   int qtrk=0;
	   TLorentzVector trk; 
	   TLorentzVector trk_PU; trk_PU.SetPtEtaPhiM(pttrkfit5_PU,etatrkfit5_PU,phitrkfit5_PU,0.);
	   TLorentzVector trk_HS; trk_HS.SetPtEtaPhiM(pttrkfit5_HS,etatrkfit5_HS,phitrkfit5_HS,0.);
	   TLorentzVector trk_signal; trk_signal.SetPtEtaPhiM(pttrkfit5_signal,etatrkfit5_signal,phitrkfit5_signal,0.);
	   TLorentzVector trk_all; trk_all.SetPtEtaPhiM(pttrkfit5_all,etatrkfit5_all,phitrkfit5_all,0.);
           if (name=="data_obs"){ 
              ntrk=ntrkfit5_all; 
	      qtrk=qtrkfit5_all;
	      trk = trk_all;
	   }
           else {
	      ntrk=ntrkfit5_HS+ntrkfit5_PU; 
	      qtrk=qtrkfit5_HS+qtrkfit5_PU;
	      trk = trk_HS + trk_PU;
	   }

	   if ((name=="signal" or name=="signal_fid" or name=="signal_nonfid") and ntrk<=2){
                   float zvertex = pv_z + 0.5*(mu_dz[0]+mu_dz[1]);
                   if (ntrkfit5_PU==0) aweight = aweight * g_ntrackspu0->Eval(zvertex);
                   else if (ntrkfit5_PU==1) aweight = aweight * g_ntrackspu1->Eval(zvertex);
                   else if (ntrkfit5_PU==2) aweight = aweight * g_ntrackspu2->Eval(zvertex);
           }

	   ptbalance=(my_ele+my_mu).Pt()/(my_ele.Pt()+my_mu.Pt());
	   TLorentzVector extratrk; extratrk.SetPtEtaPhiM(trk.Pt(),trk.Eta(),trk.Phi(),0.);
	   float ptbalance_corr=(my_ele+my_mu+extratrk).Pt()/(my_ele.Pt()+my_mu.Pt()+extratrk.Pt());
	   float ptbalance_corrv2 = ptbalance;
	   if (ntrk==1 and qtrk*mu_charge[0]<0) ptbalance_corrv2 = ptbalance_corr;

           bool is_cat0=(is_ele_isolated and is_mu_isolated and ntrk==0);
           bool is_cat1=(is_ele_isolated and is_mu_isolated and ntrk==1);
           bool is_cat2=(is_ele_isolated and is_mu_isolated and ntrk==2);
           bool is_cat3=(is_ele_isolated and is_mu_isolated and ntrk==1 and qtrk*mu_charge[0]<0);
           bool is_cat4=(is_ele_isolated and is_mu_isolated and ntrk==2 and qtrk+mu_charge[0]+el_charge[0]==0);
           bool is_cat5=(is_ele_isolated and is_mu_isolated and ntrk==1 and qtrk*mu_charge[0]>0);
           bool is_cat6=(is_ele_isolated and is_mu_isolated and ntrk==2 and qtrk+mu_charge[0]+el_charge[0]!=0);
           bool is_cat7=(is_ele_isolated and is_mu_isolated and ntrk<3 and my_mu.Pt()>30);
	   bool is_cat8=(is_ele_isolated and is_mu_isolated and ntrk<3 and my_mu.Pt()<=30);

	   bool is_cat0R=(is_ele_isolated and is_mu_isolated and ntrk>=3 and ntrk<=10);
	   bool is_cat1R=(is_ele_isolated and is_mu_isolated and ntrk>=3 and ntrk<=10);
	   bool is_cat2R=(is_ele_isolated and is_mu_isolated and ntrk>=3 and ntrk<=10);
	   bool is_cat3R=(is_ele_isolated and is_mu_isolated and ntrk>=3 and ntrk<=10);
	   bool is_cat4R=(is_ele_isolated and is_mu_isolated and ntrk>=3 and ntrk<=10);
	   bool is_cat5R=(is_ele_isolated and is_mu_isolated and ntrk>=3 and ntrk<=10);
	   bool is_cat6R=(is_ele_isolated and is_mu_isolated and ntrk>=3 and ntrk<=10);
	   bool is_cat7R=(is_ele_isolated and is_mu_isolated and ntrk>=3 and ntrk<=10);
	   bool is_cat8R=(is_ele_isolated and is_mu_isolated and ntrk>=3 and ntrk<=10);

	   float var0 = ptbalance;
           float var1 = ptbalance_corr;
           float var2 = ptbalance_corr;
           float var3 = ptbalance_corr;
           float var4 = ptbalance_corr;
           float var5 = ptbalance;
           float var6 = ptbalance_corr;
           float var7 = ptbalance_corr;
           float var8 = ptbalance_corr;

	   if (is_SS){
	     if (is_cat1) h_ptbalance1->Fill(ptbalance);
	     if (is_cat1) h_ptbalance1_corr->Fill(ptbalance_corr);
	     if (is_cat1) h_ptbalance1_corrv2->Fill(ptbalance_corrv2);
	     if (is_cat2) h_ptbalance2->Fill(ptbalance);
             if (is_cat2) h_ptbalance2_corr->Fill(ptbalance_corr);

	     if (is_ele_isolated and k==0) h_cutflow->Fill(9.5,weight*aweight);
	     if (is_ele_isolated and is_mu_isolated and k==0) h_cutflow->Fill(10.5,weight*aweight);
	     if (k==0 and (is_cat0 or is_cat2 or is_cat3 or is_cat5))  h_cutflow->Fill(11.5,weight*aweight);
	     if (is_cat0) {
		     h0[k]->Fill(var0,weight*aweight*weight2); 
		     if (k==0) h_cutflow->Fill(12.5,weight*aweight);
	     }
             if (is_cat1) h1[k]->Fill(var1,weight*aweight*weight2);
             if (is_cat2) {
		     h2[k]->Fill(var2,weight*aweight*weight2); 
		     if (k==0) h_cutflow->Fill(15.5,weight*aweight);
	     }
             if (is_cat3) {
		     h3[k]->Fill(var3,weight*aweight*weight2); 
		     if (k==0) h_cutflow->Fill(13.5,weight*aweight);
	     }
             if (is_cat4) h4[k]->Fill(var4,weight*aweight*weight2);
             if (is_cat5) {
		     h5[k]->Fill(var5,weight*aweight*weight2); 
		     if (k==0) h_cutflow->Fill(14.5,weight*aweight);
	     }
             if (is_cat6) h6[k]->Fill(var6,weight*aweight*weight2);
             if (is_cat7) h7[k]->Fill(var7,weight*aweight*weight2);
             if (is_cat8) h8[k]->Fill(var8,weight*aweight*weight2);

             if (is_cat0R) h0R[k]->Fill(var0,weight*aweight*weight2);
             if (is_cat1R) h1R[k]->Fill(var1,weight*aweight*weight2);
             if (is_cat2R) h2R[k]->Fill(var2,weight*aweight*weight2);
             if (is_cat3R) h3R[k]->Fill(var3,weight*aweight*weight2);
             if (is_cat4R) h4R[k]->Fill(var4,weight*aweight*weight2);
             if (is_cat5R) h5R[k]->Fill(var5,weight*aweight*weight2);
             if (is_cat6R) h6R[k]->Fill(var6,weight*aweight*weight2);
             if (is_cat7R) h7R[k]->Fill(var7,weight*aweight*weight2);
             if (is_cat8R) h8R[k]->Fill(var8,weight*aweight*weight2);
	   }

	   float ptmax=my_ele.Pt();
	   if (ptmax>60) ptmax=59;
	   float chargemisid=h_chargemisid->GetBinContent(h_chargemisid->GetXaxis()->FindBin(ptmax),h_chargemisid->GetYaxis()->FindBin(fabs(my_ele.Eta())));
	   float f_misid=chargemisid/(1-chargemisid);
           if (!is_SS and is_ele_isolated and is_mu_isolated){
             if (is_cat0) h0OS[k]->Fill(var0,weight*aweight*weight2*f_misid);
             if (is_cat1) h1OS[k]->Fill(var1,weight*aweight*weight2*f_misid);
             if (is_cat2) h2OS[k]->Fill(var2,weight*aweight*weight2*f_misid);
             if (is_cat3) h3OS[k]->Fill(var3,weight*aweight*weight2*f_misid);
             if (is_cat4) h4OS[k]->Fill(var4,weight*aweight*weight2*f_misid);
             if (is_cat5) h5OS[k]->Fill(var5,weight*aweight*weight2*f_misid);
             if (is_cat6) h6OS[k]->Fill(var6,weight*aweight*weight2*f_misid);
             if (is_cat7) h7OS[k]->Fill(var7,weight*aweight*weight2*f_misid);
             if (is_cat8) h8OS[k]->Fill(var8,weight*aweight*weight2*f_misid);
           }

	   float mufr=0.0;
           float efr=0.0;

	   if (is_SS and is_ele_isolated and !is_mu_isolated ){
             if (is_cat0) h0_anti1[k]->Fill(var0,weight*aweight*weight2*mufr);
             if (is_cat1) h1_anti1[k]->Fill(var1,weight*aweight*weight2*mufr);
             if (is_cat2) h2_anti1[k]->Fill(var2,weight*aweight*weight2*mufr);
             if (is_cat3) h3_anti1[k]->Fill(var3,weight*aweight*weight2*mufr);
             if (is_cat4) h4_anti1[k]->Fill(var4,weight*aweight*weight2*mufr);
             if (is_cat5) h5_anti1[k]->Fill(var5,weight*aweight*weight2*mufr);
             if (is_cat6) h6_anti1[k]->Fill(var6,weight*aweight*weight2*mufr);
             if (is_cat7) h7_anti1[k]->Fill(var7,weight*aweight*weight2*mufr);
             if (is_cat8) h8_anti1[k]->Fill(var8,weight*aweight*weight2*mufr);

             if (is_cat0R) h0R_anti1[k]->Fill(var0,weight*aweight*weight2*mufr);
             if (is_cat1R) h1R_anti1[k]->Fill(var1,weight*aweight*weight2*mufr);
             if (is_cat2R) h2R_anti1[k]->Fill(var2,weight*aweight*weight2*mufr);
             if (is_cat3R) h3R_anti1[k]->Fill(var3,weight*aweight*weight2*mufr);
             if (is_cat4R) h4R_anti1[k]->Fill(var4,weight*aweight*weight2*mufr);
             if (is_cat5R) h5R_anti1[k]->Fill(var5,weight*aweight*weight2*mufr);
             if (is_cat6R) h6R_anti1[k]->Fill(var6,weight*aweight*weight2*mufr);
             if (is_cat7R) h7R_anti1[k]->Fill(var7,weight*aweight*weight2*mufr);
             if (is_cat8R) h8R_anti1[k]->Fill(var8,weight*aweight*weight2*mufr);
	   }

           if (is_SS and !is_ele_isolated and is_mu_isolated ){
             if (is_cat0) h0_anti2[k]->Fill(var0,weight*aweight*weight2*efr);
             if (is_cat1) h1_anti2[k]->Fill(var1,weight*aweight*weight2*efr);
             if (is_cat2) h2_anti2[k]->Fill(var2,weight*aweight*weight2*efr);
             if (is_cat3) h3_anti2[k]->Fill(var3,weight*aweight*weight2*efr);
             if (is_cat4) h4_anti2[k]->Fill(var4,weight*aweight*weight2*efr);
             if (is_cat5) h5_anti2[k]->Fill(var5,weight*aweight*weight2*efr);
             if (is_cat6) h6_anti2[k]->Fill(var6,weight*aweight*weight2*efr);
             if (is_cat7) h7_anti2[k]->Fill(var7,weight*aweight*weight2*efr);
             if (is_cat8) h8_anti2[k]->Fill(var8,weight*aweight*weight2*efr);

             if (is_cat0R) h0R_anti2[k]->Fill(var0,weight*aweight*weight2*efr);
             if (is_cat1R) h1R_anti2[k]->Fill(var1,weight*aweight*weight2*efr);
             if (is_cat2R) h2R_anti2[k]->Fill(var2,weight*aweight*weight2*efr);
             if (is_cat3R) h3R_anti2[k]->Fill(var3,weight*aweight*weight2*efr);
             if (is_cat4R) h4R_anti2[k]->Fill(var4,weight*aweight*weight2*efr);
             if (is_cat5R) h5R_anti2[k]->Fill(var5,weight*aweight*weight2*efr);
             if (is_cat6R) h6R_anti2[k]->Fill(var6,weight*aweight*weight2*efr);
             if (is_cat7R) h7R_anti2[k]->Fill(var7,weight*aweight*weight2*efr);
             if (is_cat8R) h8R_anti2[k]->Fill(var8,weight*aweight*weight2*efr);
	   }

           if (is_SS and !is_ele_isolated and !is_mu_isolated ){
             if (is_cat0) h0_anti0[k]->Fill(var0,weight*aweight*weight2*efr*mufr);
             if (is_cat1) h1_anti0[k]->Fill(var1,weight*aweight*weight2*efr*mufr);
             if (is_cat2) h2_anti0[k]->Fill(var2,weight*aweight*weight2*efr*mufr);
             if (is_cat3) h3_anti0[k]->Fill(var3,weight*aweight*weight2*efr*mufr);
             if (is_cat4) h4_anti0[k]->Fill(var4,weight*aweight*weight2*efr*mufr);
             if (is_cat5) h5_anti0[k]->Fill(var5,weight*aweight*weight2*efr*mufr);
             if (is_cat6) h6_anti0[k]->Fill(var6,weight*aweight*weight2*efr*mufr);
             if (is_cat7) h7_anti0[k]->Fill(var7,weight*aweight*weight2*efr*mufr);
             if (is_cat8) h8_anti0[k]->Fill(var8,weight*aweight*weight2*efr*mufr);

             if (is_cat0R) h0R_anti0[k]->Fill(var0,weight*aweight*weight2*efr*mufr);
             if (is_cat1R) h1R_anti0[k]->Fill(var1,weight*aweight*weight2*efr*mufr);
             if (is_cat2R) h2R_anti0[k]->Fill(var2,weight*aweight*weight2*efr*mufr);
             if (is_cat3R) h3R_anti0[k]->Fill(var3,weight*aweight*weight2*efr*mufr);
             if (is_cat4R) h4R_anti0[k]->Fill(var4,weight*aweight*weight2*efr*mufr);
             if (is_cat5R) h5R_anti0[k]->Fill(var5,weight*aweight*weight2*efr*mufr);
             if (is_cat6R) h6R_anti0[k]->Fill(var6,weight*aweight*weight2*efr*mufr);
             if (is_cat7R) h7R_anti0[k]->Fill(var7,weight*aweight*weight2*efr*mufr);
             if (is_cat8R) h8R_anti0[k]->Fill(var8,weight*aweight*weight2*efr*mufr);
	   }

	}

    } // end of loop over events
    TFile *fout = TFile::Open(output.c_str(), "RECREATE");
    fout->cd();
    h_cutflow->Write();
    cout<<h_cutflow->GetBinContent(17)<<endl;

    cout<<h7[0]->Integral()<<" "<<h8[0]->Integral()<<endl;

    h_ptbalance1_corr->Write();
    h_ptbalance1_corrv2->Write();
    h_ptbalance1->Write();
    h_ptbalance2_corr->Write();
    h_ptbalance2->Write();

    bool isMC=(name!="data_obs");
    WriteHistToFileEMu(fout, h0, name, "em2l_0", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h0_anti0, name, "em2l_0_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0_anti1, name, "em2l_0_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0_anti2, name, "em2l_0_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1, name, "em2l_1", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h1_anti0, name, "em2l_1_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1_anti1, name, "em2l_1_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1_anti2, name, "em2l_1_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2, name, "em2l_2", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h2_anti0, name, "em2l_2_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2_anti1, name, "em2l_2_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2_anti2, name, "em2l_2_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3, name, "em2l_3", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h3_anti0, name, "em2l_3_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3_anti1, name, "em2l_3_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3_anti2, name, "em2l_3_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4, name, "em2l_4", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h4_anti0, name, "em2l_4_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4_anti1, name, "em2l_4_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4_anti2, name, "em2l_4_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5, name, "em2l_5", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h5_anti0, name, "em2l_5_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5_anti1, name, "em2l_5_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5_anti2, name, "em2l_5_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6, name, "em2l_6", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h6_anti0, name, "em2l_6_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6_anti1, name, "em2l_6_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6_anti2, name, "em2l_6_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7, name, "em2l_7", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h7_anti0, name, "em2l_7_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7_anti1, name, "em2l_7_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7_anti2, name, "em2l_7_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8, name, "em2l_8", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h8_anti0, name, "em2l_8_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8_anti1, name, "em2l_8_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8_anti2, name, "em2l_8_anti2", uncertainties, isMC, nbhist, true, year);

    WriteHistToFileEMu(fout, h0R, name, "em2lR_0", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h0R_anti0, name, "em2lR_0_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0R_anti1, name, "em2lR_0_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0R_anti2, name, "em2lR_0_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1R, name, "em2lR_1", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h1R_anti0, name, "em2lR_1_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1R_anti1, name, "em2lR_1_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1R_anti2, name, "em2lR_1_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2R, name, "em2lR_2", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h2R_anti0, name, "em2lR_2_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2R_anti1, name, "em2lR_2_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2R_anti2, name, "em2lR_2_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3R, name, "em2lR_3", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h3R_anti0, name, "em2lR_3_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3R_anti1, name, "em2lR_3_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3R_anti2, name, "em2lR_3_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4R, name, "em2lR_4", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h4R_anti0, name, "em2lR_4_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4R_anti1, name, "em2lR_4_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4R_anti2, name, "em2lR_4_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5R, name, "em2lR_5", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h5R_anti0, name, "em2lR_5_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5R_anti1, name, "em2lR_5_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5R_anti2, name, "em2lR_5_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6R, name, "em2lR_6", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h6R_anti0, name, "em2lR_6_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6R_anti1, name, "em2lR_6_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6R_anti2, name, "em2lR_6_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7R, name, "em2lR_7", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h7R_anti0, name, "em2lR_7_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7R_anti1, name, "em2lR_7_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7R_anti2, name, "em2lR_7_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8R, name, "em2lR_8", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h8R_anti0, name, "em2lR_8_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8R_anti1, name, "em2lR_8_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8R_anti2, name, "em2lR_8_anti2", uncertainties, isMC, nbhist, true, year);

    WriteHistToFileEMu(fout, h0OS, name, "em2lOS_0", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h1OS, name, "em2lOS_1", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h2OS, name, "em2lOS_2", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h3OS, name, "em2lOS_3", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h4OS, name, "em2lOS_4", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h5OS, name, "em2lOS_5", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h6OS, name, "em2lOS_6", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h7OS, name, "em2lOS_7", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h8OS, name, "em2lOS_8", uncertainties, isMC, nbhist, isMC, year);

    fout->Close();
} 
