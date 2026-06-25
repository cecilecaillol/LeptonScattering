CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2026/MuonEG.root output/output_cr_3lep_2026/MuonEG.root MuonEG data_obs
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2026/Muon.root output/output_cr_3lep_2026/Muon.root Muon data_obs
hadd -f output/output_cr_3lep_2026/Data.root output/output_cr_3lep_2026/MuonEG.root output/output_cr_3lep_2026/Muon.root
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZ4L.root output/output_cr_3lep_2026/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3lep_2026/ZZ4L_tmp.root --output output/output_cr_3lep_2026/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2026/ZZ4L_tmp.root
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZ3LNu.root output/output_cr_3lep_2026/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3lep_2026/WZ3LNu_tmp.root --output output/output_cr_3lep_2026/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2026/WZ3LNu_tmp.root
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTW.root output/output_cr_3lep_2026/TTW.root TTW TTV
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZlow.root output/output_cr_3lep_2026/TTZlow.root TTZlow TTV
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZhigh.root output/output_cr_3lep_2026/TTZhigh.root TTZhigh TTV
hadd -f output/output_cr_3lep_2026/TTV.root output/output_cr_3lep_2026/TTW.root output/output_cr_3lep_2026/TTZlow.root output/output_cr_3lep_2026/TTZhigh.root
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWW.root output/output_cr_3lep_2026/WWW.root WWW VVV
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWZ.root output/output_cr_3lep_2026/WWZ.root WWZ VVV
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZZ.root output/output_cr_3lep_2026/WZZ.root WZZ VVV
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZZ.root output/output_cr_3lep_2026/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3lep_2026/VVV.root output/output_cr_3lep_2026/WWW.root output/output_cr_3lep_2026/WWZ.root output/output_cr_3lep_2026/WZZ.root output/output_cr_3lep_2026/ZZZ.root
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGlow.root output/output_cr_3lep_2026/ZGlow.root ZGlow VG
CR_3lep 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGhigh.root output/output_cr_3lep_2026/ZGhigh.root ZGhigh VG
hadd -f output/output_cr_3lep_2026/XG_tmp.root output/output_cr_3lep_2026/ZGlow.root output/output_cr_3lep_2026/ZGhigh.root
python3 add_thunc.py --input output/output_cr_3lep_2026/XG_tmp.root --output output/output_cr_3lep_2026/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_cr_3lep_2026/XG_tmp.root
python3 Create_fake_cr3lep.py --year=2026 --directory=output/output_cr_3lep_2026
hadd -f datacards/datacard_cr_3lep_2026.root output/output_cr_3lep_2026/nonprompt.root output/output_cr_3lep_2026/Data.root output/output_cr_3lep_2026/ZZ4L.root output/output_cr_3lep_2026/WZ3LNu.root output/output_cr_3lep_2026/XG.root output/output_cr_3lep_2026/TTV.root output/output_cr_3lep_2026/VVV.root
python3 Draw_cr3lep.py --year=2026
