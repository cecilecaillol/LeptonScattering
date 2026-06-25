#include "TH2F.h"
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
#include "emu_Tree.h"
#include "myHelper.h"

#include "correction.h"
#include <cassert>
#include <filesystem>
#include <iostream>

using namespace std;

int main(int argc, char** argv) {

    std::string year = *(argv + 1);
    std::string input = *(argv + 2);
    std::string output = *(argv + 3);
    std::string sample = *(argv + 4);
    std::string name = *(argv + 5);

    TFile *f_Double = new TFile(input.c_str());
    cout<<"XXXXXXXXXXXXX "<<input.c_str()<<" XXXXXXXXXXXX"<<endl;
    TTree *arbre = (TTree*) f_Double->Get("demo/tree_fid");

    float ngen=0;
    TH1F *h_step = (TH1F*) f_Double->Get("demo/step");
    ngen=h_step->GetBinContent(2);

    cout.setf(ios::fixed, ios::floatfield);
    cout.precision(10);

    arbre->SetBranchAddress("dressed_pdgId", &dressed_pdgId);
    arbre->SetBranchAddress("dressed_pt", &dressed_pt);
    arbre->SetBranchAddress("dressed_eta", &dressed_eta);
    arbre->SetBranchAddress("dressed_phi", &dressed_phi);
    arbre->SetBranchAddress("fid_ntracks", &fid_ntracks);

    TH1F* h_eff_fid = new TH1F("h_eff_fid", "h_eff_fid", 10, 0, 10); h_eff_fid->Sumw2();

    float xsweight=1.0;
    float xs=1.0;
    if (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018"){
       if (sample=="mpmp_el"){ xs=0.95*2*0.1214942E-03; xsweight=1000*xs/ngen;}
       else if (sample=="mpmp_sda"){ xs=0.80*4*0.9074653E-04; xsweight=1000*xs/ngen;}
       else if (sample=="epmp_el"){ xs=0.95*2*0.2603104E-03; xsweight=1000*xs/ngen;}
       else if (sample=="epmp_sda"){ xs=0.80*4*0.1552812E-03; xsweight=1000*xs/ngen;}
    }
    else if (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025"){
       if (sample=="mpmp_el"){ xs=0.95*2*0.1299955E-03; xsweight=1000*xs/ngen;}
       else if (sample=="mpmp_sda"){ xs=0.80*4*0.9487243E-04; xsweight=1000*xs/ngen;}
       else if (sample=="epmp_el"){ xs=0.95*2*0.2772766E-03; xsweight=1000*xs/ngen;}
       else if (sample=="epmp_sda"){ xs=0.80*4*0.1580448E-03; xsweight=1000*xs/ngen;}
    }

    Int_t nentries_wtn = (Int_t) arbre->GetEntries();

    for (Int_t i = 0; i < nentries_wtn; i++) {
        arbre->LoadTree(i);
        arbre->GetEntry(i);
        if (i % 10000 == 0) fprintf(stdout, "\r  Processed events: %8d of %8d ", i, nentries_wtn);
        fflush(stdout);

	// emu
	if (sample=="epmp_el" or sample=="epmp_sda"){
	   h_eff_fid->Fill(0.5, xsweight);
           int idx_el=-1; int idx_mu=-1; float tmp_pt_el=0; float tmp_pt_mu=0;
           for (int k=0; k<4; ++k){
                   if (fabs(dressed_pdgId[k])==11 and dressed_pt[k]>tmp_pt_el){ idx_el=k; tmp_pt_el=dressed_pt[k];}
                   if (fabs(dressed_pdgId[k])==13 and dressed_pt[k]>tmp_pt_mu){ idx_mu=k; tmp_pt_mu=dressed_pt[k];}
           }
           TLorentzVector my_genmu; my_genmu.SetPtEtaPhiM(dressed_pt[idx_mu],dressed_eta[idx_mu],dressed_phi[idx_mu], 0.105);
           TLorentzVector my_genel; my_genel.SetPtEtaPhiM(dressed_pt[idx_el],dressed_eta[idx_el],dressed_phi[idx_el], 0.0);
           if (dressed_pdgId[idx_mu]*dressed_pdgId[idx_el]>0) {
		   h_eff_fid->Fill(1.5, xsweight);
		   if (dressed_pt[idx_mu]>24 or dressed_pt[idx_el]>24) {
			   h_eff_fid->Fill(2.5, xsweight);
			   if (dressed_pt[idx_mu]>13 and dressed_pt[idx_el]>13){
				   h_eff_fid->Fill(3.5, xsweight);
				   if (fabs(dressed_eta[idx_mu])<2.4 and fabs(dressed_eta[idx_el])<2.5){
					   h_eff_fid->Fill(4.5, xsweight);
					   if ((my_genmu+my_genel).M()>4){
						   h_eff_fid->Fill(5.5, xsweight);
						   if (my_genmu.DeltaR(my_genel)>1.0){
							   h_eff_fid->Fill(6.5, xsweight);
							   if (fid_ntracks==0){
								   h_eff_fid->Fill(7.5, xsweight);
							   }
						   }
					   }
				   }
			   }
		   }
	   }
        }

	// mumu
        if (sample=="mpmp_el" or sample=="mpmp_sda"){
	   h_eff_fid->Fill(0.5, xsweight);
           std::vector<int> idx(4);   // fixed size
           std::iota(idx.begin(), idx.end(), 0);
           std::sort(idx.begin(), idx.end(), [&](int a, int b) {
               return dressed_pt[a] > dressed_pt[b];
           });
           TLorentzVector my_genmu1; my_genmu1.SetPtEtaPhiM(dressed_pt[idx[0]],dressed_eta[idx[0]],dressed_phi[idx[0]], 0.105);
           TLorentzVector my_genmu2; my_genmu2.SetPtEtaPhiM(dressed_pt[idx[1]],dressed_eta[idx[1]],dressed_phi[idx[1]], 0.105);
           if (dressed_pdgId[idx[0]]*dressed_pdgId[idx[1]]>0){
		   h_eff_fid->Fill(1.5, xsweight);
		   if (dressed_pt[idx[0]]>18){
			   h_eff_fid->Fill(2.5, xsweight);
			   if (dressed_pt[idx[1]]>13){
				   h_eff_fid->Fill(3.5, xsweight);
				   if (fabs(dressed_eta[idx[0]])<2.4 and fabs(dressed_eta[idx[1]])<2.4){
					   h_eff_fid->Fill(4.5, xsweight);
					   if ((my_genmu1+my_genmu2).M()>4){
						   h_eff_fid->Fill(5.5, xsweight);
						   if (my_genmu1.DeltaR(my_genmu2)>1.0){
							   h_eff_fid->Fill(6.5, xsweight);
							   if (fid_ntracks==0){
								   h_eff_fid->Fill(7.5, xsweight);
							   }
						   }
					   }
				   }
			   }
		   }
	   } 
	}
    }

    TFile *fout = TFile::Open(output.c_str(), "RECREATE");
    fout->cd();
    h_eff_fid->Write();
    fout->Close();
}

