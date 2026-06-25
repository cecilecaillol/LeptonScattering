Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/MuonEG.root output/output_feasibility_emuSS_2018/MuonEG.root MuonEG data_obs
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/SingleMuon.root output/output_feasibility_emuSS_2018/SingleMuon.root SingleMuon data_obs
hadd -f output/output_feasibility_emuSS_2018/Data.root output/output_feasibility_emuSS_2018/MuonEG.root output/output_feasibility_emuSS_2018/SingleMuon.root 
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/ZZ4L.root output/output_feasibility_emuSS_2018/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_emuSS_2018/ZZ4L_tmp.root --output output/output_feasibility_emuSS_2018/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_emuSS_2018/ZZ4L_tmp.root
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WZ3LNu.root output/output_feasibility_emuSS_2018/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_emuSS_2018/WZ3LNu_tmp.root --output output/output_feasibility_emuSS_2018/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_emuSS_2018/WZ3LNu_tmp.root
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/TTW.root output/output_feasibility_emuSS_2018/TTW.root TTW TTV
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/TTZ.root output/output_feasibility_emuSS_2018/TTZ.root TTZ TTV
hadd -f output/output_feasibility_emuSS_2018/TTV.root output/output_feasibility_emuSS_2018/TTW.root output/output_feasibility_emuSS_2018/TTZ.root
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WWW.root output/output_feasibility_emuSS_2018/WWW.root WWW VVV
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WWZ.root output/output_feasibility_emuSS_2018/WWZ.root WWZ VVV
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WZZ.root output/output_feasibility_emuSS_2018/WZZ.root WZZ VVV
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/ZZZ.root output/output_feasibility_emuSS_2018/ZZZ.root ZZZ VVV
hadd -f output/output_feasibility_emuSS_2018/VVV.root output/output_feasibility_emuSS_2018/WWW.root output/output_feasibility_emuSS_2018/WWZ.root output/output_feasibility_emuSS_2018/WZZ.root output/output_feasibility_emuSS_2018/ZZZ.root
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/ZG.root output/output_feasibility_emuSS_2018/ZG.root ZG VG
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WG.root output/output_feasibility_emuSS_2018/WG.root WG VG
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/TG.root output/output_feasibility_emuSS_2018/TG.root TG VG
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/TTG.root output/output_feasibility_emuSS_2018/TTG.root TTG VG
hadd -f output/output_feasibility_emuSS_2018/XG_tmp.root output/output_feasibility_emuSS_2018/ZG.root output/output_feasibility_emuSS_2018/WG.root output/output_feasibility_emuSS_2018/TG.root output/output_feasibility_emuSS_2018/TTG.root
python3 add_thunc.py --input output/output_feasibility_emuSS_2018/XG_tmp.root --output output/output_feasibility_emuSS_2018/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_feasibility_emuSS_2018/XG_tmp.root
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WWDPS.root output/output_feasibility_emuSS_2018/WWDPS.root WWDPS WWDPS

Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/mpmp_el.root output/output_feasibility_emuSS_2018/mpmp_el.root mpmp_el signal
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/mpmp_sda.root output/output_feasibility_emuSS_2018/mpmp_sda.root mpmp_sda signal
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/epmp_el.root output/output_feasibility_emuSS_2018/epmp_el.root epmp_el signal
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/epmp_sda.root output/output_feasibility_emuSS_2018/epmp_sda.root epmp_sda signal
python3 add_SDunc.py output/output_feasibility_emuSS_2018 ""
hadd -f output/output_feasibility_emuSS_2018/signal.root output/output_feasibility_emuSS_2018/mpmp_el.root output/output_feasibility_emuSS_2018/mpmp_sda.root output/output_feasibility_emuSS_2018/epmp_el.root output/output_feasibility_emuSS_2018/epmp_sda.root output/output_feasibility_emuSS_2018/softsurvival.root

Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/mpmp_el.root output/output_feasibility_emuSS_2018/mpmp_el_fid.root mpmp_el signal_fid
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/mpmp_sda.root output/output_feasibility_emuSS_2018/mpmp_sda_fid.root mpmp_sda signal_fid
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/epmp_el.root output/output_feasibility_emuSS_2018/epmp_el_fid.root epmp_el signal_fid
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/epmp_sda.root output/output_feasibility_emuSS_2018/epmp_sda_fid.root epmp_sda signal_fid
python3 add_SDunc.py output/output_feasibility_emuSS_2018 _fid
hadd -f output/output_feasibility_emuSS_2018/signal_fid.root output/output_feasibility_emuSS_2018/mpmp_el_fid.root output/output_feasibility_emuSS_2018/mpmp_sda_fid.root output/output_feasibility_emuSS_2018/epmp_el_fid.root output/output_feasibility_emuSS_2018/epmp_sda_fid.root output/output_feasibility_emuSS_2018/softsurvival_fid.root

Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/mpmp_el.root output/output_feasibility_emuSS_2018/mpmp_el_nonfid.root mpmp_el signal_nonfid
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/mpmp_sda.root output/output_feasibility_emuSS_2018/mpmp_sda_nonfid.root mpmp_sda signal_nonfid
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/epmp_el.root output/output_feasibility_emuSS_2018/epmp_el_nonfid.root epmp_el signal_nonfid
Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/epmp_sda.root output/output_feasibility_emuSS_2018/epmp_sda_nonfid.root epmp_sda signal_nonfid
python3 add_SDunc.py output/output_feasibility_emuSS_2018 _nonfid
hadd -f output/output_feasibility_emuSS_2018/signal_nonfid.root output/output_feasibility_emuSS_2018/mpmp_el_nonfid.root output/output_feasibility_emuSS_2018/mpmp_sda_nonfid.root output/output_feasibility_emuSS_2018/epmp_el_nonfid.root output/output_feasibility_emuSS_2018/epmp_sda_nonfid.root output/output_feasibility_emuSS_2018/softsurvival_nonfid.root

#Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/GGEE_el.root output/output_feasibility_emuSS_2018/GGEE_el.root GGEE_el GGLL
#Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/GGEE_elinel.root output/output_feasibility_emuSS_2018/GGEE_elinel.root GGEE_elinel GGLL
#Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/GGEE_inelel.root output/output_feasibility_emuSS_2018/GGEE_inelel.root GGEE_inelel GGLL
#Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/GGEE_inel.root output/output_feasibility_emuSS_2018/GGEE_inel.root GGEE_inel GGLL
#Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/GGMM_el.root output/output_feasibility_emuSS_2018/GGMM_el.root GGMM_el GGLL
#Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/GGMM_elinel.root output/output_feasibility_emuSS_2018/GGMM_elinel.root GGMM_elinel GGLL
#Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/GGMM_inelel.root output/output_feasibility_emuSS_2018/GGMM_inelel.root GGMM_inelel GGLL
#Feasibility_emuSS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/GGMM_inel.root output/output_feasibility_emuSS_2018/GGMM_inel.root GGMM_inel GGLL
#hadd -f output/output_feasibility_emuSS_2018/GGLL.root output/output_feasibility_emuSS_2018/GGMM_*.root output/output_feasibility_emuSS_2018/GGEE_*.root

python3 Create_fake_2lep.py --year=2018 --directory=output/output_feasibility_emuSS_2018
python3 Create_chargemisid_2lep.py --year=2018 --directory=output/output_feasibility_emuSS_2018
hadd -f datacards/datacard_feasibility_emuSS_2018.root output/output_feasibility_emuSS_2018/nonprompt.root output/output_feasibility_emuSS_2018/chargemisid.root output/output_feasibility_emuSS_2018/Data.root output/output_feasibility_emuSS_2018/ZZ4L.root output/output_feasibility_emuSS_2018/WZ3LNu.root output/output_feasibility_emuSS_2018/XG.root output/output_feasibility_emuSS_2018/TTV.root output/output_feasibility_emuSS_2018/VVV.root output/output_feasibility_emuSS_2018/WWDPS.root output/output_feasibility_emuSS_2018/signal.root output/output_feasibility_emuSS_2018/signal_fid.root output/output_feasibility_emuSS_2018/signal_nonfid.root
python3 Draw_feasibility_emuSS.py --year=2018
