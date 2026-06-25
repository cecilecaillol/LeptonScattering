Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/SingleMuon.root output/output_feasibility_mumuSS_2016-postVFP/SingleMuon.root SingleMuon data_obs
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/DoubleMuon.root output/output_feasibility_mumuSS_2016-postVFP/DoubleMuon.root DoubleMuon data_obs
hadd -f output/output_feasibility_mumuSS_2016-postVFP/Data.root output/output_feasibility_mumuSS_2016-postVFP/DoubleMuon.root output/output_feasibility_mumuSS_2016-postVFP/SingleMuon.root 
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/ZZ4L.root output/output_feasibility_mumuSS_2016-postVFP/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_mumuSS_2016-postVFP/ZZ4L_tmp.root --output output/output_feasibility_mumuSS_2016-postVFP/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2016-postVFP/ZZ4L_tmp.root
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/WZ3LNu.root output/output_feasibility_mumuSS_2016-postVFP/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_mumuSS_2016-postVFP/WZ3LNu_tmp.root --output output/output_feasibility_mumuSS_2016-postVFP/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2016-postVFP/WZ3LNu_tmp.root
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/WWW.root output/output_feasibility_mumuSS_2016-postVFP/WWW.root WWW VVV
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/WWZ.root output/output_feasibility_mumuSS_2016-postVFP/WWZ.root WWZ VVV
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/ZZZ.root output/output_feasibility_mumuSS_2016-postVFP/ZZZ.root ZZZ VVV
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/WZZ.root output/output_feasibility_mumuSS_2016-postVFP/WZZ.root WZZ VVV
hadd -f output/output_feasibility_mumuSS_2016-postVFP/VVV.root output/output_feasibility_mumuSS_2016-postVFP/WWW.root output/output_feasibility_mumuSS_2016-postVFP/WWZ.root output/output_feasibility_mumuSS_2016-postVFP/WZZ.root output/output_feasibility_mumuSS_2016-postVFP/ZZZ.root
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/ZZZ.root output/output_feasibility_mumuSS_2016-postVFP/TTW.root TTW TTV
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/WZZ.root output/output_feasibility_mumuSS_2016-postVFP/TTZ.root TTZ TTV
hadd -f output/output_feasibility_mumuSS_2016-postVFP/TTV.root output/output_feasibility_mumuSS_2016-postVFP/TTW.root output/output_feasibility_mumuSS_2016-postVFP/TTZ.root
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/WWDPS.root output/output_feasibility_mumuSS_2016-postVFP/WWDPS.root WWDPS WWDPS

Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/mpmp_el.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_el.root mpmp_el signal
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/mpmp_sda.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_sda.root mpmp_sda signal
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/epmp_el.root output/output_feasibility_mumuSS_2016-postVFP/epmp_el.root epmp_el signal
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/epmp_sda.root output/output_feasibility_mumuSS_2016-postVFP/epmp_sda.root epmp_sda signal
python3 add_SDunc.py output/output_feasibility_mumuSS_2016-postVFP ""
hadd -f output/output_feasibility_mumuSS_2016-postVFP/signal.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_el.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_sda.root output/output_feasibility_mumuSS_2016-postVFP/epmp_el.root output/output_feasibility_mumuSS_2016-postVFP/epmp_sda.root output/output_feasibility_mumuSS_2016-postVFP/softsurvival.root

Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/mpmp_el.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_el_fid.root mpmp_el signal_fid
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/mpmp_sda.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_sda_fid.root mpmp_sda signal_fid
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/epmp_el.root output/output_feasibility_mumuSS_2016-postVFP/epmp_el_fid.root epmp_el signal_fid
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/epmp_sda.root output/output_feasibility_mumuSS_2016-postVFP/epmp_sda_fid.root epmp_sda signal_fid
python3 add_SDunc.py output/output_feasibility_mumuSS_2016-postVFP _fid
hadd -f output/output_feasibility_mumuSS_2016-postVFP/signal_fid.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_el_fid.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_sda_fid.root output/output_feasibility_mumuSS_2016-postVFP/epmp_el_fid.root output/output_feasibility_mumuSS_2016-postVFP/epmp_sda_fid.root output/output_feasibility_mumuSS_2016-postVFP/softsurvival_fid.root

Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/mpmp_el.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_el_nonfid.root mpmp_el signal_nonfid
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/mpmp_sda.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_sda_nonfid.root mpmp_sda signal_nonfid
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/epmp_el.root output/output_feasibility_mumuSS_2016-postVFP/epmp_el_nonfid.root epmp_el signal_nonfid
Feasibility_mumuSS 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/epmp_sda.root output/output_feasibility_mumuSS_2016-postVFP/epmp_sda_nonfid.root epmp_sda signal_nonfid
python3 add_SDunc.py output/output_feasibility_mumuSS_2016-postVFP _nonfid
hadd -f output/output_feasibility_mumuSS_2016-postVFP/signal_nonfid.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_el_nonfid.root output/output_feasibility_mumuSS_2016-postVFP/mpmp_sda_nonfid.root output/output_feasibility_mumuSS_2016-postVFP/epmp_el_nonfid.root output/output_feasibility_mumuSS_2016-postVFP/epmp_sda_nonfid.root output/output_feasibility_mumuSS_2016-postVFP/softsurvival_nonfid.root

python3 Create_fake_mumu.py --year=2016-postVFP --directory=output/output_feasibility_mumuSS_2016-postVFP
hadd -f datacards/datacard_feasibility_mumuSS_2016-postVFP.root output/output_feasibility_mumuSS_2016-postVFP/nonprompt.root output/output_feasibility_mumuSS_2016-postVFP/Data.root output/output_feasibility_mumuSS_2016-postVFP/ZZ4L.root output/output_feasibility_mumuSS_2016-postVFP/WZ3LNu.root output/output_feasibility_mumuSS_2016-postVFP/VVV.root output/output_feasibility_mumuSS_2016-postVFP/TTV.root output/output_feasibility_mumuSS_2016-postVFP/WWDPS.root output/output_feasibility_mumuSS_2016-postVFP/signal.root output/output_feasibility_mumuSS_2016-postVFP/signal_fid.root output/output_feasibility_mumuSS_2016-postVFP/signal_nonfid.root
python3 Draw_feasibility_mumuSS.py --year="2016-postVFP"
