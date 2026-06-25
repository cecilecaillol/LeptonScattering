Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/MuonEG.root output/output_feasibility_3lep_2016-preVFP/MuonEG.root MuonEG data_obs
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/SingleMuon.root output/output_feasibility_3lep_2016-preVFP/SingleMuon.root SingleMuon data_obs
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/DoubleMuon.root output/output_feasibility_3lep_2016-preVFP/DoubleMuon.root DoubleMuon data_obs
hadd -f output/output_feasibility_3lep_2016-preVFP/Data.root output/output_feasibility_3lep_2016-preVFP/MuonEG.root output/output_feasibility_3lep_2016-preVFP/SingleMuon.root output/output_feasibility_3lep_2016-preVFP/DoubleMuon.root
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/ZZ4L.root output/output_feasibility_3lep_2016-preVFP/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_3lep_2016-preVFP/ZZ4L_tmp.root --output output/output_feasibility_3lep_2016-preVFP/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_3lep_2016-preVFP/ZZ4L_tmp.root
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/WZ3LNu.root output/output_feasibility_3lep_2016-preVFP/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_3lep_2016-preVFP/WZ3LNu_tmp.root --output output/output_feasibility_3lep_2016-preVFP/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_3lep_2016-preVFP/WZ3LNu_tmp.root
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/TTW.root output/output_feasibility_3lep_2016-preVFP/TTW.root TTW TTV
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/TTZ.root output/output_feasibility_3lep_2016-preVFP/TTZ.root TTZ TTV
hadd -f output/output_feasibility_3lep_2016-preVFP/TTV.root output/output_feasibility_3lep_2016-preVFP/TTW.root output/output_feasibility_3lep_2016-preVFP/TTZ.root
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/WWZ.root output/output_feasibility_3lep_2016-preVFP/WWZ.root WWZ VVV
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/WZZ.root output/output_feasibility_3lep_2016-preVFP/WZZ.root WZZ VVV
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/ZZZ.root output/output_feasibility_3lep_2016-preVFP/ZZZ.root ZZZ VVV
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/WWW.root output/output_feasibility_3lep_2016-preVFP/WWW.root WWW VVV
hadd -f output/output_feasibility_3lep_2016-preVFP/VVV.root output/output_feasibility_3lep_2016-preVFP/WWW.root output/output_feasibility_3lep_2016-preVFP/WWZ.root output/output_feasibility_3lep_2016-preVFP/WZZ.root output/output_feasibility_3lep_2016-preVFP/ZZZ.root
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/ZG.root output/output_feasibility_3lep_2016-preVFP/ZG.root ZG VG
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/TTG.root output/output_feasibility_3lep_2016-preVFP/TTG.root TTG VG
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/WWG.root output/output_feasibility_3lep_2016-preVFP/WWG.root WWG VG
hadd -f output/output_feasibility_3lep_2016-preVFP/XG_tmp.root output/output_feasibility_3lep_2016-preVFP/ZG.root output/output_feasibility_3lep_2016-preVFP/TTG.root output/output_feasibility_3lep_2016-preVFP/WWG.root
python3 add_thunc.py --input output/output_feasibility_3lep_2016-preVFP/XG_tmp.root --output output/output_feasibility_3lep_2016-preVFP/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_feasibility_3lep_2016-preVFP/XG_tmp.root
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/mpmp_el.root output/output_feasibility_3lep_2016-preVFP/mpmp_el.root mpmp_el signal
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/mpmp_sda.root output/output_feasibility_3lep_2016-preVFP/mpmp_sda.root mpmp_sda signal
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/epmp_el.root output/output_feasibility_3lep_2016-preVFP/epmp_el.root epmp_el signal
Feasibility_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/epmp_sda.root output/output_feasibility_3lep_2016-preVFP/epmp_sda.root epmp_sda signal
hadd -f output/output_feasibility_3lep_2016-preVFP/signal.root output/output_feasibility_3lep_2016-preVFP/mpmp_el.root output/output_feasibility_3lep_2016-preVFP/mpmp_sda.root output/output_feasibility_3lep_2016-preVFP/epmp_el.root output/output_feasibility_3lep_2016-preVFP/epmp_sda.root
python3 Create_fake_3lep.py --year=2016-preVFP --directory=output/output_feasibility_3lep_2016-preVFP
hadd -f datacards/datacard_feasibility_3lep_2016-preVFP.root output/output_feasibility_3lep_2016-preVFP/nonprompt.root output/output_feasibility_3lep_2016-preVFP/Data.root output/output_feasibility_3lep_2016-preVFP/ZZ4L.root output/output_feasibility_3lep_2016-preVFP/WZ3LNu.root output/output_feasibility_3lep_2016-preVFP/XG.root output/output_feasibility_3lep_2016-preVFP/TTV.root output/output_feasibility_3lep_2016-preVFP/VVV.root output/output_feasibility_3lep_2016-preVFP/signal.root
python3 Draw_feasibility_3lep.py --year=2016-preVFP
