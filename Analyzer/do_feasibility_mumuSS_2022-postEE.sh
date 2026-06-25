Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/Muon.root output/output_feasibility_mumuSS_2022-postEE/Muon.root Muon data_obs
hadd -f output/output_feasibility_mumuSS_2022-postEE/Data.root output/output_feasibility_mumuSS_2022-postEE/Muon.root
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/ZZ4L.root output/output_feasibility_mumuSS_2022-postEE/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_mumuSS_2022-postEE/ZZ4L_tmp.root --output output/output_feasibility_mumuSS_2022-postEE/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2022-postEE/ZZ4L_tmp.root
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/WZ3LNu.root output/output_feasibility_mumuSS_2022-postEE/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_mumuSS_2022-postEE/WZ3LNu_tmp.root --output output/output_feasibility_mumuSS_2022-postEE/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2022-postEE/WZ3LNu_tmp.root
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/TTW.root output/output_feasibility_mumuSS_2022-postEE/TTW.root TTW TTV
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/TTZlow.root output/output_feasibility_mumuSS_2022-postEE/TTZlow.root TTZlow TTV
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/TTZhigh.root output/output_feasibility_mumuSS_2022-postEE/TTZhigh.root TTZhigh TTV
hadd -f output/output_feasibility_mumuSS_2022-postEE/TTV.root output/output_feasibility_mumuSS_2022-postEE/TTW.root output/output_feasibility_mumuSS_2022-postEE/TTZlow.root output/output_feasibility_mumuSS_2022-postEE/TTZhigh.root
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/WWW.root output/output_feasibility_mumuSS_2022-postEE/WWW.root WWW VVV
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/WWZ.root output/output_feasibility_mumuSS_2022-postEE/WWZ.root WWZ VVV
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/WZZ.root output/output_feasibility_mumuSS_2022-postEE/WZZ.root WZZ VVV
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/ZZZ.root output/output_feasibility_mumuSS_2022-postEE/ZZZ.root ZZZ VVV
hadd -f output/output_feasibility_mumuSS_2022-postEE/VVV.root output/output_feasibility_mumuSS_2022-postEE/WWW.root output/output_feasibility_mumuSS_2022-postEE/WWZ.root output/output_feasibility_mumuSS_2022-postEE/WZZ.root output/output_feasibility_mumuSS_2022-postEE/ZZZ.root
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/WWDPS.root output/output_feasibility_mumuSS_2022-postEE/WWDPS.root WWDPS WWDPS

Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/mpmp_el.root output/output_feasibility_mumuSS_2022-postEE/mpmp_el.root mpmp_el signal
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/mpmp_sda.root output/output_feasibility_mumuSS_2022-postEE/mpmp_sda.root mpmp_sda signal
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/epmp_el.root output/output_feasibility_mumuSS_2022-postEE/epmp_el.root epmp_el signal
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/epmp_sda.root output/output_feasibility_mumuSS_2022-postEE/epmp_sda.root epmp_sda signal
python3 add_SDunc.py output/output_feasibility_mumuSS_2022-postEE ""
hadd -f output/output_feasibility_mumuSS_2022-postEE/signal.root output/output_feasibility_mumuSS_2022-postEE/mpmp_el.root output/output_feasibility_mumuSS_2022-postEE/mpmp_sda.root output/output_feasibility_mumuSS_2022-postEE/epmp_el.root output/output_feasibility_mumuSS_2022-postEE/epmp_sda.root output/output_feasibility_mumuSS_2022-postEE/softsurvival.root

Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/mpmp_el.root output/output_feasibility_mumuSS_2022-postEE/mpmp_el_fid.root mpmp_el signal_fid
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/mpmp_sda.root output/output_feasibility_mumuSS_2022-postEE/mpmp_sda_fid.root mpmp_sda signal_fid
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/epmp_el.root output/output_feasibility_mumuSS_2022-postEE/epmp_el_fid.root epmp_el signal_fid
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/epmp_sda.root output/output_feasibility_mumuSS_2022-postEE/epmp_sda_fid.root epmp_sda signal_fid
python3 add_SDunc.py output/output_feasibility_mumuSS_2022-postEE _fid
hadd -f output/output_feasibility_mumuSS_2022-postEE/signal_fid.root output/output_feasibility_mumuSS_2022-postEE/mpmp_el_fid.root output/output_feasibility_mumuSS_2022-postEE/mpmp_sda_fid.root output/output_feasibility_mumuSS_2022-postEE/epmp_el_fid.root output/output_feasibility_mumuSS_2022-postEE/epmp_sda_fid.root output/output_feasibility_mumuSS_2022-postEE/softsurvival_fid.root

Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/mpmp_el.root output/output_feasibility_mumuSS_2022-postEE/mpmp_el_nonfid.root mpmp_el signal_nonfid
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/mpmp_sda.root output/output_feasibility_mumuSS_2022-postEE/mpmp_sda_nonfid.root mpmp_sda signal_nonfid
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/epmp_el.root output/output_feasibility_mumuSS_2022-postEE/epmp_el_nonfid.root epmp_el signal_nonfid
Feasibility_mumuSS 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/epmp_sda.root output/output_feasibility_mumuSS_2022-postEE/epmp_sda_nonfid.root epmp_sda signal_nonfid
python3 add_SDunc.py output/output_feasibility_mumuSS_2022-postEE _nonfid
hadd -f output/output_feasibility_mumuSS_2022-postEE/signal_nonfid.root output/output_feasibility_mumuSS_2022-postEE/mpmp_el_nonfid.root output/output_feasibility_mumuSS_2022-postEE/mpmp_sda_nonfid.root output/output_feasibility_mumuSS_2022-postEE/epmp_el_nonfid.root output/output_feasibility_mumuSS_2022-postEE/epmp_sda_nonfid.root output/output_feasibility_mumuSS_2022-postEE/softsurvival_nonfid.root

python3 Create_fake_mumu.py --year=2022-postEE --directory=output/output_feasibility_mumuSS_2022-postEE
hadd -f datacards/datacard_feasibility_mumuSS_2022-postEE.root output/output_feasibility_mumuSS_2022-postEE/nonprompt.root output/output_feasibility_mumuSS_2022-postEE/Data.root output/output_feasibility_mumuSS_2022-postEE/ZZ4L.root output/output_feasibility_mumuSS_2022-postEE/WZ3LNu.root output/output_feasibility_mumuSS_2022-postEE/VVV.root output/output_feasibility_mumuSS_2022-postEE/TTV.root output/output_feasibility_mumuSS_2022-postEE/WWDPS.root output/output_feasibility_mumuSS_2022-postEE/signal.root output/output_feasibility_mumuSS_2022-postEE/signal_fid.root output/output_feasibility_mumuSS_2022-postEE/signal_nonfid.root
python3 Draw_feasibility_mumuSS.py --year=2022-postEE
