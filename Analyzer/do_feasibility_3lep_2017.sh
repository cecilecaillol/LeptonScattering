Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/MuonEG.root output/output_feasibility_3lep_2017/MuonEG.root MuonEG data_obs
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/SingleMuon.root output/output_feasibility_3lep_2017/SingleMuon.root SingleMuon data_obs
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/DoubleMuon.root output/output_feasibility_3lep_2017/DoubleMuon.root DoubleMuon data_obs
hadd -f output/output_feasibility_3lep_2017/Data.root output/output_feasibility_3lep_2017/MuonEG.root output/output_feasibility_3lep_2017/SingleMuon.root output/output_feasibility_3lep_2017/DoubleMuon.root
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/ZZ4L.root output/output_feasibility_3lep_2017/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_3lep_2017/ZZ4L_tmp.root --output output/output_feasibility_3lep_2017/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_3lep_2017/ZZ4L_tmp.root
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/WZ3LNu.root output/output_feasibility_3lep_2017/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_3lep_2017/WZ3LNu_tmp.root --output output/output_feasibility_3lep_2017/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_3lep_2017/WZ3LNu_tmp.root
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/TTW.root output/output_feasibility_3lep_2017/TTW.root TTW TTV
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/TTZ.root output/output_feasibility_3lep_2017/TTZ.root TTZ TTV
hadd -f output/output_feasibility_3lep_2017/TTV.root output/output_feasibility_3lep_2017/TTW.root output/output_feasibility_3lep_2017/TTZ.root
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/WWZ.root output/output_feasibility_3lep_2017/WWZ.root WWZ VVV
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/WZZ.root output/output_feasibility_3lep_2017/WZZ.root WZZ VVV
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/ZZZ.root output/output_feasibility_3lep_2017/ZZZ.root ZZZ VVV
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/WWW.root output/output_feasibility_3lep_2017/WWW.root WWW VVV
hadd -f output/output_feasibility_3lep_2017/VVV.root output/output_feasibility_3lep_2017/WWW.root output/output_feasibility_3lep_2017/WWZ.root output/output_feasibility_3lep_2017/WZZ.root output/output_feasibility_3lep_2017/ZZZ.root
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/ZG.root output/output_feasibility_3lep_2017/ZG.root ZG VG
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/TTG.root output/output_feasibility_3lep_2017/TTG.root TTG VG
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/WWG.root output/output_feasibility_3lep_2017/WWG.root WWG VG
hadd -f output/output_feasibility_3lep_2017/XG_tmp.root output/output_feasibility_3lep_2017/ZG.root output/output_feasibility_3lep_2017/TTG.root output/output_feasibility_3lep_2017/WWG.root
python3 add_thunc.py --input output/output_feasibility_3lep_2017/XG_tmp.root --output output/output_feasibility_3lep_2017/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_feasibility_3lep_2017/XG_tmp.root
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/mpmp_el.root output/output_feasibility_3lep_2017/mpmp_el.root mpmp_el signal
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/mpmp_sda.root output/output_feasibility_3lep_2017/mpmp_sda.root mpmp_sda signal
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/epmp_el.root output/output_feasibility_3lep_2017/epmp_el.root epmp_el signal
Feasibility_3lep 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2017/epmp_sda.root output/output_feasibility_3lep_2017/epmp_sda.root epmp_sda signal
hadd -f output/output_feasibility_3lep_2017/signal.root output/output_feasibility_3lep_2017/mpmp_el.root output/output_feasibility_3lep_2017/mpmp_sda.root output/output_feasibility_3lep_2017/epmp_el.root output/output_feasibility_3lep_2017/epmp_sda.root
python3 Create_fake_3lep.py --year=2017 --directory=output/output_feasibility_3lep_2017
hadd -f datacards/datacard_feasibility_3lep_2017.root output/output_feasibility_3lep_2017/nonprompt.root output/output_feasibility_3lep_2017/Data.root output/output_feasibility_3lep_2017/ZZ4L.root output/output_feasibility_3lep_2017/WZ3LNu.root output/output_feasibility_3lep_2017/XG.root output/output_feasibility_3lep_2017/TTV.root output/output_feasibility_3lep_2017/VVV.root output/output_feasibility_3lep_2017/signal.root
python3 Draw_feasibility_3lep.py --year=2017
