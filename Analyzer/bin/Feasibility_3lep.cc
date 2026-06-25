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


   int nbhist=1;
   if (name!="data_obs" and name!="signal") nbhist = 1 + 6+ 100; // nominal + scale + PDF
   if (name!="data_obs") nbhist = nbhist+2; //pileup
   if (name=="VG") nbhist = nbhist+2; //ZGcorr

   std::vector<TH1F*> h0;
   std::vector<TH1F*> h0R;
   std::vector<TH1F*> h0_anti0;
   std::vector<TH1F*> h0R_anti0;
   std::vector<TH1F*> h0_anti1;
   std::vector<TH1F*> h0R_anti1;
   std::vector<TH1F*> h0_anti2;
   std::vector<TH1F*> h0R_anti2;
   std::vector<TH1F*> h1;
   std::vector<TH1F*> h1R;
   std::vector<TH1F*> h1_anti0;
   std::vector<TH1F*> h1R_anti0;
   std::vector<TH1F*> h1_anti1;
   std::vector<TH1F*> h1R_anti1;
   std::vector<TH1F*> h1_anti2;
   std::vector<TH1F*> h1R_anti2;
   std::vector<TH1F*> h2;
   std::vector<TH1F*> h2R;
   std::vector<TH1F*> h2_anti0;
   std::vector<TH1F*> h2R_anti0;
   std::vector<TH1F*> h2_anti1;
   std::vector<TH1F*> h2R_anti1;
   std::vector<TH1F*> h2_anti2;
   std::vector<TH1F*> h2R_anti2;
   std::vector<TH1F*> h3;
   std::vector<TH1F*> h3R;
   std::vector<TH1F*> h3_anti0;
   std::vector<TH1F*> h3R_anti0;
   std::vector<TH1F*> h3_anti1;
   std::vector<TH1F*> h3R_anti1;
   std::vector<TH1F*> h3_anti2;
   std::vector<TH1F*> h3R_anti2;
   std::vector<TH1F*> h4;
   std::vector<TH1F*> h4R;
   std::vector<TH1F*> h4_anti0;
   std::vector<TH1F*> h4R_anti0;
   std::vector<TH1F*> h4_anti1;
   std::vector<TH1F*> h4R_anti1;
   std::vector<TH1F*> h4_anti2;
   std::vector<TH1F*> h4R_anti2;
   std::vector<TH1F*> h5;
   std::vector<TH1F*> h5R;
   std::vector<TH1F*> h5_anti0;
   std::vector<TH1F*> h5R_anti0;
   std::vector<TH1F*> h5_anti1;
   std::vector<TH1F*> h5R_anti1;
   std::vector<TH1F*> h5_anti2;
   std::vector<TH1F*> h5R_anti2;
   std::vector<TH1F*> h6;
   std::vector<TH1F*> h6R;
   std::vector<TH1F*> h6_anti0;
   std::vector<TH1F*> h6R_anti0;
   std::vector<TH1F*> h6_anti1;
   std::vector<TH1F*> h6R_anti1;
   std::vector<TH1F*> h6_anti2;
   std::vector<TH1F*> h6R_anti2;
   std::vector<TH1F*> h7;
   std::vector<TH1F*> h7R;
   std::vector<TH1F*> h7_anti0;
   std::vector<TH1F*> h7R_anti0;
   std::vector<TH1F*> h7_anti1;
   std::vector<TH1F*> h7R_anti1;
   std::vector<TH1F*> h7_anti2;
   std::vector<TH1F*> h7R_anti2;
   std::vector<TH1F*> h8;
   std::vector<TH1F*> h8R;
   std::vector<TH1F*> h8_anti0;
   std::vector<TH1F*> h8R_anti0;
   std::vector<TH1F*> h8_anti1;
   std::vector<TH1F*> h8R_anti1;
   std::vector<TH1F*> h8_anti2;
   std::vector<TH1F*> h8R_anti2;

   float bins0[] = {0,5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100};
   float bins1[] = {2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,35,40,45,50,55,60,65,70,75,80};
   float bins2[] = {2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,35,40,45,50,55,60,65,70,75,80};
   float bins3[] = {-2.5,-2.3,-2.1,-1.9,-1.7,-1.5,-1.3,-1.1,-0.9,-0.7,-0.5,-0.3,-0.1,0.1,0.3,0.5,0.7,0.9,1.1,1.3,1.5,1.7,1.9,2.1,2.3,2.5};
   float bins4[] = {-2.5,-2.3,-2.1,-1.9,-1.7,-1.5,-1.3,-1.1,-0.9,-0.7,-0.5,-0.3,-0.1,0.1,0.3,0.5,0.7,0.9,1.1,1.3,1.5,1.7,1.9,2.1,2.3,2.5};
   float bins5[] = {0,0.02,0.04,0.06,0.08,0.1,0.12,0.14,0.16,0.18,0.2,0.22,0.24,0.26,0.28,0.30,0.32,0.34,0.36,0.38,0.40,0.42,0.44,0.46,0.48,0.50,0.52,0.54,0.56,0.58,0.6,0.62,0.64,0.66,0.68,0.7,0.72,0.74,0.76,0.78,0.80,0.82,0.84,0.86,0.88,0.90,0.92,0.94,0.96,0.98,1.00};
   float bins6[] = {0,0.05,0.1,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8};
   float bins7[] = {0,0.02,0.04,0.06,0.08,0.1,0.12,0.14,0.16,0.18,0.2,0.22,0.24,0.26,0.28,0.30,0.32,0.34,0.36,0.38,0.40,0.42,0.44,0.46,0.48,0.50,0.52,0.54,0.56,0.58,0.6,0.62,0.64,0.66,0.68,0.7,0.72,0.74,0.76,0.78,0.80,0.82,0.84,0.86,0.88,0.90,0.92,0.94,0.96,0.98,1.00};
   float bins8[] = {0,0.05,0.1,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8};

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
   if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025") f_ZGcorr = new TFile("ZGcorr_run3.root");
   TF1* function_ZGcorr = (TF1*) f_ZGcorr->Get("fit_function");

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
   cout << "Loading JSON file: " << fname_lumi << endl;
   assert(fs::exists(fname_lumi));
   unique_ptr<correction::CorrectionSet> cset_lumi =correction::CorrectionSet::from_file(fname_lumi.string());

   map<string, correction::Variable::Type> sf_eID{
      {"year", "2024Prompt"},
      {"ValType", "sf"},
      {"WorkingPoint", "wp90iso"},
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

    map<string, correction::Variable::Type> sf_eReco{
      {"year", "2024Prompt"},
      {"ValType", "sf"},
      {"WorkingPoint", "RecoBelow20"},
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
   TH2F *h_muid_medium = (TH2F*) f_mueff->Get("h_sf_muon_medium");

   std::string filename_eleff = "output/output_el_eff_" + year + "/muid_sf.root";
   TFile *f_eleff = new TFile(filename_eleff.c_str(), "READ");
   TH2F *h_elid_medium = (TH2F*) f_eleff->Get("h_sf_electron_medium");

   std::string filename_trg = "output/output_trg_eff_" + year + "/trgsf_" + year + ".root";
   TFile *f_trgeff = new TFile(filename_trg.c_str(), "READ");
   TH2F *h_emu_trg = (TH2F*) f_trgeff->Get("h_trgsf_em");
   TH2F *h_mumu_trg = (TH2F*) f_trgeff->Get("h_trgsf_mm");


   float max_mu_sip2d_loose=4.0;
   float max_el_sip2d_loose=4.0;

   TH1F* h_cutflow = new TH1F("h_cutflow","h_cutflow",20,0,20); h_cutflow->Sumw2();

   Int_t nentries_wtn = (Int_t) arbre->GetEntries();

   for (Int_t i = 0; i < nentries_wtn; i++) {
	arbre->LoadTree(i);
        arbre->GetEntry(i);
        if (i % 10000 == 0) fprintf(stdout, "\r  Processed events: %8d of %8d ", i, nentries_wtn);
        fflush(stdout);

	if (n_mu+n_el<3) continue;
	h_cutflow->Fill(0.5); 

        int charge_el=0;
        int charge_mu=0;
	TLorentzVector my_mu;
	my_mu.SetPtEtaPhiM(mu_pt[0], mu_eta[0], mu_phi[0], 0.105);
	charge_mu=mu_charge[0];
        TLorentzVector my_ele;
        my_ele.SetPtEtaPhiM(el_pt[0], el_eta[0], el_phi[0], 0.);
	charge_el=el_charge[0];
	//if (charge_mu*charge_el<0) continue; //NEW SS leading emu
	if (fabs(my_mu.Eta())>2.4) continue;
        if (fabs(my_ele.Eta())>1.4442 and fabs(my_ele.Eta())<1.5660) continue;
        if (fabs(my_ele.Eta())>2.5) continue;
	if (my_mu.DeltaR(my_ele)<0.3) continue;
	h_cutflow->Fill(1.5);
	//if (mu_sip2d[0]>max_mu_sip2d_loose or el_sip2d[0]>max_el_sip2d_loose) continue;
	h_cutflow->Fill(2.5);
        if (mu_pv[0]!=el_pv[0]) continue;
	h_cutflow->Fill(3.5);
        //if (mu_associationQuality[0]<7 or el_associationQuality[0]<5) continue;
	h_cutflow->Fill(4.5);

	// Block ID/iso/charge
	bool is_ele_isolated=(el_MVAIDisoWP90[0] and el_sip2d[0]<max_el_sip2d_loose and el_associationQuality[0]>=5);
	bool is_mu_isolated=(mu_rawiso[0]<0.25 and mu_associationQuality[0]>=7 and mu_sip2d[0]<max_mu_sip2d_loose);
	if (!el_conversionveto[0]) continue;//FIXME
	h_cutflow->Fill(5.5);
	bool is_mu_real=false;
	bool is_el_real=false;
        if (name!="data_obs"){
	  if (el_genPart[0]==1 or el_genPart[0]==22 or el_genPart[0]==15) is_el_real=true;
          if (mu_genPart[0]==1 or mu_genPart[0]==15) is_mu_real=true;
	}

	bool is_extra_real=false;
	bool is_extra_isolated=false;
	TLorentzVector extramu; extramu.SetPtEtaPhiM(0,0,0,0);
	int n_extramu=0;
        TLorentzVector extrael; extrael.SetPtEtaPhiM(0,0,0,0);
        int n_extrael=0;
	int n_looseleptons = 0;
	bool has_ZLL=false;
        for (int ii=0; ii<n_mu-1; ++ii){
           TLorentzVector tmp_mu; tmp_mu.SetPtEtaPhiM(mu_pt[ii], mu_eta[ii], mu_phi[ii], 0.105);
           for (int jj=ii+1; jj<n_mu; ++jj){
              TLorentzVector tmp_mu2; tmp_mu2.SetPtEtaPhiM(mu_pt[jj], mu_eta[jj], mu_phi[jj], 0.105);
              if (mu_rawiso[ii]<0.4 and mu_rawiso[jj]<0.4 and mu_charge[ii]*mu_charge[jj]<0 and tmp_mu.DeltaR(tmp_mu2)>0.3 and fabs((tmp_mu+tmp_mu2).M()-91.15)<15 and mu_pv[ii]==mu_pv[jj] and mu_pt[ii]>5 and fabs(mu_eta[ii])<2.4 and mu_pt[jj]>5 and fabs(mu_eta[jj])<2.4){
                 has_ZLL=true;
              }
           }
        }
	for (int ii=0; ii<n_el-1; ++ii){
           TLorentzVector tmp_el; tmp_el.SetPtEtaPhiM(el_pt[ii], el_eta[ii], el_phi[ii], 0.);
           for (int jj=ii+1; jj<n_el; ++jj){
              TLorentzVector tmp_el2; tmp_el2.SetPtEtaPhiM(el_pt[jj], el_eta[jj], el_phi[jj], 0.);
              if (el_MVAIDisoWP90[ii] and el_MVAIDisoWP90[jj] and el_charge[ii]*el_charge[jj]<0 and tmp_el.DeltaR(tmp_el2)>0.3 and fabs((tmp_el+tmp_el2).M()-91.15)<15 and el_pv[ii]==el_pv[jj] and el_sip2d[ii]<max_el_sip2d_loose and el_pt[ii]>7 and fabs(el_eta[ii])<2.5 and el_sip2d[jj]<max_el_sip2d_loose and el_pt[jj]>7 and fabs(el_eta[jj])<2.5 and el_associationQuality[ii]>=5 and el_associationQuality[jj]>=5){
                 has_ZLL=true;
              }
           }
        }

        for (int ii=1; ii<n_mu; ++ii){
           TLorentzVector tmp_mu; tmp_mu.SetPtEtaPhiM(mu_pt[ii], mu_eta[ii], mu_phi[ii], 0.105);
           if (mu_charge[ii]*charge_mu<0 and my_mu.DeltaR(tmp_mu)>0.3 and my_ele.DeltaR(tmp_mu)>0.3 and mu_pv[0]==mu_pv[ii] and mu_pt[ii]>5 and fabs(mu_eta[ii])<2.4){
	      extramu=tmp_mu;
	      is_extra_isolated = (mu_rawiso[ii]<0.25 and mu_associationQuality[ii]>=7 and mu_sip2d[ii]<max_mu_sip2d_loose);
	      n_extramu++;
	      if (name!="data_obs" and (mu_genPart[ii]==1 or mu_genPart[ii]==15)) is_extra_real=true;
	   }
	   if (mu_rawiso[ii]<0.4 and my_mu.DeltaR(tmp_mu)>0.3 and my_ele.DeltaR(tmp_mu)>0.3 and mu_pv[0]==mu_pv[ii] and mu_sip2d[ii]<max_mu_sip2d_loose and mu_pt[ii]>5 and fabs(mu_eta[ii])<2.4){
              n_looseleptons++;
           }
        }
        for (int ii=1; ii<n_el; ++ii){
           TLorentzVector tmp_el; tmp_el.SetPtEtaPhiM(el_pt[ii], el_eta[ii], el_phi[ii], 0.0);
           if (el_conversionveto[ii] and el_MVAIDisoWP90[ii] and el_charge[ii]*charge_el<0 and my_ele.DeltaR(tmp_el)>0.3 and my_mu.DeltaR(tmp_el)>0.3 and el_pv[0]==el_pv[ii] and el_pt[ii]>7 and fabs(el_eta[ii])<2.5){
              extrael=tmp_el;
              is_extra_isolated = (el_MVAIDisoWP90[ii] and el_losthits[ii]>=0 and el_associationQuality[ii]>=5 and el_sip2d[ii]<max_el_sip2d_loose);
              n_extrael++;
	      if (name!="data_obs" and (el_genPart[ii]==1 or el_genPart[ii]==22 or el_genPart[ii]==15)) is_extra_real=true;
	   }
	   if (el_conversionveto[ii] and el_MVAIDisoWP90[ii] and my_ele.DeltaR(tmp_el)>0.3 and my_mu.DeltaR(tmp_el)>0.3 and el_pv[0]==el_pv[ii] and el_sip2d[ii]<max_el_sip2d_loose and el_pt[ii]>7 and fabs(el_eta[ii])<2.5){
              n_looseleptons++;
           }
        }

	if (has_ZLL) continue; 
	h_cutflow->Fill(6.5);
	if (n_extrael!=1 and n_extramu!=1) continue;
	h_cutflow->Fill(7.5);
	if (n_looseleptons>n_extramu+n_extrael) continue;
	h_cutflow->Fill(8.5);
        if (name!="data_obs" and !is_extra_real) continue;

        if (n_extrael==1 and !is_ele_isolated) continue;
        else if (n_extramu==1 and !is_mu_isolated) continue;
	h_cutflow->Fill(10.5);
        if (name!="data_obs" and n_extrael==1 and !is_mu_real) continue;
        else if (name!="data_obs" and n_extramu==1 and !is_el_real) continue;
	h_cutflow->Fill(11.5);

	// Block trigger 
	bool is_mu8ele23=false;
        bool is_mu23ele12=false;
        bool is_isomu=false;
        bool is_mu17_mu8=false;
	if (year=="2018"){
           is_mu8ele23=(hlt_mu8_el23_DZ);
           is_mu23ele12=(hlt_mu23_el12_DZ);
           is_isomu=(hlt_isomu24);
           is_mu17_mu8 = (hlt_mu17_mu8_DZ_mass3p8);
	}

	if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025"){
           is_mu8ele23=(hlt_mu8_el23_DZ);
           is_mu23ele12=(hlt_mu23_el12_DZ);
           is_isomu=(hlt_isomu24);
           is_mu17_mu8 = (hlt_mu17_mu8_DZ_mass3p8);
        }

        if (year=="2017"){
           is_mu8ele23=(hlt_mu8_el23_DZ);
           is_mu23ele12=(hlt_mu23_el12_DZ);
           is_isomu=(hlt_isomu27);
           is_mu17_mu8 = (hlt_mu17_mu8_DZ_mass3p8 or hlt_mu17_mu8_DZ_mass8);
        }

        if (year=="2016-postVFP" and name=="data_obs"){
           is_mu8ele23=(hlt_mu8_el23_DZ);
           is_mu23ele12=(hlt_mu23_el12_DZ);
           is_isomu=(hlt_isomu24 or hlt_isotkmu24);
           is_mu17_mu8 = (hlt_mu17_mu8 or hlt_mu17_mu8_DZ or hlt_mu17_tkmu8 or hlt_mu17_tkmu8_DZ or hlt_tkmu17_tkmu8 or hlt_tkmu17_tkmu8_DZ);
        }

        if (year=="2016-preVFP" or (year=="2016-postVFP" and name!="data_obs")){
           is_mu8ele23=(hlt_mu8_el23);
           is_mu23ele12=(hlt_mu23_el12);
           is_isomu=(hlt_isomu24 or hlt_isotkmu24);
           is_mu17_mu8 = (hlt_mu17_mu8 or hlt_mu17_mu8_DZ or hlt_mu17_tkmu8 or hlt_mu17_tkmu8_DZ or hlt_tkmu17_tkmu8 or hlt_tkmu17_tkmu8_DZ);
        }

        if (n_extramu==0){ //eem
	    if (!is_mu8ele23 and !is_mu23ele12 and !is_isomu) continue;
	}
	h_cutflow->Fill(12.5);
        if (n_extramu==1){//emm
	    if ((extramu.Pt()>18 or my_mu.Pt()>18) and !is_isomu and !is_mu17_mu8) continue;
	    if ((extramu.Pt()<=18 and my_mu.Pt()<=18) and !is_mu8ele23 and !is_mu23ele12 and !is_isomu) continue;
	}
	h_cutflow->Fill(13.5);

        if (sample=="MuonEG" and (is_isomu or is_mu17_mu8)) continue;
        if (sample=="DoubleMuon" and ((is_isomu or is_mu8ele23 or is_mu23ele12) or !is_mu17_mu8)) continue;
        if (sample=="SingleMuon" and !is_isomu) continue;
	if (sample=="Muon" and !(is_isomu or is_mu17_mu8)) continue;

        // Block weights
	float ptbalance = (my_ele+my_mu).Pt()/(my_ele.Pt()+my_mu.Pt());
        float aweight=1.0;
        float pu_nom = 1.0;
        float pu_up=1.0;
        float pu_down=1.0;
        if (name!="data_obs"){
           aweight = aweight * l1prefiring;

           if (name=="VG") aweight = aweight * function_ZGcorr->Eval(ptbalance);

	   if (n_extramu==0) aweight = aweight * h_emu_trg->GetBinContent(h_emu_trg->GetXaxis()->FindBin(my_mu.Pt()),h_emu_trg->GetYaxis()->FindBin(my_ele.Pt()));
           else aweight = aweight * h_mumu_trg->GetBinContent(h_mumu_trg->GetXaxis()->FindBin(my_mu.Pt()),h_mumu_trg->GetYaxis()->FindBin(extramu.Pt()));

           sf_eID["pt"] = TMath::Max(10.0,my_ele.Pt());
           sf_eID["eta"] = my_ele.Eta();
	   sf_eID["phi"] = my_ele.Phi();
           if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026") aweight *= run(cset_electron, "Electron-ID-SF", sf_eID);
           if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_electron, "UL-Electron-ID-SF", sf_eID);
	   aweight = aweight* h_elid_medium->GetBinContent(h_elid_medium->GetXaxis()->FindBin(my_ele.Eta()),h_elid_medium->GetYaxis()->FindBin(my_ele.Pt()));

           sf_eReco["pt"] = TMath::Max(10.0,my_ele.Pt());
           sf_eReco["eta"] = my_ele.Eta();
           sf_eReco["phi"] = my_ele.Phi();
           if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018"){
              if (my_ele.Pt()<20) sf_eReco["WorkingPoint"] = "RecoBelow20";
              else sf_eReco["WorkingPoint"] = "RecoAbove20";
              aweight *= run(cset_electron, "UL-Electron-ID-SF", sf_eReco);
           }
           else if (year!="2025"){ //FIXME
              if (my_ele.Pt()<20) sf_eReco["WorkingPoint"] = "RecoBelow20";
              else if (my_ele.Pt()<75) sf_eReco["WorkingPoint"] = "Reco20to75";
              else sf_eReco["WorkingPoint"] = "RecoAbove75";
              aweight *= run(cset_electron, "Electron-ID-SF", sf_eReco);
           }

           sf_muID["pt"] = TMath::Max(10.0,my_mu.Pt());
	   if (year!="2024") sf_muID["pt"] = TMath::Max(15.0,my_mu.Pt());
           sf_muID["eta"] = my_mu.Eta();
           aweight *= run(cset_muon, "NUM_MediumID_DEN_TrackerMuons", sf_muID);
           if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026") aweight *= run(cset_muon, "NUM_LoosePFIso_DEN_MediumID", sf_muID);
	   if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_muon, "NUM_LooseRelIso_DEN_MediumID", sf_muID);
	   aweight = aweight* h_muid_medium->GetBinContent(h_muid_medium->GetXaxis()->FindBin(my_mu.Eta()),h_muid_medium->GetYaxis()->FindBin(my_mu.Pt()));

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

           aweight = aweight * pu_nom;

	   if (n_extrael==1){
	      sf_eID["pt"] = TMath::Max(10.0,extrael.Pt());
              sf_eID["eta"] = extrael.Eta();
	      sf_eID["phi"] = extrael.Phi();
              if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026") aweight *= run(cset_electron, "Electron-ID-SF", sf_eID);
              if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_electron, "UL-Electron-ID-SF", sf_eID);
	      aweight = aweight* h_elid_medium->GetBinContent(h_elid_medium->GetXaxis()->FindBin(extrael.Eta()),h_elid_medium->GetYaxis()->FindBin(extrael.Pt()));

              sf_eReco["pt"] = TMath::Max(10.0,extrael.Pt());
              sf_eReco["eta"] = extrael.Eta();
              sf_eReco["phi"] = extrael.Phi();
              if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018"){
                 if (extrael.Pt()<20) sf_eReco["WorkingPoint"] = "RecoBelow20";
                 else sf_eReco["WorkingPoint"] = "RecoAbove20";
                 aweight *= run(cset_electron, "UL-Electron-ID-SF", sf_eReco);
              }
              else{
                 if (extrael.Pt()<20) sf_eReco["WorkingPoint"] = "RecoBelow20";
                 else if (extrael.Pt()<75) sf_eReco["WorkingPoint"] = "Reco20to75";
                 else sf_eReco["WorkingPoint"] = "RecoAbove75";
                 aweight *= run(cset_electron, "Electron-ID-SF", sf_eReco);
	      }
	   } 
	   if (n_extramu==1){
	      sf_muID["pt"] = TMath::Max(10.0,extramu.Pt());
	      if (year!="2024") sf_muID["pt"] = TMath::Max(15.0,extramu.Pt());
              sf_muID["eta"] = extramu.Eta();
              aweight *= run(cset_muon, "NUM_MediumID_DEN_TrackerMuons", sf_muID);
              if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026") aweight *= run(cset_muon, "NUM_LoosePFIso_DEN_MediumID", sf_muID);
	      if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018") aweight *= run(cset_muon, "NUM_LooseRelIso_DEN_MediumID", sf_muID);
	      aweight = aweight* h_muid_medium->GetBinContent(h_muid_medium->GetXaxis()->FindBin(extramu.Eta()),h_muid_medium->GetYaxis()->FindBin(extramu.Pt()));
	   }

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

	   if (my_ele.Pt()<7 or my_mu.Pt()<5) continue;  //FIXME check increasing
	   h_cutflow->Fill(14.5);
	   if (n_extramu>0 and my_mu.Pt()<18 and my_ele.Pt()<24) continue; //emm
	   h_cutflow->Fill(15.5);
	   if (n_extramu==0 and extrael.Pt()<24 and my_mu.Pt()<24 and my_ele.Pt()<24) continue; //eem
	   if (n_extramu==0 and my_mu.Pt()<13) continue;
	   h_cutflow->Fill(16.5);

	   float mvis=(my_ele+my_mu).M();
	   if (mvis<4) continue;
	   if (n_extramu==1 and ((my_mu+extramu).M()<4 or (my_ele+extramu).M()<4)) continue;
           if (n_extrael==1 and ((my_mu+extrael).M()<4 or (my_ele+extrael).M()<4)) continue;
	   h_cutflow->Fill(17.5);
	   float smallest_DR = my_ele.DeltaR(my_mu);
           if (n_extrael==1){
	      if (my_ele.DeltaR(extrael)<smallest_DR) smallest_DR=my_ele.DeltaR(extrael);
              if (my_mu.DeltaR(extrael)<smallest_DR) smallest_DR=my_mu.DeltaR(extrael);
	   }
           if (n_extramu==1){
              if (my_ele.DeltaR(extramu)<smallest_DR) smallest_DR=my_ele.DeltaR(extramu);
              if (my_mu.DeltaR(extramu)<smallest_DR) smallest_DR=my_mu.DeltaR(extramu);
           }

           if (n_extrael==1 and (my_mu+my_ele+extrael).M()>85 and (my_mu+my_ele+extrael).M()<95) continue; //FIXME consider relaxing
           if (n_extramu==1 and (my_mu+my_ele+extramu).M()>75 and (my_mu+my_ele+extramu).M()<100) continue;
	   h_cutflow->Fill(18.5);

           ptbalance = (my_ele+my_mu).Pt()/(my_ele.Pt()+my_mu.Pt());
	   if (n_extramu==1) ptbalance = (my_ele+my_mu+extramu).Pt()/(my_ele.Pt()+my_mu.Pt()+extramu.Pt());
           if (n_extrael==1) ptbalance = (my_ele+my_mu+extrael).Pt()/(my_ele.Pt()+my_mu.Pt()+extrael.Pt());
	   if (n_extramu==1 and n_extrael==1) ptbalance = (my_ele+my_mu+extramu+extrael).Pt()/(my_ele.Pt()+my_mu.Pt()+extramu.Pt()+extrael.Pt());

           /*int ntrk=ntrk_prompt+ntrk_nonprompt;
           if (name=="llscat" and rnd.Rndm()<0.3) ntrk=ntrk_PU+ntrk_signal;
           else if (name=="data_obs") ntrk=ntrk_all;
           else ntrk=ntrk_HS+ntrk_PU;*/
           int ntrk=-1;
	   //int qtrk=0;
           if (name=="llscat" and rnd.Rndm()<10.3) {
              ntrk=ntrkfit4_PU+ntrkfit4_signal; 
	      //qtrk=qtrkfit4_PU+qtrkfit4_signal;
	   }// 30% elastic
           else if (name=="data_obs"){ 
	      ntrk=ntrkfit4_all; 
	      //qtrk=qtrkfit4_all;
	   }
           else {
	      ntrk=ntrkfit4_HS+ntrkfit4_PU; 
	      //qtrk=qtrkfit4_HS+qtrkfit4_PU;
	   }
           //if (ntrk==1 and qtrk+mu_charge[0]+el_charge[0]!=0) continue;
	   //

	   bool selection = PuppiMET_pt<3000;// and ((n_extrael==1 and extrael.Pt()<40) or (n_extramu==1 and extramu.Pt()<40)) and fabs(my_ele.Eta())<1.5);
	   if (!selection) continue;

	   bool are_all_isolated = (is_extra_isolated and is_mu_isolated and is_ele_isolated);

           bool is_cat0=(are_all_isolated and mvis>0 and ptbalance<0.05);
           bool is_cat1=(are_all_isolated and mvis>0 and ptbalance<0.05);
           bool is_cat2=(are_all_isolated and mvis>0 and ptbalance<0.05);
           bool is_cat3=(are_all_isolated and mvis>0 and ptbalance<0.05);
           bool is_cat4=(are_all_isolated and mvis>0 and ptbalance<0.05);
           bool is_cat5=(are_all_isolated and n_extrael==1 and ntrk>=3);
           bool is_cat6=(are_all_isolated and n_extrael==1 and ntrk<3);
           bool is_cat7=(are_all_isolated and n_extramu==1 and n_extrael==0 and ntrk>=3);
           bool is_cat8=(are_all_isolated and n_extramu==1 and n_extrael==0 and ntrk<3);

           bool is_cat0R=(mvis>0 and ptbalance<0.05);
           bool is_cat1R=(mvis>0 and ptbalance<0.05);
           bool is_cat2R=(mvis>0 and ptbalance<0.05);
           bool is_cat3R=(mvis>0 and ptbalance<0.05);
           bool is_cat4R=(mvis>0 and ptbalance<0.05);
           bool is_cat5R=(n_extrael==1 and ntrk>=2);
           bool is_cat6R=(((!are_all_isolated and ntrk<3) or (ntrk>=3 and ntrk<6)) and n_extrael==1);
           bool is_cat7R=(n_extramu==1 and n_extrael==0 and ntrk>=3);
           bool is_cat8R=(((!are_all_isolated and ntrk<3) or (ntrk>=3 and ntrk<6)) and n_extramu==1 and n_extrael==0);

	   float var0 = ntrk;
           float var1 = extrael.Pt();
           float var2 = extramu.Pt();
           float var3 = my_ele.Eta();
           float var4 = my_mu.Eta();
           float var5 = ptbalance;
           float var6 = ptbalance;
           float var7 = ptbalance;//PuppiMET_pt;//mvis; //FIXME
           float var8 = ptbalance;

	   //if (is_extra_isolated and ((n_extrael==1 and is_mu_isolated) or (n_extramu==1 and is_ele_isolated))){
	   if (true){//FIXME
	     if (is_extra_isolated and is_mu_isolated and is_ele_isolated) h_cutflow->Fill(19.5);

	     if (is_cat0) h0[k]->Fill(var0,weight*aweight*weight2);
             if (is_cat1) h1[k]->Fill(var1,weight*aweight*weight2);
             if (is_cat2) h2[k]->Fill(var2,weight*aweight*weight2);
             if (is_cat3) h3[k]->Fill(var3,weight*aweight*weight2);
             if (is_cat4) h4[k]->Fill(var4,weight*aweight*weight2);
             if (is_cat5) h5[k]->Fill(var5,weight*aweight*weight2);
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

	   float mufr=0.0;
           float efr=0.0;
	   float wfr=mufr;
	   if (n_extrael==1) wfr=efr;

           float mufr2=0.0;
           float efr2=0.0;
           float wfr2=mufr2;
           if (n_extramu==1) wfr2=efr2;

	   if (!is_extra_isolated and ((n_extrael==1 and !is_mu_isolated) or (n_extramu==1 and !is_ele_isolated))){
             if (is_cat0) h0_anti0[k]->Fill(var0,weight*aweight*weight2*wfr*wfr2);
             if (is_cat1) h1_anti0[k]->Fill(var1,weight*aweight*weight2*wfr*wfr2);
             if (is_cat2) h2_anti0[k]->Fill(var2,weight*aweight*weight2*wfr*wfr2);
             if (is_cat3) h3_anti0[k]->Fill(var3,weight*aweight*weight2*wfr*wfr2);
             if (is_cat4) h4_anti0[k]->Fill(var4,weight*aweight*weight2*wfr*wfr2);
             if (is_cat5) h5_anti0[k]->Fill(var5,weight*aweight*weight2*wfr*wfr2);
             if (is_cat6) h6_anti0[k]->Fill(var6,weight*aweight*weight2*wfr*wfr2);
             if (is_cat7) h7_anti0[k]->Fill(var7,weight*aweight*weight2*wfr*wfr2);
             if (is_cat8) h8_anti0[k]->Fill(var8,weight*aweight*weight2*wfr*wfr2);

             if (is_cat0R) h0R_anti0[k]->Fill(var0,weight*aweight*weight2*wfr*wfr2);
             if (is_cat1R) h1R_anti0[k]->Fill(var1,weight*aweight*weight2*wfr*wfr2);
             if (is_cat2R) h2R_anti0[k]->Fill(var2,weight*aweight*weight2*wfr*wfr2);
             if (is_cat3R) h3R_anti0[k]->Fill(var3,weight*aweight*weight2*wfr*wfr2);
             if (is_cat4R) h4R_anti0[k]->Fill(var4,weight*aweight*weight2*wfr*wfr2);
             if (is_cat5R) h5R_anti0[k]->Fill(var5,weight*aweight*weight2*wfr*wfr2);
             if (is_cat6R) h6R_anti0[k]->Fill(var6,weight*aweight*weight2*wfr*wfr2);
             if (is_cat7R) h7R_anti0[k]->Fill(var7,weight*aweight*weight2*wfr*wfr2);
             if (is_cat8R) h8R_anti0[k]->Fill(var8,weight*aweight*weight2*wfr*wfr2);
	   }

           if (!is_extra_isolated and ((n_extrael==1 and is_mu_isolated) or (n_extramu==1 and is_ele_isolated))){
             if (is_cat0) h0_anti1[k]->Fill(var0,weight*aweight*weight2*wfr);
             if (is_cat1) h1_anti1[k]->Fill(var1,weight*aweight*weight2*wfr);
             if (is_cat2) h2_anti1[k]->Fill(var2,weight*aweight*weight2*wfr);
             if (is_cat3) h3_anti1[k]->Fill(var3,weight*aweight*weight2*wfr);
             if (is_cat4) h4_anti1[k]->Fill(var4,weight*aweight*weight2*wfr);
             if (is_cat5) h5_anti1[k]->Fill(var5,weight*aweight*weight2*wfr);
             if (is_cat6) h6_anti1[k]->Fill(var6,weight*aweight*weight2*wfr);
             if (is_cat7) h7_anti1[k]->Fill(var7,weight*aweight*weight2*wfr);
             if (is_cat8) h8_anti1[k]->Fill(var8,weight*aweight*weight2*wfr);

             if (is_cat0R) h0R_anti1[k]->Fill(var0,weight*aweight*weight2*wfr);
             if (is_cat1R) h1R_anti1[k]->Fill(var1,weight*aweight*weight2*wfr);
             if (is_cat2R) h2R_anti1[k]->Fill(var2,weight*aweight*weight2*wfr);
             if (is_cat3R) h3R_anti1[k]->Fill(var3,weight*aweight*weight2*wfr);
             if (is_cat4R) h4R_anti1[k]->Fill(var4,weight*aweight*weight2*wfr);
             if (is_cat5R) h5R_anti1[k]->Fill(var5,weight*aweight*weight2*wfr);
             if (is_cat6R) h6R_anti1[k]->Fill(var6,weight*aweight*weight2*wfr);
             if (is_cat7R) h7R_anti1[k]->Fill(var7,weight*aweight*weight2*wfr);
             if (is_cat8R) h8R_anti1[k]->Fill(var8,weight*aweight*weight2*wfr);
           }

           if (is_extra_isolated and ((n_extrael==1 and !is_mu_isolated) or (n_extramu==1 and !is_ele_isolated))){

             if (is_cat0) h0_anti2[k]->Fill(var0,weight*aweight*weight2*wfr2);
             if (is_cat1) h1_anti2[k]->Fill(var1,weight*aweight*weight2*wfr2);
             if (is_cat2) h2_anti2[k]->Fill(var2,weight*aweight*weight2*wfr2);
             if (is_cat3) h3_anti2[k]->Fill(var3,weight*aweight*weight2*wfr2);
             if (is_cat4) h4_anti2[k]->Fill(var4,weight*aweight*weight2*wfr2);
             if (is_cat5) h5_anti2[k]->Fill(var5,weight*aweight*weight2*wfr2);
             if (is_cat6) h6_anti2[k]->Fill(var6,weight*aweight*weight2*wfr2);
             if (is_cat7) h7_anti2[k]->Fill(var7,weight*aweight*weight2*wfr2);
             if (is_cat8) h8_anti2[k]->Fill(var8,weight*aweight*weight2*wfr2);

             if (is_cat0R) h0R_anti2[k]->Fill(var0,weight*aweight*weight2*wfr2);
             if (is_cat1R) h1R_anti2[k]->Fill(var1,weight*aweight*weight2*wfr2);
             if (is_cat2R) h2R_anti2[k]->Fill(var2,weight*aweight*weight2*wfr2);
             if (is_cat3R) h3R_anti2[k]->Fill(var3,weight*aweight*weight2*wfr2);
             if (is_cat4R) h4R_anti2[k]->Fill(var4,weight*aweight*weight2*wfr2);
             if (is_cat5R) h5R_anti2[k]->Fill(var5,weight*aweight*weight2*wfr2);
             if (is_cat6R) h6R_anti2[k]->Fill(var6,weight*aweight*weight2*wfr2);
             if (is_cat7R) h7R_anti2[k]->Fill(var7,weight*aweight*weight2*wfr2);
             if (is_cat8R) h8R_anti2[k]->Fill(var8,weight*aweight*weight2*wfr2);
           }
	}

    } // end of loop over events
    TFile *fout = TFile::Open(output.c_str(), "RECREATE");
    fout->cd();
    h_cutflow->Write();
    cout<<h_cutflow->GetBinContent(20)<<endl;

    cout<<h0[0]->Integral()<<" "<<h1[0]->Integral()<<endl;

    bool isMC=(name!="data_obs");
    WriteHistToFileEMu(fout, h0, name, "em3l_0", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h0R, name, "em3lR_0", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h0_anti0, name, "em3l_0_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0R_anti0, name, "em3lR_0_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0_anti1, name, "em3l_0_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0R_anti1, name, "em3lR_0_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0_anti2, name, "em3l_0_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h0R_anti2, name, "em3lR_0_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1, name, "em3l_1", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h1R, name, "em3lR_1", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h1_anti0, name, "em3l_1_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1R_anti0, name, "em3lR_1_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1_anti1, name, "em3l_1_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1R_anti1, name, "em3lR_1_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1_anti2, name, "em3l_1_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h1R_anti2, name, "em3lR_1_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2, name, "em3l_2", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h2R, name, "em3lR_2", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h2_anti0, name, "em3l_2_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2R_anti0, name, "em3lR_2_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2_anti1, name, "em3l_2_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2R_anti1, name, "em3lR_2_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2_anti2, name, "em3l_2_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h2R_anti2, name, "em3lR_2_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3, name, "em3l_3", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h3R, name, "em3lR_3", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h3_anti0, name, "em3l_3_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3R_anti0, name, "em3lR_3_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3_anti1, name, "em3l_3_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3R_anti1, name, "em3lR_3_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3_anti2, name, "em3l_3_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h3R_anti2, name, "em3lR_3_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4, name, "em3l_4", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h4R, name, "em3lR_4", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h4_anti0, name, "em3l_4_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4R_anti0, name, "em3lR_4_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4_anti1, name, "em3l_4_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4R_anti1, name, "em3lR_4_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4_anti2, name, "em3l_4_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h4R_anti2, name, "em3lR_4_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5, name, "em3l_5", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h5R, name, "em3lR_5", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h5_anti0, name, "em3l_5_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5R_anti0, name, "em3lR_5_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5_anti1, name, "em3l_5_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5R_anti1, name, "em3lR_5_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5_anti2, name, "em3l_5_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h5R_anti2, name, "em3lR_5_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6, name, "em3l_6", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h6R, name, "em3lR_6", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h6_anti0, name, "em3l_6_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6R_anti0, name, "em3lR_6_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6_anti1, name, "em3l_6_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6R_anti1, name, "em3lR_6_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6_anti2, name, "em3l_6_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h6R_anti2, name, "em3lR_6_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7, name, "em3l_7", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h7R, name, "em3lR_7", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h7_anti0, name, "em3l_7_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7R_anti0, name, "em3lR_7_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7_anti1, name, "em3l_7_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7R_anti1, name, "em3lR_7_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7_anti2, name, "em3l_7_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h7R_anti2, name, "em3lR_7_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8, name, "em3l_8", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h8R, name, "em3lR_8", uncertainties, isMC, nbhist, isMC, year);
    WriteHistToFileEMu(fout, h8_anti0, name, "em3l_8_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8R_anti0, name, "em3lR_8_anti0", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8_anti1, name, "em3l_8_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8R_anti1, name, "em3lR_8_anti1", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8_anti2, name, "em3l_8_anti2", uncertainties, isMC, nbhist, true, year);
    WriteHistToFileEMu(fout, h8R_anti2, name, "em3lR_8_anti2", uncertainties, isMC, nbhist, true, year);

    fout->Close();
} 
