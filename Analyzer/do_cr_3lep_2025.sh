CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2025/MuonEG.root output/output_cr_3lep_2025/MuonEG.root MuonEG data_obs
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2025/Muon.root output/output_cr_3lep_2025/Muon.root Muon data_obs
hadd -f output/output_cr_3lep_2025/Data.root output/output_cr_3lep_2025/MuonEG.root output/output_cr_3lep_2025/Muon.root
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZ4L.root output/output_cr_3lep_2025/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3lep_2025/ZZ4L_tmp.root --output output/output_cr_3lep_2025/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2025/ZZ4L_tmp.root
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZ3LNu.root output/output_cr_3lep_2025/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3lep_2025/WZ3LNu_tmp.root --output output/output_cr_3lep_2025/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2025/WZ3LNu_tmp.root
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTW.root output/output_cr_3lep_2025/TTW.root TTW TTV
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZlow.root output/output_cr_3lep_2025/TTZlow.root TTZlow TTV
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZhigh.root output/output_cr_3lep_2025/TTZhigh.root TTZhigh TTV
hadd -f output/output_cr_3lep_2025/TTV.root output/output_cr_3lep_2025/TTW.root output/output_cr_3lep_2025/TTZlow.root output/output_cr_3lep_2025/TTZhigh.root
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWW.root output/output_cr_3lep_2025/WWW.root WWW VVV
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWZ.root output/output_cr_3lep_2025/WWZ.root WWZ VVV
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZZ.root output/output_cr_3lep_2025/WZZ.root WZZ VVV
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZZ.root output/output_cr_3lep_2025/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3lep_2025/VVV.root output/output_cr_3lep_2025/WWW.root output/output_cr_3lep_2025/WWZ.root output/output_cr_3lep_2025/WZZ.root output/output_cr_3lep_2025/ZZZ.root
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGlow.root output/output_cr_3lep_2025/ZGlow.root ZGlow VG
CR_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGhigh.root output/output_cr_3lep_2025/ZGhigh.root ZGhigh VG
hadd -f output/output_cr_3lep_2025/XG_tmp.root output/output_cr_3lep_2025/ZGlow.root output/output_cr_3lep_2025/ZGhigh.root
python3 add_thunc.py --input output/output_cr_3lep_2025/XG_tmp.root --output output/output_cr_3lep_2025/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_cr_3lep_2025/XG_tmp.root
python3 Create_fake_cr3lep.py --year=2025 --directory=output/output_cr_3lep_2025
hadd -f datacards/datacard_cr_3lep_2025.root output/output_cr_3lep_2025/nonprompt.root output/output_cr_3lep_2025/Data.root output/output_cr_3lep_2025/ZZ4L.root output/output_cr_3lep_2025/WZ3LNu.root output/output_cr_3lep_2025/XG.root output/output_cr_3lep_2025/TTV.root output/output_cr_3lep_2025/VVV.root
python3 Draw_cr3lep.py --year=2025
