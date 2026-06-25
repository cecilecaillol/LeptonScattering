Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2025/Muon.root output/output_feasibility_mumuSS_2025/Muon.root Muon data_obs
hadd -f output/output_feasibility_mumuSS_2025/Data.root output/output_feasibility_mumuSS_2025/Muon.root
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/ZZ4L.root output/output_feasibility_mumuSS_2025/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_mumuSS_2025/ZZ4L_tmp.root --output output/output_feasibility_mumuSS_2025/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2025/ZZ4L_tmp.root
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/WZ3LNu.root output/output_feasibility_mumuSS_2025/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_mumuSS_2025/WZ3LNu_tmp.root --output output/output_feasibility_mumuSS_2025/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_mumuSS_2025/WZ3LNu_tmp.root
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/TTW.root output/output_feasibility_mumuSS_2025/TTW.root TTW TTV
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/TTZlow.root output/output_feasibility_mumuSS_2025/TTZlow.root TTZlow TTV
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/TTZhigh.root output/output_feasibility_mumuSS_2025/TTZhigh.root TTZhigh TTV
hadd -f output/output_feasibility_mumuSS_2025/TTV.root output/output_feasibility_mumuSS_2025/TTW.root output/output_feasibility_mumuSS_2025/TTZlow.root output/output_feasibility_mumuSS_2025/TTZhigh.root
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/WWW.root output/output_feasibility_mumuSS_2025/WWW.root WWW VVV
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/WWZ.root output/output_feasibility_mumuSS_2025/WWZ.root WWZ VVV
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/WZZ.root output/output_feasibility_mumuSS_2025/WZZ.root WZZ VVV
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/ZZZ.root output/output_feasibility_mumuSS_2025/ZZZ.root ZZZ VVV
hadd -f output/output_feasibility_mumuSS_2025/VVV.root output/output_feasibility_mumuSS_2025/WWW.root output/output_feasibility_mumuSS_2025/WWZ.root output/output_feasibility_mumuSS_2025/WZZ.root output/output_feasibility_mumuSS_2025/ZZZ.root
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/WWDPS.root output/output_feasibility_mumuSS_2025/WWDPS.root WWDPS WWDPS

Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/mpmp_el.root output/output_feasibility_mumuSS_2025/mpmp_el.root mpmp_el signal
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/mpmp_sda.root output/output_feasibility_mumuSS_2025/mpmp_sda.root mpmp_sda signal
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/epmp_el.root output/output_feasibility_mumuSS_2025/epmp_el.root epmp_el signal
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/epmp_sda.root output/output_feasibility_mumuSS_2025/epmp_sda.root epmp_sda signal
python3 add_SDunc.py output/output_feasibility_mumuSS_2025 ""
hadd -f output/output_feasibility_mumuSS_2025/signal.root output/output_feasibility_mumuSS_2025/mpmp_el.root output/output_feasibility_mumuSS_2025/mpmp_sda.root output/output_feasibility_mumuSS_2025/epmp_el.root output/output_feasibility_mumuSS_2025/epmp_sda.root output/output_feasibility_mumuSS_2025/softsurvival.root

Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/mpmp_el.root output/output_feasibility_mumuSS_2025/mpmp_el_fid.root mpmp_el signal_fid
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/mpmp_sda.root output/output_feasibility_mumuSS_2025/mpmp_sda_fid.root mpmp_sda signal_fid
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/epmp_el.root output/output_feasibility_mumuSS_2025/epmp_el_fid.root epmp_el signal_fid
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/epmp_sda.root output/output_feasibility_mumuSS_2025/epmp_sda_fid.root epmp_sda signal_fid
python3 add_SDunc.py output/output_feasibility_mumuSS_2025 _fid
hadd -f output/output_feasibility_mumuSS_2025/signal_fid.root output/output_feasibility_mumuSS_2025/mpmp_el_fid.root output/output_feasibility_mumuSS_2025/mpmp_sda_fid.root output/output_feasibility_mumuSS_2025/epmp_el_fid.root output/output_feasibility_mumuSS_2025/epmp_sda_fid.root output/output_feasibility_mumuSS_2025/softsurvival_fid.root

Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/mpmp_el.root output/output_feasibility_mumuSS_2025/mpmp_el_nonfid.root mpmp_el signal_nonfid
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/mpmp_sda.root output/output_feasibility_mumuSS_2025/mpmp_sda_nonfid.root mpmp_sda signal_nonfid
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/epmp_el.root output/output_feasibility_mumuSS_2025/epmp_el_nonfid.root epmp_el signal_nonfid
Feasibility_mumuSS 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/epmp_sda.root output/output_feasibility_mumuSS_2025/epmp_sda_nonfid.root epmp_sda signal_nonfid
python3 add_SDunc.py output/output_feasibility_mumuSS_2025 _nonfid
hadd -f output/output_feasibility_mumuSS_2025/signal_nonfid.root output/output_feasibility_mumuSS_2025/mpmp_el_nonfid.root output/output_feasibility_mumuSS_2025/mpmp_sda_nonfid.root output/output_feasibility_mumuSS_2025/epmp_el_nonfid.root output/output_feasibility_mumuSS_2025/epmp_sda_nonfid.root output/output_feasibility_mumuSS_2025/softsurvival_nonfid.root

python3 Create_fake_mumu.py --year=2025 --directory=output/output_feasibility_mumuSS_2025
hadd -f datacards/datacard_feasibility_mumuSS_2025.root output/output_feasibility_mumuSS_2025/nonprompt.root output/output_feasibility_mumuSS_2025/Data.root output/output_feasibility_mumuSS_2025/ZZ4L.root output/output_feasibility_mumuSS_2025/WZ3LNu.root output/output_feasibility_mumuSS_2025/VVV.root output/output_feasibility_mumuSS_2025/TTV.root output/output_feasibility_mumuSS_2025/WWDPS.root output/output_feasibility_mumuSS_2025/signal.root output/output_feasibility_mumuSS_2025/signal_fid.root output/output_feasibility_mumuSS_2025/signal_nonfid.root
python3 Draw_feasibility_mumuSS.py --year=2025
