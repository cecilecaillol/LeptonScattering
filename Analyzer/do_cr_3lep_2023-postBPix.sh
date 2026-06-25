CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/MuonEG.root output/output_cr_3lep_2023-postBPix/MuonEG.root MuonEG data_obs
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/Muon.root output/output_cr_3lep_2023-postBPix/Muon.root Muon data_obs
hadd -f output/output_cr_3lep_2023-postBPix/Data.root output/output_cr_3lep_2023-postBPix/MuonEG.root output/output_cr_3lep_2023-postBPix/Muon.root
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/ZZ4L.root output/output_cr_3lep_2023-postBPix/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3lep_2023-postBPix/ZZ4L_tmp.root --output output/output_cr_3lep_2023-postBPix/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2023-postBPix/ZZ4L_tmp.root
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/WZ3LNu.root output/output_cr_3lep_2023-postBPix/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3lep_2023-postBPix/WZ3LNu_tmp.root --output output/output_cr_3lep_2023-postBPix/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2023-postBPix/WZ3LNu_tmp.root
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/TTW.root output/output_cr_3lep_2023-postBPix/TTW.root TTW TTV
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/TTZlow.root output/output_cr_3lep_2023-postBPix/TTZlow.root TTZlow TTV
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/TTZhigh.root output/output_cr_3lep_2023-postBPix/TTZhigh.root TTZhigh TTV
hadd -f output/output_cr_3lep_2023-postBPix/TTV.root output/output_cr_3lep_2023-postBPix/TTW.root output/output_cr_3lep_2023-postBPix/TTZlow.root output/output_cr_3lep_2023-postBPix/TTZhigh.root
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/WWW.root output/output_cr_3lep_2023-postBPix/WWW.root WWW VVV
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/WWZ.root output/output_cr_3lep_2023-postBPix/WWZ.root WWZ VVV
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/WZZ.root output/output_cr_3lep_2023-postBPix/WZZ.root WZZ VVV
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/ZZZ.root output/output_cr_3lep_2023-postBPix/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3lep_2023-postBPix/VVV.root output/output_cr_3lep_2023-postBPix/WWW.root output/output_cr_3lep_2023-postBPix/WWZ.root output/output_cr_3lep_2023-postBPix/WZZ.root output/output_cr_3lep_2023-postBPix/ZZZ.root
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/ZGlow10to100.root output/output_cr_3lep_2023-postBPix/ZGlow10to100.root ZGlow10to100 VG
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/ZGlow100to200.root output/output_cr_3lep_2023-postBPix/ZGlow100to200.root ZGlow100to200 VG
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/ZGlow200.root output/output_cr_3lep_2023-postBPix/ZGlow200.root ZGlow200 VG
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/ZGhigh10to100.root output/output_cr_3lep_2023-postBPix/ZGhigh10to100.root ZGhigh10to100 VG
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/ZGhigh100to200.root output/output_cr_3lep_2023-postBPix/ZGhigh100to200.root ZGhigh100to200 VG
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/ZGhigh200to400.root output/output_cr_3lep_2023-postBPix/ZGhigh200to400.root ZGhigh200to400 VG
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/ZGhigh400to600.root output/output_cr_3lep_2023-postBPix/ZGhigh400to600.root ZGhigh400to600 VG
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/ZGhigh600.root output/output_cr_3lep_2023-postBPix/ZGhigh600.root ZGhigh600 VG
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/TTG10to100.root output/output_cr_3lep_2023-postBPix/TTG10to100.root TTG10to100 TTG
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/TTG100to200.root output/output_cr_3lep_2023-postBPix/TTG100to200.root TTG100to200 TTG
CR_3lep 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-postBPix/TTG200.root output/output_cr_3lep_2023-postBPix/TTG200.root TTG200 TTG
hadd -f output/output_cr_3lep_2023-postBPix/XG_tmp.root output/output_cr_3lep_2023-postBPix/ZGlow10to100.root output/output_cr_3lep_2023-postBPix/ZGlow100to200.root output/output_cr_3lep_2023-postBPix/ZGlow200.root output/output_cr_3lep_2023-postBPix/ZGhigh10to100.root output/output_cr_3lep_2023-postBPix/ZGhigh100to200.root output/output_cr_3lep_2023-postBPix/ZGhigh200to400.root output/output_cr_3lep_2023-postBPix/ZGhigh400to600.root output/output_cr_3lep_2023-postBPix/ZGhigh600.root output/output_cr_3lep_2023-postBPix/TTG10to100.root output/output_cr_3lep_2023-postBPix/TTG100to200.root output/output_cr_3lep_2023-postBPix/TTG200.root
python3 add_thunc.py --input output/output_cr_3lep_2023-postBPix/XG_tmp.root --output output/output_cr_3lep_2023-postBPix/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_cr_3lep_2023-postBPix/XG_tmp.root
python3 Create_fake_cr3lep.py --year=2023-postBPix --directory=output/output_cr_3lep_2023-postBPix
hadd -f datacards/datacard_cr_3lep_2023-postBPix.root output/output_cr_3lep_2023-postBPix/nonprompt.root output/output_cr_3lep_2023-postBPix/Data.root output/output_cr_3lep_2023-postBPix/ZZ4L.root output/output_cr_3lep_2023-postBPix/WZ3LNu.root output/output_cr_3lep_2023-postBPix/XG.root output/output_cr_3lep_2023-postBPix/TTV.root output/output_cr_3lep_2023-postBPix/VVV.root
python3 Draw_cr3lep.py --year=2023-postBPix
