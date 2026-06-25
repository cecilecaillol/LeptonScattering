Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2025/MuonEG.root output/output_feasibility_3lep_2025/MuonEG.root MuonEG data_obs
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2025/Muon.root output/output_feasibility_3lep_2025/Muon.root Muon data_obs
hadd -f output/output_feasibility_3lep_2025/Data.root output/output_feasibility_3lep_2025/MuonEG.root output/output_feasibility_3lep_2025/Muon.root
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZ4L.root output/output_feasibility_3lep_2025/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_3lep_2025/ZZ4L_tmp.root --output output/output_feasibility_3lep_2025/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_3lep_2025/ZZ4L_tmp.root
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZ3LNu.root output/output_feasibility_3lep_2025/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_3lep_2025/WZ3LNu_tmp.root --output output/output_feasibility_3lep_2025/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_3lep_2025/WZ3LNu_tmp.root
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTW.root output/output_feasibility_3lep_2025/TTW.root TTW TTV
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZhigh.root output/output_feasibility_3lep_2025/TTZhigh.root TTZhigh TTV
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZlow.root output/output_feasibility_3lep_2025/TTZlow.root TTZlow TTV
hadd -f output/output_feasibility_3lep_2025/TTV.root output/output_feasibility_3lep_2025/TTW.root output/output_feasibility_3lep_2025/TTZlow.root output/output_feasibility_3lep_2025/TTZhigh.root
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWW.root output/output_feasibility_3lep_2025/WWW.root WWW VVV
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWZ.root output/output_feasibility_3lep_2025/WWZ.root WWZ VVV
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZZ.root output/output_feasibility_3lep_2025/WZZ.root WZZ VVV
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZZ.root output/output_feasibility_3lep_2025/ZZZ.root ZZZ VVV
hadd -f output/output_feasibility_3lep_2025/VVV.root output/output_feasibility_3lep_2025/WWW.root output/output_feasibility_3lep_2025/WWZ.root output/output_feasibility_3lep_2025/WZZ.root output/output_feasibility_3lep_2025/ZZZ.root
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGlow.root output/output_feasibility_3lep_2025/ZGlow.root ZGlow VG
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGhigh.root output/output_feasibility_3lep_2025/ZGhigh.root ZGhigh VG
hadd -f output/output_feasibility_3lep_2025/XG_tmp.root output/output_feasibility_3lep_2025/ZGhigh.root output/output_feasibility_3lep_2025/ZGlow.root
python3 add_thunc.py --input output/output_feasibility_3lep_2025/XG_tmp.root --output output/output_feasibility_3lep_2025/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_feasibility_3lep_2025/XG_tmp.root
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWDPS.root output/output_feasibility_3lep_2025/WWDPS.root WWDPS WWDPS
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/mpmp_el.root output/output_feasibility_3lep_2025/mpmp_el.root mpmp_el signal
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/mpmp_sda.root output/output_feasibility_3lep_2025/mpmp_sda.root mpmp_sda signal
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/epmp_el.root output/output_feasibility_3lep_2025/epmp_el.root epmp_el signal
Feasibility_3lep 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/epmp_sda.root output/output_feasibility_3lep_2025/epmp_sda.root epmp_sda signal
hadd -f output/output_feasibility_3lep_2025/signal.root output/output_feasibility_3lep_2025/mpmp_el.root output/output_feasibility_3lep_2025/mpmp_sda.root output/output_feasibility_3lep_2025/epmp_el.root output/output_feasibility_3lep_2025/epmp_sda.root
python3 Create_fake_3lep.py --year=2025 --directory=output/output_feasibility_3lep_2025
hadd -f datacards/datacard_feasibility_3lep_2025.root output/output_feasibility_3lep_2025/nonprompt.root output/output_feasibility_3lep_2025/Data.root output/output_feasibility_3lep_2025/ZZ4L.root output/output_feasibility_3lep_2025/WZ3LNu.root output/output_feasibility_3lep_2025/XG.root output/output_feasibility_3lep_2025/TTV.root output/output_feasibility_3lep_2025/VVV.root output/output_feasibility_3lep_2025/WWDPS.root output/output_feasibility_3lep_2025/signal.root
python3 Draw_feasibility_3lep.py --year=2025
