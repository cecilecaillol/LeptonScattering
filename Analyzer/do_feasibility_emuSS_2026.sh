Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2026/MuonEG.root output/output_feasibility_emuSS_2026/MuonEG.root MuonEG data_obs
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2026/Muon.root output/output_feasibility_emuSS_2026/Muon.root Muon data_obs
hadd -f output/output_feasibility_emuSS_2026/Data.root output/output_feasibility_emuSS_2026/MuonEG.root output/output_feasibility_emuSS_2026/Muon.root 
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZ4L.root output/output_feasibility_emuSS_2026/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_emuSS_2026/ZZ4L_tmp.root --output output/output_feasibility_emuSS_2026/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_emuSS_2026/ZZ4L_tmp.root
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZ3LNu.root output/output_feasibility_emuSS_2026/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_emuSS_2026/WZ3LNu_tmp.root --output output/output_feasibility_emuSS_2026/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_emuSS_2026/WZ3LNu_tmp.root
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTW.root output/output_feasibility_emuSS_2026/TTW.root TTW TTV
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZlow.root output/output_feasibility_emuSS_2026/TTZlow.root TTZlow TTV
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/TTZhigh.root output/output_feasibility_emuSS_2026/TTZhigh.root TTZhigh TTV
hadd -f output/output_feasibility_emuSS_2026/TTV.root output/output_feasibility_emuSS_2026/TTW.root output/output_feasibility_emuSS_2026/TTZlow.root output/output_feasibility_emuSS_2026/TTZhigh.root
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWW.root output/output_feasibility_emuSS_2026/WWW.root WWW VVV
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWZ.root output/output_feasibility_emuSS_2026/WWZ.root WWZ VVV
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WZZ.root output/output_feasibility_emuSS_2026/WZZ.root WZZ VVV
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZZZ.root output/output_feasibility_emuSS_2026/ZZZ.root ZZZ VVV
hadd -f output/output_feasibility_emuSS_2026/VVV.root output/output_feasibility_emuSS_2026/WWW.root output/output_feasibility_emuSS_2026/WWZ.root output/output_feasibility_emuSS_2026/WZZ.root output/output_feasibility_emuSS_2026/ZZZ.root
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGlow.root output/output_feasibility_emuSS_2026/ZGlow.root ZGlow VG
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/ZGhigh.root output/output_feasibility_emuSS_2026/ZGhigh.root ZGhigh VG
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WG.root output/output_feasibility_emuSS_2026/WG.root WG VG
hadd -f output/output_feasibility_emuSS_2026/XG_tmp.root output/output_feasibility_emuSS_2026/WG.root output/output_feasibility_emuSS_2026/ZGlow.root output/output_feasibility_emuSS_2026/ZGhigh.root
python3 add_thunc.py --input output/output_feasibility_emuSS_2026/XG_tmp.root --output output/output_feasibility_emuSS_2026/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_feasibility_emuSS_2026/XG_tmp.root
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/WWDPS.root output/output_feasibility_emuSS_2026/WWDPS.root WWDPS WWDPS

Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/mpmp_el.root output/output_feasibility_emuSS_2026/mpmp_el.root mpmp_el signal
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/mpmp_sda.root output/output_feasibility_emuSS_2026/mpmp_sda.root mpmp_sda signal
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/epmp_el.root output/output_feasibility_emuSS_2026/epmp_el.root epmp_el signal
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/epmp_sda.root output/output_feasibility_emuSS_2026/epmp_sda.root epmp_sda signal
python3 add_SDunc.py output/output_feasibility_emuSS_2026 ""
hadd -f output/output_feasibility_emuSS_2026/signal.root output/output_feasibility_emuSS_2026/mpmp_el.root output/output_feasibility_emuSS_2026/mpmp_sda.root output/output_feasibility_emuSS_2026/epmp_el.root output/output_feasibility_emuSS_2026/epmp_sda.root output/output_feasibility_emuSS_2026/softsurvival.root

Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/mpmp_el.root output/output_feasibility_emuSS_2026/mpmp_el_fid.root mpmp_el signal_fid
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/mpmp_sda.root output/output_feasibility_emuSS_2026/mpmp_sda_fid.root mpmp_sda signal_fid
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/epmp_el.root output/output_feasibility_emuSS_2026/epmp_el_fid.root epmp_el signal_fid
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/epmp_sda.root output/output_feasibility_emuSS_2026/epmp_sda_fid.root epmp_sda signal_fid
python3 add_SDunc.py output/output_feasibility_emuSS_2026 _fid
hadd -f output/output_feasibility_emuSS_2026/signal_fid.root output/output_feasibility_emuSS_2026/mpmp_el_fid.root output/output_feasibility_emuSS_2026/mpmp_sda_fid.root output/output_feasibility_emuSS_2026/epmp_el_fid.root output/output_feasibility_emuSS_2026/epmp_sda_fid.root output/output_feasibility_emuSS_2026/softsurvival_fid.root

Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/mpmp_el.root output/output_feasibility_emuSS_2026/mpmp_el_nonfid.root mpmp_el signal_nonfid
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/mpmp_sda.root output/output_feasibility_emuSS_2026/mpmp_sda_nonfid.root mpmp_sda signal_nonfid
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/epmp_el.root output/output_feasibility_emuSS_2026/epmp_el_nonfid.root epmp_el signal_nonfid
Feasibility_emuSS 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2024/epmp_sda.root output/output_feasibility_emuSS_2026/epmp_sda_nonfid.root epmp_sda signal_nonfid
python3 add_SDunc.py output/output_feasibility_emuSS_2026 _nonfid
hadd -f output/output_feasibility_emuSS_2026/signal_nonfid.root output/output_feasibility_emuSS_2026/mpmp_el_nonfid.root output/output_feasibility_emuSS_2026/mpmp_sda_nonfid.root output/output_feasibility_emuSS_2026/epmp_el_nonfid.root output/output_feasibility_emuSS_2026/epmp_sda_nonfid.root output/output_feasibility_emuSS_2026/softsurvival_nonfid.root

python3 Create_fake_2lep.py --year=2026 --directory=output/output_feasibility_emuSS_2026
python3 Create_chargemisid_2lep.py --year=2026 --directory=output/output_feasibility_emuSS_2026
hadd -f datacards/datacard_feasibility_emuSS_2026.root output/output_feasibility_emuSS_2026/nonprompt.root output/output_feasibility_emuSS_2026/chargemisid.root output/output_feasibility_emuSS_2026/Data.root output/output_feasibility_emuSS_2026/ZZ4L.root output/output_feasibility_emuSS_2026/WZ3LNu.root output/output_feasibility_emuSS_2026/XG.root output/output_feasibility_emuSS_2026/TTV.root output/output_feasibility_emuSS_2026/VVV.root output/output_feasibility_emuSS_2026/WWDPS.root output/output_feasibility_emuSS_2026/signal.root output/output_feasibility_emuSS_2026/signal_fid.root output/output_feasibility_emuSS_2026/signal_nonfid.root
python3 Draw_feasibility_emuSS.py --year=2026
