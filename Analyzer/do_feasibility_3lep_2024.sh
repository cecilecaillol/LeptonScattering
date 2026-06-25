Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/MuonEG.root output/output_feasibility_3lep_2024/MuonEG.root MuonEG data_obs
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/Muon.root output/output_feasibility_3lep_2024/Muon.root Muon data_obs
hadd -f output/output_feasibility_3lep_2024/Data.root output/output_feasibility_3lep_2024/MuonEG.root output/output_feasibility_3lep_2024/Muon.root
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZ4L.root output/output_feasibility_3lep_2024/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_3lep_2024/ZZ4L_tmp.root --output output/output_feasibility_3lep_2024/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_3lep_2024/ZZ4L_tmp.root
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZ3LNu.root output/output_feasibility_3lep_2024/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_3lep_2024/WZ3LNu_tmp.root --output output/output_feasibility_3lep_2024/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_3lep_2024/WZ3LNu_tmp.root
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTW.root output/output_feasibility_3lep_2024/TTW.root TTW TTV
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZhigh.root output/output_feasibility_3lep_2024/TTZhigh.root TTZhigh TTV
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZlow.root output/output_feasibility_3lep_2024/TTZlow.root TTZlow TTV
hadd -f output/output_feasibility_3lep_2024/TTV.root output/output_feasibility_3lep_2024/TTW.root output/output_feasibility_3lep_2024/TTZlow.root output/output_feasibility_3lep_2024/TTZhigh.root
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWW.root output/output_feasibility_3lep_2024/WWW.root WWW VVV
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWZ.root output/output_feasibility_3lep_2024/WWZ.root WWZ VVV
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZZ.root output/output_feasibility_3lep_2024/WZZ.root WZZ VVV
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZZ.root output/output_feasibility_3lep_2024/ZZZ.root ZZZ VVV
hadd -f output/output_feasibility_3lep_2024/VVV.root output/output_feasibility_3lep_2024/WWW.root output/output_feasibility_3lep_2024/WWZ.root output/output_feasibility_3lep_2024/WZZ.root output/output_feasibility_3lep_2024/ZZZ.root
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGlow.root output/output_feasibility_3lep_2024/ZGlow.root ZGlow VG
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGhigh.root output/output_feasibility_3lep_2024/ZGhigh.root ZGhigh VG
hadd -f output/output_feasibility_3lep_2024/XG_tmp.root output/output_feasibility_3lep_2024/ZGhigh.root output/output_feasibility_3lep_2024/ZGlow.root
python3 add_thunc.py --input output/output_feasibility_3lep_2024/XG_tmp.root --output output/output_feasibility_3lep_2024/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_feasibility_3lep_2024/XG_tmp.root
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWDPS.root output/output_feasibility_3lep_2024/WWDPS.root WWDPS WWDPS
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/mpmp_el.root output/output_feasibility_3lep_2024/mpmp_el.root mpmp_el signal
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/mpmp_sda.root output/output_feasibility_3lep_2024/mpmp_sda.root mpmp_sda signal
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/epmp_el.root output/output_feasibility_3lep_2024/epmp_el.root epmp_el signal
Feasibility_3lep 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/epmp_sda.root output/output_feasibility_3lep_2024/epmp_sda.root epmp_sda signal
hadd -f output/output_feasibility_3lep_2024/signal.root output/output_feasibility_3lep_2024/mpmp_el.root output/output_feasibility_3lep_2024/mpmp_sda.root output/output_feasibility_3lep_2024/epmp_el.root output/output_feasibility_3lep_2024/epmp_sda.root
python3 Create_fake_3lep.py --year=2024 --directory=output/output_feasibility_3lep_2024
hadd -f datacards/datacard_feasibility_3lep_2024.root output/output_feasibility_3lep_2024/nonprompt.root output/output_feasibility_3lep_2024/Data.root output/output_feasibility_3lep_2024/ZZ4L.root output/output_feasibility_3lep_2024/WZ3LNu.root output/output_feasibility_3lep_2024/XG.root output/output_feasibility_3lep_2024/TTV.root output/output_feasibility_3lep_2024/VVV.root output/output_feasibility_3lep_2024/WWDPS.root output/output_feasibility_3lep_2024/signal.root 
python3 Draw_feasibility_3lep.py --year=2024
