Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/Muon.root output/output_feasibility_mumuSS_2023-postBPix/Muon.root Muon data_obs
hadd -f output/output_feasibility_mumuSS_2023-postBPix/Data.root output/output_feasibility_mumuSS_2023-postBPix/Muon.root
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/ZZ4L.root output/output_feasibility_mumuSS_2023-postBPix/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_mumuSS_2023-postBPix/ZZ4L_tmp.root --output output/output_feasibility_mumuSS_2023-postBPix/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2023-postBPix/ZZ4L_tmp.root
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/WZ3LNu.root output/output_feasibility_mumuSS_2023-postBPix/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_mumuSS_2023-postBPix/WZ3LNu_tmp.root --output output/output_feasibility_mumuSS_2023-postBPix/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2023-postBPix/WZ3LNu_tmp.root
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/TTW.root output/output_feasibility_mumuSS_2023-postBPix/TTW.root TTW TTV
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/TTZlow.root output/output_feasibility_mumuSS_2023-postBPix/TTZlow.root TTZlow TTV
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/TTZhigh.root output/output_feasibility_mumuSS_2023-postBPix/TTZhigh.root TTZhigh TTV
hadd -f output/output_feasibility_mumuSS_2023-postBPix/TTV.root output/output_feasibility_mumuSS_2023-postBPix/TTW.root output/output_feasibility_mumuSS_2023-postBPix/TTZlow.root output/output_feasibility_mumuSS_2023-postBPix/TTZhigh.root
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/WWW.root output/output_feasibility_mumuSS_2023-postBPix/WWW.root WWW VVV
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/WWZ.root output/output_feasibility_mumuSS_2023-postBPix/WWZ.root WWZ VVV
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/WZZ.root output/output_feasibility_mumuSS_2023-postBPix/WZZ.root WZZ VVV
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/ZZZ.root output/output_feasibility_mumuSS_2023-postBPix/ZZZ.root ZZZ VVV
hadd -f output/output_feasibility_mumuSS_2023-postBPix/VVV.root output/output_feasibility_mumuSS_2023-postBPix/WWW.root output/output_feasibility_mumuSS_2023-postBPix/WWZ.root output/output_feasibility_mumuSS_2023-postBPix/WZZ.root output/output_feasibility_mumuSS_2023-postBPix/ZZZ.root
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/WWDPS.root output/output_feasibility_mumuSS_2023-postBPix/WWDPS.root WWDPS WWDPS

Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/mpmp_el.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_el.root mpmp_el signal
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/mpmp_sda.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_sda.root mpmp_sda signal
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/epmp_el.root output/output_feasibility_mumuSS_2023-postBPix/epmp_el.root epmp_el signal
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/epmp_sda.root output/output_feasibility_mumuSS_2023-postBPix/epmp_sda.root epmp_sda signal
python3 add_SDunc.py output/output_feasibility_mumuSS_2023-postBPix ""
hadd -f output/output_feasibility_mumuSS_2023-postBPix/signal.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_el.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_sda.root output/output_feasibility_mumuSS_2023-postBPix/epmp_el.root output/output_feasibility_mumuSS_2023-postBPix/epmp_sda.root output/output_feasibility_mumuSS_2023-postBPix/softsurvival.root

Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/mpmp_el.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_el_fid.root mpmp_el signal_fid
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/mpmp_sda.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_sda_fid.root mpmp_sda signal_fid
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/epmp_el.root output/output_feasibility_mumuSS_2023-postBPix/epmp_el_fid.root epmp_el signal_fid
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/epmp_sda.root output/output_feasibility_mumuSS_2023-postBPix/epmp_sda_fid.root epmp_sda signal_fid
python3 add_SDunc.py output/output_feasibility_mumuSS_2023-postBPix _fid
hadd -f output/output_feasibility_mumuSS_2023-postBPix/signal_fid.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_el_fid.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_sda_fid.root output/output_feasibility_mumuSS_2023-postBPix/epmp_el_fid.root output/output_feasibility_mumuSS_2023-postBPix/epmp_sda_fid.root output/output_feasibility_mumuSS_2023-postBPix/softsurvival_fid.root

Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/mpmp_el.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_el_nonfid.root mpmp_el signal_nonfid
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/mpmp_sda.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_sda_nonfid.root mpmp_sda signal_nonfid
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/epmp_el.root output/output_feasibility_mumuSS_2023-postBPix/epmp_el_nonfid.root epmp_el signal_nonfid
Feasibility_mumuSS 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/epmp_sda.root output/output_feasibility_mumuSS_2023-postBPix/epmp_sda_nonfid.root epmp_sda signal_nonfid
python3 add_SDunc.py output/output_feasibility_mumuSS_2023-postBPix _nonfid
hadd -f output/output_feasibility_mumuSS_2023-postBPix/signal_nonfid.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_el_nonfid.root output/output_feasibility_mumuSS_2023-postBPix/mpmp_sda_nonfid.root output/output_feasibility_mumuSS_2023-postBPix/epmp_el_nonfid.root output/output_feasibility_mumuSS_2023-postBPix/epmp_sda_nonfid.root output/output_feasibility_mumuSS_2023-postBPix/softsurvival_nonfid.root

python3 Create_fake_mumu.py --year=2023-postBPix --directory=output/output_feasibility_mumuSS_2023-postBPix
hadd -f datacards/datacard_feasibility_mumuSS_2023-postBPix.root output/output_feasibility_mumuSS_2023-postBPix/nonprompt.root output/output_feasibility_mumuSS_2023-postBPix/Data.root output/output_feasibility_mumuSS_2023-postBPix/ZZ4L.root output/output_feasibility_mumuSS_2023-postBPix/WZ3LNu.root output/output_feasibility_mumuSS_2023-postBPix/VVV.root output/output_feasibility_mumuSS_2023-postBPix/TTV.root output/output_feasibility_mumuSS_2023-postBPix/WWDPS.root output/output_feasibility_mumuSS_2023-postBPix/signal.root output/output_feasibility_mumuSS_2023-postBPix/signal_fid.root output/output_feasibility_mumuSS_2023-postBPix/signal_nonfid.root
python3 Draw_feasibility_mumuSS.py --year=2023-postBPix
