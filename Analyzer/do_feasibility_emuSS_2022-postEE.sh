Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/MuonEG.root output/output_feasibility_emuSS_2022-postEE/MuonEG.root MuonEG data_obs
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/Muon.root output/output_feasibility_emuSS_2022-postEE/Muon.root Muon data_obs
hadd -f output/output_feasibility_emuSS_2022-postEE/Data.root output/output_feasibility_emuSS_2022-postEE/MuonEG.root output/output_feasibility_emuSS_2022-postEE/Muon.root 
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/ZZ4L.root output/output_feasibility_emuSS_2022-postEE/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_emuSS_2022-postEE/ZZ4L_tmp.root --output output/output_feasibility_emuSS_2022-postEE/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_emuSS_2022-postEE/ZZ4L_tmp.root
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/WZ3LNu.root output/output_feasibility_emuSS_2022-postEE/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_emuSS_2022-postEE/WZ3LNu_tmp.root --output output/output_feasibility_emuSS_2022-postEE/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_emuSS_2022-postEE/WZ3LNu_tmp.root
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/TTW.root output/output_feasibility_emuSS_2022-postEE/TTW.root TTW TTV
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/TTZlow.root output/output_feasibility_emuSS_2022-postEE/TTZlow.root TTZlow TTV
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/TTZhigh.root output/output_feasibility_emuSS_2022-postEE/TTZhigh.root TTZhigh TTV
hadd -f output/output_feasibility_emuSS_2022-postEE/TTV.root output/output_feasibility_emuSS_2022-postEE/TTW.root output/output_feasibility_emuSS_2022-postEE/TTZlow.root output/output_feasibility_emuSS_2022-postEE/TTZhigh.root
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/WWW.root output/output_feasibility_emuSS_2022-postEE/WWW.root WWW VVV
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/WWZ.root output/output_feasibility_emuSS_2022-postEE/WWZ.root WWZ VVV
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/WZZ.root output/output_feasibility_emuSS_2022-postEE/WZZ.root WZZ VVV
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/ZZZ.root output/output_feasibility_emuSS_2022-postEE/ZZZ.root ZZZ VVV
hadd -f output/output_feasibility_emuSS_2022-postEE/VVV.root output/output_feasibility_emuSS_2022-postEE/WWW.root output/output_feasibility_emuSS_2022-postEE/WWZ.root output/output_feasibility_emuSS_2022-postEE/WZZ.root output/output_feasibility_emuSS_2022-postEE/ZZZ.root
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/ZGlow10to100.root output/output_feasibility_emuSS_2022-postEE/ZGlow10to100.root ZGlow10to100 VG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/ZGlow100to200.root output/output_feasibility_emuSS_2022-postEE/ZGlow100to200.root ZGlow100to200 VG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/ZGlow200.root output/output_feasibility_emuSS_2022-postEE/ZGlow200.root ZGlow200 VG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/ZGhigh10to100.root output/output_feasibility_emuSS_2022-postEE/ZGhigh10to100.root ZGhigh10to100 VG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/ZGhigh100to200.root output/output_feasibility_emuSS_2022-postEE/ZGhigh100to200.root ZGhigh100to200 VG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/ZGhigh200.root output/output_feasibility_emuSS_2022-postEE/ZGhigh200.root ZGhigh200 VG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/TTG10to100.root output/output_feasibility_emuSS_2022-postEE/TTG10to100.root TTG10to100 TTG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/TTG100to200.root output/output_feasibility_emuSS_2022-postEE/TTG100to200.root TTG100to200 TTG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/TTG200.root output/output_feasibility_emuSS_2022-postEE/TTG200.root TTG200 TTG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/WG10to100.root output/output_feasibility_emuSS_2022-postEE/WG10to100.root WG10to100 VG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/WG100to200.root output/output_feasibility_emuSS_2022-postEE/WG100to200.root WG100to200 VG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/WG200to400.root output/output_feasibility_emuSS_2022-postEE/WG200to400.root WG200to400 VG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/WG400to600.root output/output_feasibility_emuSS_2022-postEE/WG400to600.root WG400to600 VG
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/WG600.root output/output_feasibility_emuSS_2022-postEE/WG600.root WG600 VG
hadd -f output/output_feasibility_emuSS_2022-postEE/XG_tmp.root output/output_feasibility_emuSS_2022-postEE/ZGlow10to100.root output/output_feasibility_emuSS_2022-postEE/ZGlow100to200.root output/output_feasibility_emuSS_2022-postEE/ZGlow200.root output/output_feasibility_emuSS_2022-postEE/ZGhigh10to100.root output/output_feasibility_emuSS_2022-postEE/ZGhigh100to200.root output/output_feasibility_emuSS_2022-postEE/ZGhigh200.root output/output_feasibility_emuSS_2022-postEE/TTG10to100.root output/output_feasibility_emuSS_2022-postEE/TTG100to200.root output/output_feasibility_emuSS_2022-postEE/TTG200.root output/output_feasibility_emuSS_2022-postEE/WG10to100.root output/output_feasibility_emuSS_2022-postEE/WG100to200.root output/output_feasibility_emuSS_2022-postEE/WG200to400.root output/output_feasibility_emuSS_2022-postEE/WG400to600.root output/output_feasibility_emuSS_2022-postEE/WG600.root
python3 add_thunc.py --input output/output_feasibility_emuSS_2022-postEE/XG_tmp.root --output output/output_feasibility_emuSS_2022-postEE/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_feasibility_emuSS_2022-postEE/XG_tmp.root
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/WWDPS.root output/output_feasibility_emuSS_2022-postEE/WWDPS.root WWDPS WWDPS

Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/mpmp_el.root output/output_feasibility_emuSS_2022-postEE/mpmp_el.root mpmp_el signal
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/mpmp_sda.root output/output_feasibility_emuSS_2022-postEE/mpmp_sda.root mpmp_sda signal
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/epmp_el.root output/output_feasibility_emuSS_2022-postEE/epmp_el.root epmp_el signal
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/epmp_sda.root output/output_feasibility_emuSS_2022-postEE/epmp_sda.root epmp_sda signal
python3 add_SDunc.py output/output_feasibility_emuSS_2022-postEE ""
hadd -f output/output_feasibility_emuSS_2022-postEE/signal.root output/output_feasibility_emuSS_2022-postEE/mpmp_el.root output/output_feasibility_emuSS_2022-postEE/mpmp_sda.root output/output_feasibility_emuSS_2022-postEE/epmp_el.root output/output_feasibility_emuSS_2022-postEE/epmp_sda.root output/output_feasibility_emuSS_2022-postEE/softsurvival.root

Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/mpmp_el.root output/output_feasibility_emuSS_2022-postEE/mpmp_el_fid.root mpmp_el signal_fid
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/mpmp_sda.root output/output_feasibility_emuSS_2022-postEE/mpmp_sda_fid.root mpmp_sda signal_fid
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/epmp_el.root output/output_feasibility_emuSS_2022-postEE/epmp_el_fid.root epmp_el signal_fid
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/epmp_sda.root output/output_feasibility_emuSS_2022-postEE/epmp_sda_fid.root epmp_sda signal_fid
python3 add_SDunc.py output/output_feasibility_emuSS_2022-postEE _fid
hadd -f output/output_feasibility_emuSS_2022-postEE/signal_fid.root output/output_feasibility_emuSS_2022-postEE/mpmp_el_fid.root output/output_feasibility_emuSS_2022-postEE/mpmp_sda_fid.root output/output_feasibility_emuSS_2022-postEE/epmp_el_fid.root output/output_feasibility_emuSS_2022-postEE/epmp_sda_fid.root output/output_feasibility_emuSS_2022-postEE/softsurvival_fid.root

Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/mpmp_el.root output/output_feasibility_emuSS_2022-postEE/mpmp_el_nonfid.root mpmp_el signal_nonfid
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/mpmp_sda.root output/output_feasibility_emuSS_2022-postEE/mpmp_sda_nonfid.root mpmp_sda signal_nonfid
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/epmp_el.root output/output_feasibility_emuSS_2022-postEE/epmp_el_nonfid.root epmp_el signal_nonfid
Feasibility_emuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2022-postEE/epmp_sda.root output/output_feasibility_emuSS_2022-postEE/epmp_sda_nonfid.root epmp_sda signal_nonfid
python3 add_SDunc.py output/output_feasibility_emuSS_2022-postEE _nonfid
hadd -f output/output_feasibility_emuSS_2022-postEE/signal_nonfid.root output/output_feasibility_emuSS_2022-postEE/mpmp_el_nonfid.root output/output_feasibility_emuSS_2022-postEE/mpmp_sda_nonfid.root output/output_feasibility_emuSS_2022-postEE/epmp_el_nonfid.root output/output_feasibility_emuSS_2022-postEE/epmp_sda_nonfid.root output/output_feasibility_emuSS_2022-postEE/softsurvival_nonfid.root

python3 Create_fake_2lep.py --year=2022-postEE --directory=output/output_feasibility_emuSS_2022-postEE
python3 Create_chargemisid_2lep.py --year=2022-postEE --directory=output/output_feasibility_emuSS_2022-postEE
hadd -f datacards/datacard_feasibility_emuSS_2022-postEE.root output/output_feasibility_emuSS_2022-postEE/nonprompt.root output/output_feasibility_emuSS_2022-postEE/chargemisid.root output/output_feasibility_emuSS_2022-postEE/Data.root output/output_feasibility_emuSS_2022-postEE/ZZ4L.root output/output_feasibility_emuSS_2022-postEE/WZ3LNu.root output/output_feasibility_emuSS_2022-postEE/XG.root output/output_feasibility_emuSS_2022-postEE/TTV.root output/output_feasibility_emuSS_2022-postEE/VVV.root output/output_feasibility_emuSS_2022-postEE/WWDPS.root output/output_feasibility_emuSS_2022-postEE/signal.root output/output_feasibility_emuSS_2022-postEE/signal_fid.root output/output_feasibility_emuSS_2022-postEE/signal_nonfid.root
python3 Draw_feasibility_emuSS.py --year=2022-postEE
