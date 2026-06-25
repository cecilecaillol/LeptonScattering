#include <TH2F.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <TGraph.h>
#include <TGraphAsymmErrors.h>
#include "TMultiGraph.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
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
#include "gen_Tree.h"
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

    std::string input = *(argv + 1);
    std::string output = *(argv + 2);

    TFile *f_Double = new TFile(input.c_str());
    cout<<"XXXXXXXXXXXXX "<<input.c_str()<<" XXXXXXXXXXXX"<<endl;
    TTree *arbre = (TTree*) f_Double->Get("demo/tree_gen");

    cout.setf(ios::fixed, ios::floatfield);
    cout.precision(10);

    arbre->SetBranchAddress("pt1", &pt1);
    arbre->SetBranchAddress("pt2", &pt2);
    arbre->SetBranchAddress("pt3", &pt3);
    arbre->SetBranchAddress("pt4", &pt4);

    arbre->SetBranchAddress("eta1", &eta1);
    arbre->SetBranchAddress("eta2", &eta2);
    arbre->SetBranchAddress("eta3", &eta3);
    arbre->SetBranchAddress("eta4", &eta4);

    arbre->SetBranchAddress("phi1", &phi1);
    arbre->SetBranchAddress("phi2", &phi2);
    arbre->SetBranchAddress("phi3", &phi3);
    arbre->SetBranchAddress("phi4", &phi4);

    arbre->SetBranchAddress("q1", &q1);
    arbre->SetBranchAddress("q2", &q2);
    arbre->SetBranchAddress("q3", &q3);
    arbre->SetBranchAddress("q4", &q4);

    arbre->SetBranchAddress("pdgid1", &pdgid1);
    arbre->SetBranchAddress("pdgid2", &pdgid2);
    arbre->SetBranchAddress("pdgid3", &pdgid3);
    arbre->SetBranchAddress("pdgid4", &pdgid4);

   TH1F* h_pt1 = new TH1F("h_pt1","h_pt1",50,0,50); h_pt1->Sumw2();
   TH1F* h_pt2 = new TH1F("h_pt2","h_pt2",50,0,50); h_pt2->Sumw2();
   TH1F* h_pt3 = new TH1F("h_pt3","h_pt3",50,0,25); h_pt3->Sumw2();
   TH1F* h_pt4 = new TH1F("h_pt4","h_pt4",50,0,25); h_pt4->Sumw2();

   TH1F* h_eta1 = new TH1F("h_eta1","h_eta1",50,-7,7); h_eta1->Sumw2();
   TH1F* h_eta2 = new TH1F("h_eta2","h_eta2",50,-7,7); h_eta2->Sumw2();
   TH1F* h_eta3 = new TH1F("h_eta3","h_eta3",50,-7,7); h_eta3->Sumw2();
   TH1F* h_eta4 = new TH1F("h_eta4","h_eta4",50,-7,7); h_eta4->Sumw2();

   TH1F* h_ptbalance_12 = new TH1F("h_ptbalance_12","h_ptbalance_12",50,0,0.5); h_ptbalance_12->Sumw2();
   TH1F* h_ptbalance_123 = new TH1F("h_ptbalance_123","h_ptbalance_123",50,0,0.5); h_ptbalance_123->Sumw2();
   TH1F* h_ptbalance_1234 = new TH1F("h_ptbalance_1234","h_ptbalance_1234",50,0,0.5); h_ptbalance_1234->Sumw2();

   TH1F* h_dr12 = new TH1F("h_dr12","h_dr12",60,0,6); h_dr12->Sumw2();
   TH1F* h_os12 = new TH1F("h_os12","h_os12",3,-1,2); h_os12->Sumw2();

   Int_t nentries_wtn = (Int_t) arbre->GetEntries();

   for (Int_t i = 0; i < nentries_wtn; i++) {
	arbre->LoadTree(i);
        arbre->GetEntry(i);
        if (i % 10000 == 0) fprintf(stdout, "\r  Processed events: %8d of %8d ", i, nentries_wtn);
        fflush(stdout);

	TLorentzVector l1;
	TLorentzVector l2;
	TLorentzVector l3;
	TLorentzVector l4;
	l1.SetPtEtaPhiM(pt1,eta1,phi1,0.105);
	l2.SetPtEtaPhiM(pt2,eta2,phi2,0.105);
	l3.SetPtEtaPhiM(pt3,eta3,phi3,0.105);
	l4.SetPtEtaPhiM(pt4,eta4,phi4,0.105);

	h_pt1->Fill(pt1);
	h_pt2->Fill(pt2);
	h_pt3->Fill(pt3);
	h_pt4->Fill(pt4);

	h_eta1->Fill(eta1);
        h_eta2->Fill(eta2);
        h_eta3->Fill(eta3);
        h_eta4->Fill(eta4);

	h_os12->Fill(q1*q2);
	h_dr12->Fill(l1.DeltaR(l2));

	h_ptbalance_12->Fill((l1+l2).Pt()/(l1.Pt()+l2.Pt()));
	h_ptbalance_123->Fill((l1+l2+l3).Pt()/(l1.Pt()+l2.Pt()+l3.Pt()));
	h_ptbalance_1234->Fill((l1+l2+l3+l4).Pt()/(l1.Pt()+l2.Pt()+l3.Pt()+l4.Pt()));


    } // end of loop over events

    TFile *fout = TFile::Open(output.c_str(), "RECREATE");
    fout->cd();

    h_pt1->Write();
    h_pt2->Write();
    h_pt3->Write();
    h_pt4->Write();
    h_eta1->Write();
    h_eta2->Write();
    h_eta3->Write();
    h_eta4->Write();
    h_ptbalance_12->Write();
    h_ptbalance_123->Write();
    h_ptbalance_1234->Write();
    h_dr12->Write();
    h_os12->Write();

    fout->Close();
} 
