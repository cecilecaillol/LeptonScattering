Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/MuonEG.root output/output_feasibility_emuSS_2023-preBPix/MuonEG.root MuonEG data_obs
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/Muon.root output/output_feasibility_emuSS_2023-preBPix/Muon.root Muon data_obs
hadd -f output/output_feasibility_emuSS_2023-preBPix/Data.root output/output_feasibility_emuSS_2023-preBPix/MuonEG.root output/output_feasibility_emuSS_2023-preBPix/Muon.root 
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZZ4L.root output/output_feasibility_emuSS_2023-preBPix/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_emuSS_2023-preBPix/ZZ4L_tmp.root --output output/output_feasibility_emuSS_2023-preBPix/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_emuSS_2023-preBPix/ZZ4L_tmp.root
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WZ3LNu.root output/output_feasibility_emuSS_2023-preBPix/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_emuSS_2023-preBPix/WZ3LNu_tmp.root --output output/output_feasibility_emuSS_2023-preBPix/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_emuSS_2023-preBPix/WZ3LNu_tmp.root
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTW.root output/output_feasibility_emuSS_2023-preBPix/TTW.root TTW TTV
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTZlow.root output/output_feasibility_emuSS_2023-preBPix/TTZlow.root TTZlow TTV
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTZhigh.root output/output_feasibility_emuSS_2023-preBPix/TTZhigh.root TTZhigh TTV
hadd -f output/output_feasibility_emuSS_2023-preBPix/TTV.root output/output_feasibility_emuSS_2023-preBPix/TTW.root output/output_feasibility_emuSS_2023-preBPix/TTZlow.root output/output_feasibility_emuSS_2023-preBPix/TTZhigh.root
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WWW.root output/output_feasibility_emuSS_2023-preBPix/WWW.root WWW VVV
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WWZ.root output/output_feasibility_emuSS_2023-preBPix/WWZ.root WWZ VVV
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WZZ.root output/output_feasibility_emuSS_2023-preBPix/WZZ.root WZZ VVV
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZZZ.root output/output_feasibility_emuSS_2023-preBPix/ZZZ.root ZZZ VVV
hadd -f output/output_feasibility_emuSS_2023-preBPix/VVV.root output/output_feasibility_emuSS_2023-preBPix/WWW.root output/output_feasibility_emuSS_2023-preBPix/WWZ.root output/output_feasibility_emuSS_2023-preBPix/WZZ.root output/output_feasibility_emuSS_2023-preBPix/ZZZ.root
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGlow10to100.root output/output_feasibility_emuSS_2023-preBPix/ZGlow10to100.root ZGlow10to100 VG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGlow100to200.root output/output_feasibility_emuSS_2023-preBPix/ZGlow100to200.root ZGlow100to200 VG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGlow200.root output/output_feasibility_emuSS_2023-preBPix/ZGlow200.root ZGlow200 VG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGhigh10to100.root output/output_feasibility_emuSS_2023-preBPix/ZGhigh10to100.root ZGhigh10to100 VG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGhigh100to200.root output/output_feasibility_emuSS_2023-preBPix/ZGhigh100to200.root ZGhigh100to200 VG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/ZGhigh200.root output/output_feasibility_emuSS_2023-preBPix/ZGhigh200.root ZGhigh200 VG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTG10to100.root output/output_feasibility_emuSS_2023-preBPix/TTG10to100.root TTG10to100 TTG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTG100to200.root output/output_feasibility_emuSS_2023-preBPix/TTG100to200.root TTG100to200 TTG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/TTG200.root output/output_feasibility_emuSS_2023-preBPix/TTG200.root TTG200 TTG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WG10to100.root output/output_feasibility_emuSS_2023-preBPix/WG10to100.root WG10to100 VG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WG100to200.root output/output_feasibility_emuSS_2023-preBPix/WG100to200.root WG100to200 VG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WG200to400.root output/output_feasibility_emuSS_2023-preBPix/WG200to400.root WG200to400 VG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WG400to600.root output/output_feasibility_emuSS_2023-preBPix/WG400to600.root WG400to600 VG
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WG600.root output/output_feasibility_emuSS_2023-preBPix/WG600.root WG600 VG
hadd -f output/output_feasibility_emuSS_2023-preBPix/XG_tmp.root output/output_feasibility_emuSS_2023-preBPix/ZGlow10to100.root output/output_feasibility_emuSS_2023-preBPix/ZGlow100to200.root output/output_feasibility_emuSS_2023-preBPix/ZGlow200.root output/output_feasibility_emuSS_2023-preBPix/ZGhigh10to100.root output/output_feasibility_emuSS_2023-preBPix/ZGhigh100to200.root output/output_feasibility_emuSS_2023-preBPix/ZGhigh200.root output/output_feasibility_emuSS_2023-preBPix/TTG10to100.root output/output_feasibility_emuSS_2023-preBPix/TTG100to200.root output/output_feasibility_emuSS_2023-preBPix/TTG200.root output/output_feasibility_emuSS_2023-preBPix/WG10to100.root output/output_feasibility_emuSS_2023-preBPix/WG100to200.root output/output_feasibility_emuSS_2023-preBPix/WG200to400.root output/output_feasibility_emuSS_2023-preBPix/WG400to600.root output/output_feasibility_emuSS_2023-preBPix/WG600.root
python3 add_thunc.py --input output/output_feasibility_emuSS_2023-preBPix/XG_tmp.root --output output/output_feasibility_emuSS_2023-preBPix/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_feasibility_emuSS_2023-preBPix/XG_tmp.root
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/WWDPS.root output/output_feasibility_emuSS_2023-preBPix/WWDPS.root WWDPS WWDPS

Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/mpmp_el.root output/output_feasibility_emuSS_2023-preBPix/mpmp_el.root mpmp_el signal
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/mpmp_sda.root output/output_feasibility_emuSS_2023-preBPix/mpmp_sda.root mpmp_sda signal
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/epmp_el.root output/output_feasibility_emuSS_2023-preBPix/epmp_el.root epmp_el signal
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/epmp_sda.root output/output_feasibility_emuSS_2023-preBPix/epmp_sda.root epmp_sda signal
python3 add_SDunc.py output/output_feasibility_emuSS_2023-preBPix ""
hadd -f output/output_feasibility_emuSS_2023-preBPix/signal.root output/output_feasibility_emuSS_2023-preBPix/mpmp_el.root output/output_feasibility_emuSS_2023-preBPix/mpmp_sda.root output/output_feasibility_emuSS_2023-preBPix/epmp_el.root output/output_feasibility_emuSS_2023-preBPix/epmp_sda.root output/output_feasibility_emuSS_2023-preBPix/softsurvival.root

Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/mpmp_el.root output/output_feasibility_emuSS_2023-preBPix/mpmp_el_fid.root mpmp_el signal_fid
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/mpmp_sda.root output/output_feasibility_emuSS_2023-preBPix/mpmp_sda_fid.root mpmp_sda signal_fid
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/epmp_el.root output/output_feasibility_emuSS_2023-preBPix/epmp_el_fid.root epmp_el signal_fid
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/epmp_sda.root output/output_feasibility_emuSS_2023-preBPix/epmp_sda_fid.root epmp_sda signal_fid
python3 add_SDunc.py output/output_feasibility_emuSS_2023-preBPix _fid
hadd -f output/output_feasibility_emuSS_2023-preBPix/signal_fid.root output/output_feasibility_emuSS_2023-preBPix/mpmp_el_fid.root output/output_feasibility_emuSS_2023-preBPix/mpmp_sda_fid.root output/output_feasibility_emuSS_2023-preBPix/epmp_el_fid.root output/output_feasibility_emuSS_2023-preBPix/epmp_sda_fid.root output/output_feasibility_emuSS_2023-preBPix/softsurvival_fid.root

Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/mpmp_el.root output/output_feasibility_emuSS_2023-preBPix/mpmp_el_nonfid.root mpmp_el signal_nonfid
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/mpmp_sda.root output/output_feasibility_emuSS_2023-preBPix/mpmp_sda_nonfid.root mpmp_sda signal_nonfid
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/epmp_el.root output/output_feasibility_emuSS_2023-preBPix/epmp_el_nonfid.root epmp_el signal_nonfid
Feasibility_emuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2023-preBPix/epmp_sda.root output/output_feasibility_emuSS_2023-preBPix/epmp_sda_nonfid.root epmp_sda signal_nonfid
python3 add_SDunc.py output/output_feasibility_emuSS_2023-preBPix _nonfid
hadd -f output/output_feasibility_emuSS_2023-preBPix/signal_nonfid.root output/output_feasibility_emuSS_2023-preBPix/mpmp_el_nonfid.root output/output_feasibility_emuSS_2023-preBPix/mpmp_sda_nonfid.root output/output_feasibility_emuSS_2023-preBPix/epmp_el_nonfid.root output/output_feasibility_emuSS_2023-preBPix/epmp_sda_nonfid.root output/output_feasibility_emuSS_2023-preBPix/softsurvival_nonfid.root

python3 Create_fake_2lep.py --year=2023-preBPix --directory=output/output_feasibility_emuSS_2023-preBPix
python3 Create_chargemisid_2lep.py --year=2023-preBPix --directory=output/output_feasibility_emuSS_2023-preBPix
hadd -f datacards/datacard_feasibility_emuSS_2023-preBPix.root output/output_feasibility_emuSS_2023-preBPix/nonprompt.root output/output_feasibility_emuSS_2023-preBPix/chargemisid.root output/output_feasibility_emuSS_2023-preBPix/Data.root output/output_feasibility_emuSS_2023-preBPix/ZZ4L.root output/output_feasibility_emuSS_2023-preBPix/WZ3LNu.root output/output_feasibility_emuSS_2023-preBPix/XG.root output/output_feasibility_emuSS_2023-preBPix/TTV.root output/output_feasibility_emuSS_2023-preBPix/VVV.root output/output_feasibility_emuSS_2023-preBPix/WWDPS.root output/output_feasibility_emuSS_2023-preBPix/signal.root output/output_feasibility_emuSS_2023-preBPix/signal_fid.root output/output_feasibility_emuSS_2023-preBPix/signal_nonfid.root
python3 Draw_feasibility_emuSS.py --year=2023-preBPix
