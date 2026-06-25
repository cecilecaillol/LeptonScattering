CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/MuonEG.root output/output_cr_3lep_2023-preBPix/MuonEG.root MuonEG data_obs
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/Muon.root output/output_cr_3lep_2023-preBPix/Muon.root Muon data_obs
hadd -f output/output_cr_3lep_2023-preBPix/Data.root output/output_cr_3lep_2023-preBPix/MuonEG.root output/output_cr_3lep_2023-preBPix/Muon.root
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZZ4L.root output/output_cr_3lep_2023-preBPix/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3lep_2023-preBPix/ZZ4L_tmp.root --output output/output_cr_3lep_2023-preBPix/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2023-preBPix/ZZ4L_tmp.root
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WZ3LNu.root output/output_cr_3lep_2023-preBPix/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3lep_2023-preBPix/WZ3LNu_tmp.root --output output/output_cr_3lep_2023-preBPix/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2023-preBPix/WZ3LNu_tmp.root
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTW.root output/output_cr_3lep_2023-preBPix/TTW.root TTW TTV
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTZlow.root output/output_cr_3lep_2023-preBPix/TTZlow.root TTZlow TTV
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTZhigh.root output/output_cr_3lep_2023-preBPix/TTZhigh.root TTZhigh TTV
hadd -f output/output_cr_3lep_2023-preBPix/TTV.root output/output_cr_3lep_2023-preBPix/TTW.root output/output_cr_3lep_2023-preBPix/TTZlow.root output/output_cr_3lep_2023-preBPix/TTZhigh.root
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WWW.root output/output_cr_3lep_2023-preBPix/WWW.root WWW VVV
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WWZ.root output/output_cr_3lep_2023-preBPix/WWZ.root WWZ VVV
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WZZ.root output/output_cr_3lep_2023-preBPix/WZZ.root WZZ VVV
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZZZ.root output/output_cr_3lep_2023-preBPix/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3lep_2023-preBPix/VVV.root output/output_cr_3lep_2023-preBPix/WWW.root output/output_cr_3lep_2023-preBPix/WWZ.root output/output_cr_3lep_2023-preBPix/WZZ.root output/output_cr_3lep_2023-preBPix/ZZZ.root
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGlow10to100.root output/output_cr_3lep_2023-preBPix/ZGlow10to100.root ZGlow10to100 VG
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGlow100to200.root output/output_cr_3lep_2023-preBPix/ZGlow100to200.root ZGlow100to200 VG
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGlow200.root output/output_cr_3lep_2023-preBPix/ZGlow200.root ZGlow200 VG
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGhigh10to100.root output/output_cr_3lep_2023-preBPix/ZGhigh10to100.root ZGhigh10to100 VG
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGhigh100to200.root output/output_cr_3lep_2023-preBPix/ZGhigh100to200.root ZGhigh100to200 VG
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGhigh200.root output/output_cr_3lep_2023-preBPix/ZGhigh200.root ZGhigh200 VG
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTG10to100.root output/output_cr_3lep_2023-preBPix/TTG10to100.root TTG10to100 TTG
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTG100to200.root output/output_cr_3lep_2023-preBPix/TTG100to200.root TTG100to200 TTG
CR_3lep 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTG200.root output/output_cr_3lep_2023-preBPix/TTG200.root TTG200 TTG
hadd -f output/output_cr_3lep_2023-preBPix/XG_tmp.root output/output_cr_3lep_2023-preBPix/ZGlow10to100.root output/output_cr_3lep_2023-preBPix/ZGlow100to200.root output/output_cr_3lep_2023-preBPix/ZGlow200.root output/output_cr_3lep_2023-preBPix/ZGhigh10to100.root output/output_cr_3lep_2023-preBPix/ZGhigh100to200.root output/output_cr_3lep_2023-preBPix/ZGhigh200.root output/output_cr_3lep_2023-preBPix/TTG10to100.root output/output_cr_3lep_2023-preBPix/TTG100to200.root output/output_cr_3lep_2023-preBPix/TTG200.root
python3 add_thunc.py --input output/output_cr_3lep_2023-preBPix/XG_tmp.root --output output/output_cr_3lep_2023-preBPix/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_cr_3lep_2023-preBPix/XG_tmp.root
python3 Create_fake_cr3lep.py --year=2023-preBPix --directory=output/output_cr_3lep_2023-preBPix
hadd -f datacards/datacard_cr_3lep_2023-preBPix.root output/output_cr_3lep_2023-preBPix/nonprompt.root output/output_cr_3lep_2023-preBPix/Data.root output/output_cr_3lep_2023-preBPix/ZZ4L.root output/output_cr_3lep_2023-preBPix/WZ3LNu.root output/output_cr_3lep_2023-preBPix/XG.root output/output_cr_3lep_2023-preBPix/TTV.root output/output_cr_3lep_2023-preBPix/VVV.root
python3 Draw_cr3lep.py --year=2023-preBPix
