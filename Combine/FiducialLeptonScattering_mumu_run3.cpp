#include <string>
#include <map>
#include <set>
#include <iostream>
#include <utility>
#include <vector>
#include <cstdlib>
#include "CombineHarvester/CombineTools/interface/CombineHarvester.h"
#include "CombineHarvester/CombineTools/interface/Observation.h"
#include "CombineHarvester/CombineTools/interface/Process.h"
#include "CombineHarvester/CombineTools/interface/Utilities.h"
#include "CombineHarvester/CombineTools/interface/Systematics.h"
#include "CombineHarvester/CombineTools/interface/BinByBin.h"

using namespace std;

int main() {
  string aux_shapes = string(getenv("CMSSW_BASE")) + "/src/auxiliaries/shapes/";

  ch::CombineHarvester cb;

  ch::Categories cats_cr_3lep = {
      {1,  "cr3l_0"},
      {2,  "cr3l_2"},
      {3,  "cr3l_8"},
  };
  ch::Categories cats_sr_mumuSS = {
      {4,  "mm2l_0"},
      {5,  "mm2l_2"},
      {6,  "mm2l_3"},
      {7,  "mm2l_5"},
  };
  ch::Categories cats_sr_3mu = {
      {8,  "mm3l_8"},
  };
  ch::Categories cats_cr_3mu = {
      {9,  "cr3m_0"},
  };

  vector<string> masses = {""};

  cb.AddObservations({"*"}, {"fidmumu"}, {"13p6TeV"}, {"all"}, cats_sr_mumuSS);
  cb.AddObservations({"*"}, {"fidmumu"}, {"13p6TeV"}, {"all"}, cats_sr_3mu);
  cb.AddObservations({"*"}, {"fidmumu"}, {"13p6TeV"}, {"all"}, cats_cr_3lep);
  cb.AddObservations({"*"}, {"fidmumu"}, {"13p6TeV"}, {"all"}, cats_cr_3mu);
  /*vector<string> bkg_procs_emuSS = {"nonprompt", "WZ3LNu", "ZZ4L", "VVV", "VG", "TTV", "WWDPS", "chargemisid"};
  vector<string> bkg_procs_mumuSS = {"nonprompt", "WZ3LNu", "ZZ4L", "VVV", "TTV", "WWDPS"};
  vector<string> bkg_procs_sr_3lep = {"nonprompt", "WZ3LNu", "ZZ4L", "VVV", "VG", "TTV"};
  vector<string> bkg_procs_sr_3mu = {"nonprompt", "WZ3LNu", "ZZ4L", "VVV", "TTV"};*/

  vector<string> bkg_procs_emuSS = {"nonprompt", "WZ3LNu", "ZZ4L", "VVV", "VG", "TTV", "WWDPS", "chargemisid","signal_nonfid"};
  vector<string> bkg_procs_mumuSS = {"nonprompt", "WZ3LNu", "ZZ4L", "VVV", "TTV", "WWDPS","signal_nonfid"};
  vector<string> bkg_procs_sr_3lep = {"nonprompt", "WZ3LNu", "ZZ4L", "VVV", "VG", "TTV"};
  vector<string> bkg_procs_sr_3mu = {"nonprompt", "WZ3LNu", "ZZ4L", "VVV", "TTV","signal_nonfid"};

  vector<string> bkg_procs_cr_3lep = {"WZ3LNu", "ZZ4L", "VVV", "VG", "TTV"};
  vector<string> bkg_procs_cr_3mu = {"WZ3LNu", "ZZ4L", "VVV", "TTV"};
  cb.AddProcesses({"*"}, {"fidmumu"}, {"13p6TeV"}, {"all"}, bkg_procs_mumuSS, cats_sr_mumuSS, false);
  cb.AddProcesses({"*"}, {"fidmumu"}, {"13p6TeV"}, {"all"}, bkg_procs_sr_3mu, cats_sr_3mu, false);
  cb.AddProcesses({"*"}, {"fidmumu"}, {"13p6TeV"}, {"all"}, bkg_procs_cr_3lep, cats_cr_3lep, false);
  cb.AddProcesses({"*"}, {"fidmumu"}, {"13p6TeV"}, {"all"}, bkg_procs_cr_3mu, cats_cr_3mu, false);

  //vector<string> sig_procs = {"signal"};
  vector<string> sig_procs = {"signal_fid"};
  //vector<string> sig_procs = {"signal_fid","signal_nonfid"};
  cb.AddProcesses(masses, {"fidmumu"}, {"13p6TeV"}, {"all"}, sig_procs, cats_sr_mumuSS, true);
  cb.AddProcesses(masses, {"fidmumu"}, {"13p6TeV"}, {"all"}, sig_procs, cats_sr_3mu, true);

  using ch::syst::SystMap;
  using ch::syst::era;
  using ch::syst::bin_id;
  using ch::syst::process;

  // ########### lnN #############
 
  //lumi
  cb.cp().process({"signal","signal_fid","signal_nonfid","TTV","WWDPS","VVV"}).AddSyst(cb, "lumi_13p6TeV_161718", "lnN", SystMap<>::init(1.012)); 

  //process norm
  cb.cp().process({"chargemisid"}).AddSyst(cb, "CMS_SMP26008_chargemisid_run3", "lnN", SystMap<>::init(1.30));
  cb.cp().process({"VVV"}).AddSyst(cb, "CMS_SMP26008_VVV_lowntracks", "lnN", SystMap<>::init(1.50));
  cb.cp().process({"TTV"}).AddSyst(cb, "CMS_SMP26008_TTV_lowntracks", "lnN", SystMap<>::init(1.50));
  cb.cp().process({"WWDPS"}).AddSyst(cb, "CMS_SMP26008_WWDPS_lowntracks", "lnN", SystMap<>::init(1.50));
  cb.cp().process({"signal","signal_fid","signal_nonfid"}).AddSyst(cb, "CMS_SMP26008_signal_lowntracks", "lnN", SystMap<>::init(1.02));

  //mu ID/iso
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5","em3l_8","cr3l_2","cr3l_8"}).process({"signal","signal_fid","signal_nonfid","TTV","VG","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_eff_e_id_13p6TeV", "lnN", SystMap<>::init(1.005)); //1e
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5","em3l_8","cr3l_2","cr3l_8"}).process({"signal","signal_fid","signal_nonfid","TTV","VG","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_eff_e_reco_13p6TeV", "lnN", SystMap<>::init(1.005)); //1e
  cb.cp().bin({"em3l_6","cr3l_0"}).process({"signal","signal_fid","signal_nonfid","VG","TTV","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_eff_e_id_13p6TeV", "lnN", SystMap<>::init(1.01)); //2e
  cb.cp().bin({"em3l_6","cr3l_0"}).process({"signal","signal_fid","signal_nonfid","VG","TTV","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_eff_e_reco_13p6TeV", "lnN", SystMap<>::init(1.01));//2e

  //e ID/iso
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5","em3l_6","cr3l_0"}).process({"signal","signal_fid","signal_nonfid","VG","TTV","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_eff_m_id_total", "lnN", SystMap<>::init(1.005)); //1m
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5","em3l_6","cr3l_0"}).process({"signal","signal_fid","signal_nonfid","VG","TTV","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_eff_m_iso_total", "lnN", SystMap<>::init(1.005)); //1m
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5","em3l_8","cr3l_2","cr3l_8"}).process({"signal","signal_fid","signal_nonfid","VG","TTV","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_eff_m_id_total", "lnN", SystMap<>::init(1.01)); //2m
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5","em3l_8","cr3l_2","cr3l_8"}).process({"signal","signal_fid","signal_nonfid","VG","TTV","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_eff_m_iso_total", "lnN", SystMap<>::init(1.01));//2m
  cb.cp().bin({"mm3l_8","cr3m_0"}).process({"signal","signal_fid","signal_nonfid","VG","TTV","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_eff_m_id_total", "lnN", SystMap<>::init(1.015)); //3m
  cb.cp().bin({"mm3l_8","cr3m_0"}).process({"signal","signal_fid","signal_nonfid","VG","TTV","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_eff_m_iso_total", "lnN", SystMap<>::init(1.015));//3m

  //trg
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5","em3l_8","cr3l_2","cr3l_8","em3l_6","cr3l_0"}).process({"signal","signal_fid","signal_nonfid","VG","TTV","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_SMP26008_emutrg_13p6TeV", "lnN", SystMap<>::init(1.01)); //emu
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5","em3l_8","cr3l_2","cr3l_8","mm3l_8","cr3m_0"}).process({"signal","signal_fid","signal_nonfid","VG","TTV","WWDPS","VVV","WZ3LNu", "ZZ4L"}).AddSyst(cb, "CMS_SMP26008_mumutrg_13p6TeV", "lnN", SystMap<>::init(1.01)); //mumu

  // ############ shape ###############
  
  //nonprompt bbb
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin1", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin2", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin3", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin4", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin5", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin6", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin7", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin8", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin9", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin10", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin11", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin12", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin13", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin14", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin15", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin16", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin17", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin18", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin19", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin20", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin21", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin22", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"em2l_0","em2l_2","em2l_3","em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_emuSS_run3_stat_bin23", "shape", SystMap<>::init(1.00));

  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin1", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin2", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin3", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin4", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin5", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin6", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin7", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin8", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin9", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin10", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin11", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin12", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin13", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin14", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin15", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin16", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin17", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin18", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin19", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin20", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin21", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin22", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm2l_0","mm2l_2","mm2l_3","mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_mumuSS_run3_stat_bin23", "shape", SystMap<>::init(1.00));

  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin1", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin2", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin3", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin4", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin5", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin6", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin7", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin8", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin9", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin10", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin11", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin12", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin13", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin14", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin15", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin16", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin17", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin18", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin19", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin20", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin21", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin22", "shape", SystMap<>::init(1.00));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_nonprompt_3mu_run3_stat_bin23", "shape", SystMap<>::init(1.00));

  // PDF/QCD scales //FIXME aplly to all final states
  cb.cp().process({"WZ3LNu"}).AddSyst(cb, "pdf_qq", "shape", SystMap<>::init(1.00));
  cb.cp().process({"WZ3LNu"}).AddSyst(cb, "QCDscale_VV", "shape", SystMap<>::init(1.00));
  cb.cp().process({"ZZ4L"}).AddSyst(cb, "pdf_qq", "shape", SystMap<>::init(1.00));
  cb.cp().process({"ZZ4L"}).AddSyst(cb, "QCDscale_VV", "shape", SystMap<>::init(1.00));
  cb.cp().process({"VG"}).AddSyst(cb, "pdf_qqbar", "shape", SystMap<>::init(1.00));
  cb.cp().process({"VG"}).AddSyst(cb, "QCDscale_Vgamma", "shape", SystMap<>::init(1.00));

  // pileup
  cb.cp().process({"signal","signal_fid","signal_nonfid", "TTV","WWDPS","VVV", "WZ3LNu", "ZZ4L", "VG"}).AddSyst(cb, "CMS_pileup_13p6TeV", "shape", SystMap<>::init(1.00)); 

    cb.cp().process({"VG"}).AddSyst(cb, "CMS_SMP26008_VGcorr", "shape", SystMap<>::init(1.00));

  cb.cp().process({"signal","signal_fid","signal_nonfid"}).AddSyst(cb, "CMS_SMP26008_softsurvivalSD", "shape", SystMap<>::init(1.00));
   

  // ########## rateParam #############
  cb.cp().process({"WZ3LNu"}).AddSyst(cb, "CMS_SMP26008_normVV_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.cp().process({"VG"}).AddSyst(cb, "CMS_SMP26008_normVG_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.cp().process({"ZZ4L"}).AddSyst(cb, "CMS_SMP26008_normVV_13p6TeV", "rateParam", SystMap<>::init(1.0));

  cb.cp().bin({"em3l_6"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_eem_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.cp().bin({"em3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_emm_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.cp().bin({"mm3l_8"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_mmm_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.GetParameter("CMS_SMP26008_normNonprompt_mmm_13p6TeV")->set_range(0.0, 5.0);

  cb.cp().bin({"em2l_0"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_emuSS_nt0_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.cp().bin({"em2l_2"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_emuSS_nt1OS_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.cp().bin({"em2l_3"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_emuSS_nt1SS_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.cp().bin({"em2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_emuSS_nt2_13p6TeV", "rateParam", SystMap<>::init(1.0));

  cb.cp().bin({"mm2l_0"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_mumuSS_nt0_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.cp().bin({"mm2l_2"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_mumuSS_nt1OS_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.cp().bin({"mm2l_3"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_mumuSS_nt1SS_13p6TeV", "rateParam", SystMap<>::init(1.0));
  cb.cp().bin({"mm2l_5"}).process({"nonprompt"}).AddSyst(cb, "CMS_SMP26008_normNonprompt_mumuSS_nt2_13p6TeV", "rateParam", SystMap<>::init(1.0));

  cb.cp().backgrounds().ExtractShapes(
      aux_shapes + "leptonscattering_run3.root",
      "$BIN/$PROCESS",
      "$BIN/$PROCESS_$SYSTEMATIC");
  cb.cp().signals().ExtractShapes(
      aux_shapes + "leptonscattering_run3.root",
      "$BIN/$PROCESS$MASS",
      "$BIN/$PROCESS$MASS_$SYSTEMATIC");

  ch::SetStandardBinNames(cb);

  set<string> bins = cb.bin_set();

  // We create the output root file that will contain all the shapes.
  TFile output("fidmumu_run3.input.root", "RECREATE");

  // Finally we iterate through each bin,mass combination and write a
  // datacard.
  for (auto b : bins) {
    for (auto m : masses) {
      cout << ">> Writing datacard for bin: " << b << " and mass: " << m
           << "\n";
      cb.cp().bin({b}).mass({m, "*"}).WriteDatacard(
          b + "_" + m + ".txt", output);
    }
  }
  //! [part9]

}
