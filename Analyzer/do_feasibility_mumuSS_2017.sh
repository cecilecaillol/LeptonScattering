Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/SingleMuon.root output/output_feasibility_mumuSS_2017/SingleMuon.root SingleMuon data_obs
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/DoubleMuon.root output/output_feasibility_mumuSS_2017/DoubleMuon.root DoubleMuon data_obs
hadd -f output/output_feasibility_mumuSS_2017/Data.root output/output_feasibility_mumuSS_2017/DoubleMuon.root output/output_feasibility_mumuSS_2017/SingleMuon.root 
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/ZZ4L.root output/output_feasibility_mumuSS_2017/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_mumuSS_2017/ZZ4L_tmp.root --output output/output_feasibility_mumuSS_2017/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2017/ZZ4L_tmp.root
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/WZ3LNu.root output/output_feasibility_mumuSS_2017/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_mumuSS_2017/WZ3LNu_tmp.root --output output/output_feasibility_mumuSS_2017/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2017/WZ3LNu_tmp.root
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/WWW.root output/output_feasibility_mumuSS_2017/WWW.root WWW VVV
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/WWZ.root output/output_feasibility_mumuSS_2017/WWZ.root WWZ VVV
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/ZZZ.root output/output_feasibility_mumuSS_2017/ZZZ.root ZZZ VVV
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/WZZ.root output/output_feasibility_mumuSS_2017/WZZ.root WZZ VVV
hadd -f output/output_feasibility_mumuSS_2017/VVV.root output/output_feasibility_mumuSS_2017/WWW.root output/output_feasibility_mumuSS_2017/WWZ.root output/output_feasibility_mumuSS_2017/WZZ.root output/output_feasibility_mumuSS_2017/ZZZ.root
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/ZZZ.root output/output_feasibility_mumuSS_2017/TTW.root TTW TTV
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/WZZ.root output/output_feasibility_mumuSS_2017/TTZ.root TTZ TTV
hadd -f output/output_feasibility_mumuSS_2017/TTV.root output/output_feasibility_mumuSS_2017/TTW.root output/output_feasibility_mumuSS_2017/TTZ.root
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/WWDPS.root output/output_feasibility_mumuSS_2017/WWDPS.root WWDPS WWDPS

Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/mpmp_el.root output/output_feasibility_mumuSS_2017/mpmp_el.root mpmp_el signal
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/mpmp_sda.root output/output_feasibility_mumuSS_2017/mpmp_sda.root mpmp_sda signal
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/epmp_el.root output/output_feasibility_mumuSS_2017/epmp_el.root epmp_el signal
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/epmp_sda.root output/output_feasibility_mumuSS_2017/epmp_sda.root epmp_sda signal
python3 add_SDunc.py output/output_feasibility_mumuSS_2017 ""
hadd -f output/output_feasibility_mumuSS_2017/signal.root output/output_feasibility_mumuSS_2017/mpmp_el.root output/output_feasibility_mumuSS_2017/mpmp_sda.root output/output_feasibility_mumuSS_2017/epmp_el.root output/output_feasibility_mumuSS_2017/epmp_sda.root output/output_feasibility_mumuSS_2017/softsurvival.root

Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/mpmp_el.root output/output_feasibility_mumuSS_2017/mpmp_el_fid.root mpmp_el signal_fid
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/mpmp_sda.root output/output_feasibility_mumuSS_2017/mpmp_sda_fid.root mpmp_sda signal_fid
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/epmp_el.root output/output_feasibility_mumuSS_2017/epmp_el_fid.root epmp_el signal_fid
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/epmp_sda.root output/output_feasibility_mumuSS_2017/epmp_sda_fid.root epmp_sda signal_fid
python3 add_SDunc.py output/output_feasibility_mumuSS_2017 _fid
hadd -f output/output_feasibility_mumuSS_2017/signal_fid.root output/output_feasibility_mumuSS_2017/mpmp_el_fid.root output/output_feasibility_mumuSS_2017/mpmp_sda_fid.root output/output_feasibility_mumuSS_2017/epmp_el_fid.root output/output_feasibility_mumuSS_2017/epmp_sda_fid.root output/output_feasibility_mumuSS_2017/softsurvival_fid.root

Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/mpmp_el.root output/output_feasibility_mumuSS_2017/mpmp_el_nonfid.root mpmp_el signal_nonfid
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/mpmp_sda.root output/output_feasibility_mumuSS_2017/mpmp_sda_nonfid.root mpmp_sda signal_nonfid
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/epmp_el.root output/output_feasibility_mumuSS_2017/epmp_el_nonfid.root epmp_el signal_nonfid
Feasibility_mumuSS 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2017/epmp_sda.root output/output_feasibility_mumuSS_2017/epmp_sda_nonfid.root epmp_sda signal_nonfid
python3 add_SDunc.py output/output_feasibility_mumuSS_2017 _nonfid
hadd -f output/output_feasibility_mumuSS_2017/signal_nonfid.root output/output_feasibility_mumuSS_2017/mpmp_el_nonfid.root output/output_feasibility_mumuSS_2017/mpmp_sda_nonfid.root output/output_feasibility_mumuSS_2017/epmp_el_nonfid.root output/output_feasibility_mumuSS_2017/epmp_sda_nonfid.root output/output_feasibility_mumuSS_2017/softsurvival_nonfid.root

python3 Create_fake_mumu.py --year=2017 --directory=output/output_feasibility_mumuSS_2017
hadd -f datacards/datacard_feasibility_mumuSS_2017.root output/output_feasibility_mumuSS_2017/nonprompt.root output/output_feasibility_mumuSS_2017/Data.root output/output_feasibility_mumuSS_2017/ZZ4L.root output/output_feasibility_mumuSS_2017/WZ3LNu.root output/output_feasibility_mumuSS_2017/VVV.root output/output_feasibility_mumuSS_2017/TTV.root output/output_feasibility_mumuSS_2017/WWDPS.root output/output_feasibility_mumuSS_2017/signal.root output/output_feasibility_mumuSS_2017/signal_fid.root output/output_feasibility_mumuSS_2017/signal_nonfid.root
python3 Draw_feasibility_mumuSS.py --year="2017"
