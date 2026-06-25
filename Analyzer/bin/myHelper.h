#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <utility>
#include <map>
#include <string>
#include "TH1F.h"
#include "TH2F.h"
#include "TTree.h"
#include "TFile.h"
#include "TSystem.h"
#include "TMath.h" //M_PI is in TMath
#include "TRandom3.h"
#include <TLorentzVector.h>


float get_xsweight(std::string sample, std::string year, float ngen){
    float xs=1.0; float weight=1.0; float luminosity=59560.0;
    if (year=="2017") luminosity=42070.0;
    else if (year=="2016-preVFP") luminosity=19520.0;
    else if (year=="2016-postVFP") luminosity=16810.0;
    else if (year=="2025") luminosity=110590.0;
    else if (year=="2026") luminosity=25800.0; 
    else if (year=="2024") luminosity=109820.0;
    else if (year=="2023-preBPix") luminosity=17960.0;
    else if (year=="2023-postBPix") luminosity=9680.0;
    else if (year=="2022-preEE") luminosity=7990.0;
    else if (year=="2022-postEE") luminosity=26672.0;
    std::cout<<luminosity<<std::endl;
    if (year=="2017" or year=="2016-preVFP" or year=="2016-postVFP" or year=="2018"){
       if (sample=="Z" or sample=="DY" or sample=="ZL" or sample=="ZTT" or sample=="ZJ" or sample=="ZLL"){ xs=6077.2; weight=luminosity*xs/ngen;}
       else if (sample=="DYemu"){ xs=0.95*2025.7*(0.178+0.174)*(0.178+0.174); weight=luminosity*xs/ngen;}//FIXME
       else if (sample=="TTTo2L2Nu"){ xs=833.0*0.1061; weight=luminosity*xs/ngen;}
       else if (sample=="TTToSemiLeptonic"){ xs=791*0.4392; weight=luminosity*xs/ngen;}
       else if (sample=="TTToHadronic"){ xs=791*0.4544; weight=luminosity*xs/ngen;}
       else if (sample=="ZZ4L"){ xs=1.325; weight=luminosity*xs/ngen;}
       else if (sample=="ZZ2L2Q"){ xs=3.22; weight=luminosity*xs/ngen;}
       else if (sample=="ZZ2Q2L"){ xs=3.22; weight=luminosity*xs/ngen;}
       else if (sample=="WZ3LNu"){ xs=5.056; weight=luminosity*xs/ngen;}
       else if (sample=="VV2L2Nu"){ xs=11.09+0.9738; weight=luminosity*xs/ngen;}
       else if (sample=="WW2L2Nu"){ xs=10.48; weight=luminosity*xs/ngen;}
       else if (sample=="WZ2L2Q"){ xs=6.419; weight=luminosity*xs/ngen;}
       else if (sample=="WZ2Q2L"){ xs=6.419; weight=luminosity*xs/ngen;}
       else if (sample=="ZZ2L2Nu"){ xs=0.9738; weight=luminosity*xs/ngen;}
       else if (sample=="WZ"){ xs=47.13; weight=luminosity*xs/ngen;}
       else if (sample=="WZmin0p1"){ xs=58.59; weight=luminosity*xs/ngen;}
       else if (sample=="WW"){ xs=118.7; weight=luminosity*xs/ngen;}
       else if (sample=="W"){ xs=61527.5; weight=luminosity*xs/ngen;}
       else if (sample=="TTW"){ xs=0.6105; weight=luminosity*xs/ngen;}
       else if (sample=="TTZ"){ xs=0.77; weight=luminosity*xs/ngen;}
       else if (sample=="TTG"){ xs=3.782; weight=luminosity*xs/ngen;}
       else if (sample=="WWW"){ xs=0.3895; weight=luminosity*xs/ngen;}
       else if (sample=="WWZ"){ xs=0.3597; weight=luminosity*xs/ngen;}
       else if (sample=="WZZ"){ xs=0.1759; weight=luminosity*xs/ngen;} 
       else if (sample=="ZZZ"){ xs=0.01574; weight=luminosity*xs/ngen;}
       else if (sample=="WWDPS"){ xs=0.1729; weight=luminosity*xs/ngen;}
       else if (sample=="TG"){ xs=2.997; weight=luminosity*xs/ngen;}
       else if (sample=="WG"){ xs=191.2; weight=luminosity*xs/ngen;}
       else if (sample=="WWG"){ xs=0.2147; weight=luminosity*xs/ngen;}
       else if (sample=="ZG"){ xs=173.9; weight=luminosity*xs/ngen;}
       else if (sample=="ST_tW_top"){ xs=39.65; weight=luminosity*xs/ngen;}
       else if (sample=="ST_tW_antitop"){ xs=39.65; weight=luminosity*xs/ngen;}
       else if (sample=="ST_t_top"){ xs=134.2; weight=luminosity*xs/ngen;}
       else if (sample=="ST_t_antitop"){ xs=80.0; weight=luminosity*xs/ngen;}
       else if (sample=="GGTT"){ xs=1.161*0.008735; weight=luminosity*xs/ngen;}
       else if (sample=="GGWW"){ xs=0.00656; weight=luminosity*xs/ngen;} // new 1/137
       else if (sample=="GGEE"){ xs=0.303; weight=luminosity*xs/ngen;}
       else if (sample=="GGMM"){ xs=0.303; weight=luminosity*xs/ngen;}
       else if (sample=="GGTT_Ctb20"){ xs=1.048*0.0403; weight=luminosity*xs/ngen;} // new 1/137
       else if (sample=="llscat"){ xs=0.017; weight=luminosity*xs/ngen;}
       else if (sample=="llscat_ptl8"){ xs=0.006; weight=luminosity*xs/ngen;}
       else if (sample=="mmscat"){ xs=2*0.0001252275; weight=luminosity*xs/ngen;}
       else if (sample=="mmscat_dissociative"){ xs=2*0.00006505502; weight=luminosity*xs/ngen;}
       else if (sample=="mmscat_semi"){ xs=2*2*0.00008245433; weight=luminosity*xs/ngen;}
       else if (sample=="mpmp_el"){ xs=0.95*2*0.1214942E-03; weight=luminosity*xs/ngen;}
       else if (sample=="mpmp_sda"){ xs=0.80*4*0.9074653E-04; weight=luminosity*xs/ngen;}
       else if (sample=="epmp_el"){ xs=0.95*2*0.2603104E-03; weight=luminosity*xs/ngen;}
       else if (sample=="epmp_sda"){ xs=0.80*4*0.1552812E-03; weight=luminosity*xs/ngen;}
       else if (sample=="GGEE_el"){ xs=0.286; weight=luminosity*xs/ngen;}
       else if (sample=="GGEE_elinel"){ xs=0.414; weight=luminosity*xs/ngen;}
       else if (sample=="GGEE_inelel"){ xs=0.414; weight=luminosity*xs/ngen;}
       else if (sample=="GGEE_inel"){ xs=0.160; weight=luminosity*xs/ngen;}
       else if (sample=="GGMM_el"){ xs=0.285; weight=luminosity*xs/ngen;}
       else if (sample=="GGMM_elinel"){ xs=0.413; weight=luminosity*xs/ngen;}
       else if (sample=="GGMM_inelel"){ xs=0.413; weight=luminosity*xs/ngen;}
       else if (sample=="GGMM_inel"){ xs=0.160; weight=luminosity*xs/ngen;}
       else weight=1.0;
    }
    else{
       if (sample=="Z" or sample=="DY" or sample=="ZL" or sample=="ZTT" or sample=="ZJ" or sample=="ZLL"){ xs=6345.99; weight=luminosity*xs/ngen;}
       else if (sample=="DYmumu" or sample=="DYee" or sample=="DYtautau"){ xs=6345.99/3; weight=luminosity*xs/ngen;}
       else if (sample=="TTTo2L2Nu"){ xs=923.6*0.1061; weight=luminosity*xs/ngen;}
       else if (sample=="TTToSemiLeptonic"){ xs=923.6*0.4392; weight=luminosity*xs/ngen;}
       else if (sample=="TTToHadronic"){ xs=923.6*0.4544; weight=luminosity*xs/ngen;}
       else if (sample=="ZZ4L"){ xs=1.65; weight=luminosity*xs/ngen;}
       else if (sample=="ZZ2L2Q"){ xs=8.08; weight=luminosity*xs/ngen;}
       else if (sample=="ZZ2Q2L"){ xs=8.08; weight=luminosity*xs/ngen;}
       else if (sample=="WZ3LNu"){ xs=5.31; weight=luminosity*xs/ngen;}
       else if (sample=="VV2L2Nu"){ xs=11.09+0.9738; weight=luminosity*xs/ngen;}
       else if (sample=="WW2L2Nu"){ xs=12.98; weight=luminosity*xs/ngen;}
       else if (sample=="WZ2L2Q"){ xs=8.17; weight=luminosity*xs/ngen;}
       else if (sample=="WZ2Q2L"){ xs=8.17; weight=luminosity*xs/ngen;}
       else if (sample=="ZZ2L2Nu"){ xs=1.19; weight=luminosity*xs/ngen;}
       else if (sample=="WZ"){ xs=47.13; weight=luminosity*xs/ngen;}
       else if (sample=="WZmin0p1"){ xs=58.59; weight=luminosity*xs/ngen;}
       else if (sample=="WW"){ xs=118.7; weight=luminosity*xs/ngen;}
       else if (sample=="W"){ xs=61527.5; weight=luminosity*xs/ngen;}
       else if (sample=="TTW"){ xs=0.2502; weight=luminosity*xs/ngen;}
       else if (sample=="TTZlow"){ xs=0.03949; weight=luminosity*xs/ngen;}
       else if (sample=="TTZhigh"){ xs=0.08646; weight=luminosity*xs/ngen;}
       else if (sample=="TTG"){ xs=3.782; weight=luminosity*xs/ngen;}
       else if (sample=="TTG10to100"){ xs=4.216; weight=luminosity*xs/ngen;}
       else if (sample=="TTG100to200"){ xs=0.4114; weight=luminosity*xs/ngen;}
       else if (sample=="TTG200"){ xs=0.1284; weight=luminosity*xs/ngen;}
       else if (sample=="WWW"){ xs=0.23280; weight=luminosity*xs/ngen;}
       else if (sample=="WWZ"){ xs=0.18510; weight=luminosity*xs/ngen;}
       else if (sample=="WZZ"){ xs=0.06206; weight=luminosity*xs/ngen;}
       else if (sample=="ZZZ"){ xs=0.01591; weight=luminosity*xs/ngen;}
       else if (sample=="WWDPS"){ xs=2.19; weight=luminosity*xs/ngen;} 
       else if (sample=="TG"){ xs=2.997; weight=luminosity*xs/ngen;}
       else if (sample=="WG"){ xs=671.454; weight=luminosity*xs/ngen;}
       else if (sample=="WG100to200"){ xs=2.221; weight=luminosity*xs/ngen;}
       else if (sample=="WG10to100"){ xs=662.2; weight=luminosity*xs/ngen;}
       else if (sample=="WG200to400"){ xs=0.2908; weight=luminosity*xs/ngen;}
       else if (sample=="WG400to600"){ xs=0.02231; weight=luminosity*xs/ngen;}
       else if (sample=="WG600"){ xs=0.004907; weight=luminosity*xs/ngen;}
       else if (sample=="WWG"){ xs=0.2147; weight=luminosity*xs/ngen;}
       else if (sample=="ZGlow"){ xs=88.0; weight=luminosity*xs/ngen;}
       else if (sample=="ZGlow10to100"){ xs=88.17; weight=luminosity*xs/ngen;}
       else if (sample=="ZGlow100to200"){ xs=0.2413; weight=luminosity*xs/ngen;}
       else if (sample=="ZGlow200"){ xs=0.02224; weight=luminosity*xs/ngen;}
       else if (sample=="ZGhigh"){ xs=126.7; weight=luminosity*xs/ngen;}
       else if (sample=="ZGhigh10to100"){ xs=126.6; weight=luminosity*xs/ngen;}
       else if (sample=="ZGhigh100to200"){ xs=0.3493; weight=luminosity*xs/ngen;}
       else if (sample=="ZGhigh200"){ xs=0.04723; weight=luminosity*xs/ngen;}
       else if (sample=="ZGhigh200to400"){ xs=0.04331; weight=luminosity*xs/ngen;}
       else if (sample=="ZGhigh400to600"){ xs=0.00313; weight=luminosity*xs/ngen;}
       else if (sample=="ZGhigh600"){ xs=0.0006528; weight=luminosity*xs/ngen;}
       else if (sample=="ST_tW_top"){ xs=39.65; weight=luminosity*xs/ngen;}
       else if (sample=="ST_tW_antitop"){ xs=39.65; weight=luminosity*xs/ngen;}
       else if (sample=="ST_t_top"){ xs=134.2; weight=luminosity*xs/ngen;}
       else if (sample=="ST_t_antitop"){ xs=80.0; weight=luminosity*xs/ngen;}
       else if (sample=="llscat"){ xs=0.017; weight=luminosity*xs/ngen;}
       else if (sample=="llscat_ptl8"){ xs=0.006; weight=luminosity*xs/ngen;}
       else if (sample=="mmscat"){ xs=2*0.0001252275; weight=luminosity*xs/ngen;}
       else if (sample=="mmscat_dissociative"){ xs=2*0.00006505502; weight=luminosity*xs/ngen;}
       else if (sample=="mmscat_semi"){ xs=2*2*0.00008245433; weight=luminosity*xs/ngen;}
       else if (sample=="mpmp_el"){ xs=0.95*2*0.1299955E-03; weight=luminosity*xs/ngen;}
       else if (sample=="mpmp_sda"){ xs=0.80*4*0.9487243E-04; weight=luminosity*xs/ngen;}
       else if (sample=="epmp_el"){ xs=0.95*2*0.2772766E-03; weight=luminosity*xs/ngen;}
       else if (sample=="epmp_sda"){ xs=0.80*4*0.1580448E-03; weight=luminosity*xs/ngen;}
       else weight=1.0;
    }
    return weight;
}

float norm_F(float x, float y){
    return sqrt(x*x+y*y);
}

float TMass_F(float pt3lep, float px3lep, float py3lep, float met, float metPhi) {
    return sqrt(pow(pt3lep + met, 2) - pow(px3lep + met * cos(metPhi), 2) - pow(py3lep + met * sin(metPhi), 2));
}


void WriteHistToFileEMu(TFile* myfile, std::vector<TH1F*> hist, std::string name, TString dir_name, TString uncertainties[1], bool isMC, int nbhist, bool write_uncertainties, std::string year){
    TString postfix="";
    bool is_SR = (dir_name=="em2l_0" or dir_name=="em2l_1"  or dir_name=="em2l_2"  or dir_name=="em2l_3"  or dir_name=="em2l_4"  or dir_name=="em2l_5"  or dir_name=="em2l_6"  or dir_name=="em2l_7"  or dir_name=="em2l_8"  or dir_name=="em2l_9" or
		    dir_name=="em3l_0" or dir_name=="em3l_1"  or dir_name=="em3l_2"  or dir_name=="em3l_3"  or dir_name=="em3l_4"  or dir_name=="em3l_5"  or dir_name=="em3l_6"  or dir_name=="em3l_7"  or dir_name=="em3l_8"  or dir_name=="em3l_9" or
		    dir_name=="mm3l_0" or dir_name=="mm3l_1"  or dir_name=="mm3l_2"  or dir_name=="mm3l_3"  or dir_name=="mm3l_4"  or dir_name=="mm3l_5"  or dir_name=="mm3l_6"  or dir_name=="mm3l_7"  or dir_name=="mm3l_8"  or dir_name=="mm3l_9" or
		    dir_name=="cr3m_0" or dir_name=="cr3m_1"  or dir_name=="cr3m_2"  or dir_name=="cr3m_3"  or dir_name=="cr3m_4"  or dir_name=="cr3m_5"  or dir_name=="cr3m_6"  or dir_name=="cr3m_7"  or dir_name=="cr3m_8"  or dir_name=="cr3m_9" or
		    dir_name=="cr3l_0" or dir_name=="cr3l_1"  or dir_name=="cr3l_2"  or dir_name=="cr3l_3"  or dir_name=="cr3l_4"  or dir_name=="cr3l_5"  or dir_name=="cr3l_6"  or dir_name=="cr3l_7"  or dir_name=="cr3l_8"  or dir_name=="cr3l_9" or
		    dir_name=="mm2l_0" or dir_name=="mm2l_1"  or dir_name=="mm2l_2"  or dir_name=="mm2l_3"  or dir_name=="mm2l_4"  or dir_name=="mm2l_5"  or dir_name=="mm2l_6"  or dir_name=="mm2l_7"  or dir_name=="mm2l_8"  or dir_name=="mm2l_9");
    TDirectory *dir =myfile->mkdir(dir_name);
    dir->cd();
    if (!write_uncertainties) nbhist=1;
    for (int k=0; k<nbhist; ++k){
       for (int j=0; j<hist[k]->GetSize()-1; ++j){
         if (hist[k]->GetBinContent(j)<0) hist[k]->SetBinContent(j,0);
       }
       //include overflow in last bin
       hist[k]->SetBinContent(hist[k]->GetSize()-2,hist[k]->GetBinContent(hist[k]->GetSize()-2)+hist[k]->GetBinContent(hist[k]->GetSize()-1));
       hist[k]->SetBinError(hist[k]->GetSize()-2,pow(hist[k]->GetBinError(hist[k]->GetSize()-2)*hist[k]->GetBinError(hist[k]->GetSize()-2)+hist[k]->GetBinError(hist[k]->GetSize()-1)*hist[k]->GetBinError(hist[k]->GetSize()-1),0.5));
       hist[k]->SetBinContent(hist[k]->GetSize()-1,0);
       hist[k]->SetBinError(hist[k]->GetSize()-1,0);

       //postfix=uncertainties[k];
       if (k==0) {hist[k]->SetName(name.c_str()); hist[k]->Write();}
       //if (k==0) {hist[k]->SetName(name.c_str()+postfix); hist[k]->Write();}
       else if (k==1 and (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018")) {hist[k]->SetName((name+"_CMS_pileup_13TeVUp").c_str()); hist[k]->Write();}
       else if (k==2 and (year=="2016-preVFP" or year=="2016-postVFP" or year=="2017" or year=="2018")) {hist[k]->SetName((name+"_CMS_pileup_13TeVDown").c_str()); hist[k]->Write();}
       else if (k==1 and (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026")) {hist[k]->SetName((name+"_CMS_pileup_13p6TeVUp").c_str()); hist[k]->Write();}
       else if (k==2 and (year=="2022-preEE" or year=="2022-postEE" or year=="2023-preBPix" or year=="2023-postBPix" or year=="2024" or year=="2025" or year=="2026")) {hist[k]->SetName((name+"_CMS_pileup_13p6TeVDown").c_str()); hist[k]->Write();}
       else if (is_SR and k>2 and k<9) {hist[k]->SetName(("scale_" + std::to_string(k-3)).c_str()); hist[k]->Write();}
       else if (is_SR and k>8 and k<109) {hist[k]->SetName(("pdf_" + std::to_string(k-9)).c_str()); hist[k]->Write();}
       else if (k==109) {hist[k]->SetName((name+"_CMS_SMP26008_VGcorrDown").c_str()); hist[k]->Write();}
       else if (k==110) {hist[k]->SetName((name+"_CMS_SMP26008_VGcorrUp").c_str()); hist[k]->Write();}
    }
}

void WriteHistToFileWZCR(TFile* myfile, std::vector<TH1F*> hist, std::string name, TString dir_name, TString uncertainties[1], bool isMC, int nbhist, bool write_uncertainties){
    TString postfix="";
    TDirectory *dir =myfile->mkdir(dir_name);
    dir->cd();
    if (!write_uncertainties) nbhist=1;
    for (int k=0; k<nbhist; ++k){
       for (int j=0; j<hist[k]->GetSize()-1; ++j){
         if (hist[k]->GetBinContent(j)<0) hist[k]->SetBinContent(j,0);
       }
       //include overflow in last bin
       hist[k]->SetBinContent(hist[k]->GetSize()-2,hist[k]->GetBinContent(hist[k]->GetSize()-2)+hist[k]->GetBinContent(hist[k]->GetSize()-1));
       hist[k]->SetBinError(hist[k]->GetSize()-2,pow(hist[k]->GetBinError(hist[k]->GetSize()-2)*hist[k]->GetBinError(hist[k]->GetSize()-2)+hist[k]->GetBinError(hist[k]->GetSize()-1)*hist[k]->GetBinError(hist[k]->GetSize()-1),0.5));
       hist[k]->SetBinContent(hist[k]->GetSize()-1,0);
       hist[k]->SetBinError(hist[k]->GetSize()-1,0);

       postfix=uncertainties[k];
       hist[k]->SetName(name.c_str()+postfix);
       hist[k]->Write();
    }
}

