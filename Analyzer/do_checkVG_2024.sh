CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/MuonEG.root output/output_checkVG_2024/MuonEG.root MuonEG data_obs
CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/Muon.root output/output_checkVG_2024/Muon.root Muon data_obs
hadd -f output/output_checkVG_2024/Data.root output/output_checkVG_2024/MuonEG.root output/output_checkVG_2024/Muon.root
#CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZ4L.root output/output_checkVG_2024/ZZ4L_tmp.root ZZ4L ZZ4L
#python3 add_thunc.py --input output/output_checkVG_2024/ZZ4L_tmp.root --output output/output_checkVG_2024/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
#rm output/output_checkVG_2024/ZZ4L_tmp.root
#CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZ3LNu.root output/output_checkVG_2024/WZ3LNu_tmp.root WZ3LNu WZ3LNu
#python3 add_thunc.py --input output/output_checkVG_2024/WZ3LNu_tmp.root --output output/output_checkVG_2024/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
#rm output/output_checkVG_2024/WZ3LNu_tmp.root
#CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTW.root output/output_checkVG_2024/TTW.root TTW TTV
#CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZlow.root output/output_checkVG_2024/TTZlow.root TTZlow TTV
#CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZhigh.root output/output_checkVG_2024/TTZhigh.root TTZhigh TTV
#hadd -f output/output_checkVG_2024/TTV.root output/output_checkVG_2024/TTW.root output/output_checkVG_2024/TTZlow.root output/output_checkVG_2024/TTZhigh.root
#CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWW.root output/output_checkVG_2024/WWW.root WWW VVV
#CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWZ.root output/output_checkVG_2024/WWZ.root WWZ VVV
#CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZZ.root output/output_checkVG_2024/WZZ.root WZZ VVV
#CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZZ.root output/output_checkVG_2024/ZZZ.root ZZZ VVV
#hadd -f output/output_checkVG_2024/VVV.root output/output_checkVG_2024/WWW.root output/output_checkVG_2024/WWZ.root output/output_checkVG_2024/WZZ.root output/output_checkVG_2024/ZZZ.root
CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGlow.root output/output_checkVG_2024/ZGlow.root ZGlow VG
CheckVG 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGhigh.root output/output_checkVG_2024/ZGhigh.root ZGhigh VG
hadd -f output/output_checkVG_2024/XG_tmp.root output/output_checkVG_2024/ZGlow.root output/output_checkVG_2024/ZGhigh.root
python3 add_thunc.py --input output/output_checkVG_2024/XG_tmp.root --output output/output_checkVG_2024/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_checkVG_2024/XG_tmp.root
python3 Create_fake_cr3lep.py --year=2024 --directory=output/output_checkVG_2024
hadd -f datacards/datacard_checkVG_2024.root output/output_checkVG_2024/nonprompt.root output/output_checkVG_2024/Data.root output/output_checkVG_2024/ZZ4L.root output/output_checkVG_2024/WZ3LNu.root output/output_checkVG_2024/XG.root output/output_checkVG_2024/TTV.root output/output_checkVG_2024/VVV.root
python3 Draw_checkVG.py --year=2024
