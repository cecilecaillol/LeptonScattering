Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/Muon.root output/output_feasibility_mumuSS_2023-preBPix/Muon.root Muon data_obs
hadd -f output/output_feasibility_mumuSS_2023-preBPix/Data.root output/output_feasibility_mumuSS_2023-preBPix/Muon.root
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/ZZ4L.root output/output_feasibility_mumuSS_2023-preBPix/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_mumuSS_2023-preBPix/ZZ4L_tmp.root --output output/output_feasibility_mumuSS_2023-preBPix/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2023-preBPix/ZZ4L_tmp.root
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/WZ3LNu.root output/output_feasibility_mumuSS_2023-preBPix/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_mumuSS_2023-preBPix/WZ3LNu_tmp.root --output output/output_feasibility_mumuSS_2023-preBPix/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2023-preBPix/WZ3LNu_tmp.root
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/TTW.root output/output_feasibility_mumuSS_2023-preBPix/TTW.root TTW TTV
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/TTZlow.root output/output_feasibility_mumuSS_2023-preBPix/TTZlow.root TTZlow TTV
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/TTZhigh.root output/output_feasibility_mumuSS_2023-preBPix/TTZhigh.root TTZhigh TTV
hadd -f output/output_feasibility_mumuSS_2023-preBPix/TTV.root output/output_feasibility_mumuSS_2023-preBPix/TTW.root output/output_feasibility_mumuSS_2023-preBPix/TTZlow.root output/output_feasibility_mumuSS_2023-preBPix/TTZhigh.root
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/WWW.root output/output_feasibility_mumuSS_2023-preBPix/WWW.root WWW VVV
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/WWZ.root output/output_feasibility_mumuSS_2023-preBPix/WWZ.root WWZ VVV
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/WZZ.root output/output_feasibility_mumuSS_2023-preBPix/WZZ.root WZZ VVV
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/ZZZ.root output/output_feasibility_mumuSS_2023-preBPix/ZZZ.root ZZZ VVV
hadd -f output/output_feasibility_mumuSS_2023-preBPix/VVV.root output/output_feasibility_mumuSS_2023-preBPix/WWW.root output/output_feasibility_mumuSS_2023-preBPix/WWZ.root output/output_feasibility_mumuSS_2023-preBPix/WZZ.root output/output_feasibility_mumuSS_2023-preBPix/ZZZ.root
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/WWDPS.root output/output_feasibility_mumuSS_2023-preBPix/WWDPS.root WWDPS WWDPS

Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/mpmp_el.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_el.root mpmp_el signal
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/mpmp_sda.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_sda.root mpmp_sda signal
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/epmp_el.root output/output_feasibility_mumuSS_2023-preBPix/epmp_el.root epmp_el signal
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/epmp_sda.root output/output_feasibility_mumuSS_2023-preBPix/epmp_sda.root epmp_sda signal
python3 add_SDunc.py output/output_feasibility_mumuSS_2023-preBPix ""
hadd -f output/output_feasibility_mumuSS_2023-preBPix/signal.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_el.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_sda.root output/output_feasibility_mumuSS_2023-preBPix/epmp_el.root output/output_feasibility_mumuSS_2023-preBPix/epmp_sda.root output/output_feasibility_mumuSS_2023-preBPix/softsurvival.root

Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/mpmp_el.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_el_fid.root mpmp_el signal_fid
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/mpmp_sda.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_sda_fid.root mpmp_sda signal_fid
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/epmp_el.root output/output_feasibility_mumuSS_2023-preBPix/epmp_el_fid.root epmp_el signal_fid
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/epmp_sda.root output/output_feasibility_mumuSS_2023-preBPix/epmp_sda_fid.root epmp_sda signal_fid
python3 add_SDunc.py output/output_feasibility_mumuSS_2023-preBPix _fid
hadd -f output/output_feasibility_mumuSS_2023-preBPix/signal_fid.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_el_fid.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_sda_fid.root output/output_feasibility_mumuSS_2023-preBPix/epmp_el_fid.root output/output_feasibility_mumuSS_2023-preBPix/epmp_sda_fid.root output/output_feasibility_mumuSS_2023-preBPix/softsurvival_fid.root

Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/mpmp_el.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_el_nonfid.root mpmp_el signal_nonfid
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/mpmp_sda.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_sda_nonfid.root mpmp_sda signal_nonfid
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/epmp_el.root output/output_feasibility_mumuSS_2023-preBPix/epmp_el_nonfid.root epmp_el signal_nonfid
Feasibility_mumuSS 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/epmp_sda.root output/output_feasibility_mumuSS_2023-preBPix/epmp_sda_nonfid.root epmp_sda signal_nonfid
python3 add_SDunc.py output/output_feasibility_mumuSS_2023-preBPix _nonfid
hadd -f output/output_feasibility_mumuSS_2023-preBPix/signal_nonfid.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_el_nonfid.root output/output_feasibility_mumuSS_2023-preBPix/mpmp_sda_nonfid.root output/output_feasibility_mumuSS_2023-preBPix/epmp_el_nonfid.root output/output_feasibility_mumuSS_2023-preBPix/epmp_sda_nonfid.root output/output_feasibility_mumuSS_2023-preBPix/softsurvival_nonfid.root

python3 Create_fake_mumu.py --year=2023-preBPix --directory=output/output_feasibility_mumuSS_2023-preBPix
hadd -f datacards/datacard_feasibility_mumuSS_2023-preBPix.root output/output_feasibility_mumuSS_2023-preBPix/nonprompt.root output/output_feasibility_mumuSS_2023-preBPix/Data.root output/output_feasibility_mumuSS_2023-preBPix/ZZ4L.root output/output_feasibility_mumuSS_2023-preBPix/WZ3LNu.root output/output_feasibility_mumuSS_2023-preBPix/VVV.root output/output_feasibility_mumuSS_2023-preBPix/TTV.root output/output_feasibility_mumuSS_2023-preBPix/WWDPS.root output/output_feasibility_mumuSS_2023-preBPix/signal.root output/output_feasibility_mumuSS_2023-preBPix/signal_fid.root output/output_feasibility_mumuSS_2023-preBPix/signal_nonfid.root
python3 Draw_feasibility_mumuSS.py --year=2023-preBPix
