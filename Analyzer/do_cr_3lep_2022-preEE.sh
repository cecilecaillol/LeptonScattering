CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/MuonEG.root output/output_cr_3lep_2022-preEE/MuonEG.root MuonEG data_obs
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/Muon.root output/output_cr_3lep_2022-preEE/Muon.root Muon data_obs
hadd -f output/output_cr_3lep_2022-preEE/Data.root output/output_cr_3lep_2022-preEE/MuonEG.root output/output_cr_3lep_2022-preEE/Muon.root 
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/ZZ4L.root output/output_cr_3lep_2022-preEE/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3lep_2022-preEE/ZZ4L_tmp.root --output output/output_cr_3lep_2022-preEE/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2022-preEE/ZZ4L_tmp.root
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/WZ3LNu.root output/output_cr_3lep_2022-preEE/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3lep_2022-preEE/WZ3LNu_tmp.root --output output/output_cr_3lep_2022-preEE/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2022-preEE/WZ3LNu_tmp.root
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/TTW.root output/output_cr_3lep_2022-preEE/TTW.root TTW TTV
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/TTZlow.root output/output_cr_3lep_2022-preEE/TTZlow.root TTZlow TTV
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/TTZhigh.root output/output_cr_3lep_2022-preEE/TTZhigh.root TTZhigh TTV
hadd -f output/output_cr_3lep_2022-preEE/TTV.root output/output_cr_3lep_2022-preEE/TTW.root output/output_cr_3lep_2022-preEE/TTZhigh.root output/output_cr_3lep_2022-preEE/TTZlow.root
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/WWW.root output/output_cr_3lep_2022-preEE/WWW.root WWW VVV
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/WWZ.root output/output_cr_3lep_2022-preEE/WWZ.root WWZ VVV
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/WZZ.root output/output_cr_3lep_2022-preEE/WZZ.root WZZ VVV
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/ZZZ.root output/output_cr_3lep_2022-preEE/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3lep_2022-preEE/VVV.root output/output_cr_3lep_2022-preEE/WWW.root output/output_cr_3lep_2022-preEE/WWZ.root output/output_cr_3lep_2022-preEE/WZZ.root output/output_cr_3lep_2022-preEE/ZZZ.root
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/ZGlow10to100.root output/output_cr_3lep_2022-preEE/ZGlow10to100.root ZGlow10to100 VG
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/ZGlow100to200.root output/output_cr_3lep_2022-preEE/ZGlow100to200.root ZGlow100to200 VG
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/ZGlow200.root output/output_cr_3lep_2022-preEE/ZGlow200.root ZGlow200 VG
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/ZGhigh10to100.root output/output_cr_3lep_2022-preEE/ZGhigh10to100.root ZGhigh10to100 VG
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/ZGhigh100to200.root output/output_cr_3lep_2022-preEE/ZGhigh100to200.root ZGhigh100to200 VG
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/ZGhigh200.root output/output_cr_3lep_2022-preEE/ZGhigh200.root ZGhigh200 VG
hadd -f output/output_cr_3lep_2022-preEE/ZG.root output/output_cr_3lep_2022-preEE/ZGlow10to100.root output/output_cr_3lep_2022-preEE/ZGlow100to200.root output/output_cr_3lep_2022-preEE/ZGlow200.root output/output_cr_3lep_2022-preEE/ZGhigh10to100.root output/output_cr_3lep_2022-preEE/ZGhigh100to200.root output/output_cr_3lep_2022-preEE/ZGhigh200.root 
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/TTG10to100.root output/output_cr_3lep_2022-preEE/TTG10to100.root TTG10to100 VG
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/TTG100to200.root output/output_cr_3lep_2022-preEE/TTG100to200.root TTG100to200 VG
CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/TTG200.root output/output_cr_3lep_2022-preEE/TTG200.root TTG200 VG
hadd -f output/output_cr_3lep_2022-preEE/TTG.root output/output_cr_3lep_2022-preEE/TTG10to100.root output/output_cr_3lep_2022-preEE/TTG100to200.root output/output_cr_3lep_2022-preEE/TTG200.root
#CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/WWG.root output/output_cr_3lep_2022-preEE/WWG.root WWG VG
hadd -f output/output_cr_3lep_2022-preEE/XG_tmp.root output/output_cr_3lep_2022-preEE/ZG.root output/output_cr_3lep_2022-preEE/TTG.root #output/output_cr_3lep_2022-preEE/WWG.root
python3 add_thunc.py --input output/output_cr_3lep_2022-preEE/XG_tmp.root --output output/output_cr_3lep_2022-preEE/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_cr_3lep_2022-preEE/XG_tmp.root
#CR_3lep 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-preEE/signal_ptl8.root output/output_cr_3lep_2022-preEE/signal_ptl8.root llscat_ptl8 llscat
python3 Create_fake_cr3lep.py --year=2022-preEE --directory=output/output_cr_3lep_2022-preEE
hadd -f datacards/datacard_cr_3lep_2022-preEE.root output/output_cr_3lep_2022-preEE/nonprompt.root output/output_cr_3lep_2022-preEE/Data.root output/output_cr_3lep_2022-preEE/ZZ4L.root output/output_cr_3lep_2022-preEE/WZ3LNu.root output/output_cr_3lep_2022-preEE/XG.root output/output_cr_3lep_2022-preEE/TTV.root output/output_cr_3lep_2022-preEE/VVV.root #output/output_cr_3lep_2022-preEE/signal_ptl8.root
python3 Draw_cr3lep.py --year=2022-preEE
