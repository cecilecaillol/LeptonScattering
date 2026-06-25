Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/MuonEG.root output/output_feasibility_3lep_2016-postVFP/MuonEG.root MuonEG data_obs
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/SingleMuon.root output/output_feasibility_3lep_2016-postVFP/SingleMuon.root SingleMuon data_obs
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/DoubleMuon.root output/output_feasibility_3lep_2016-postVFP/DoubleMuon.root DoubleMuon data_obs
hadd -f output/output_feasibility_3lep_2016-postVFP/Data.root output/output_feasibility_3lep_2016-postVFP/MuonEG.root output/output_feasibility_3lep_2016-postVFP/SingleMuon.root output/output_feasibility_3lep_2016-postVFP/DoubleMuon.root
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/ZZ4L.root output/output_feasibility_3lep_2016-postVFP/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_feasibility_3lep_2016-postVFP/ZZ4L_tmp.root --output output/output_feasibility_3lep_2016-postVFP/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_3lep_2016-postVFP/ZZ4L_tmp.root
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/WZ3LNu.root output/output_feasibility_3lep_2016-postVFP/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_feasibility_3lep_2016-postVFP/WZ3LNu_tmp.root --output output/output_feasibility_3lep_2016-postVFP/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_feasibility_3lep_2016-postVFP/WZ3LNu_tmp.root
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/TTW.root output/output_feasibility_3lep_2016-postVFP/TTW.root TTW TTV
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/TTZ.root output/output_feasibility_3lep_2016-postVFP/TTZ.root TTZ TTV
hadd -f output/output_feasibility_3lep_2016-postVFP/TTV.root output/output_feasibility_3lep_2016-postVFP/TTW.root output/output_feasibility_3lep_2016-postVFP/TTZ.root
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/WWZ.root output/output_feasibility_3lep_2016-postVFP/WWZ.root WWZ VVV
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/WZZ.root output/output_feasibility_3lep_2016-postVFP/WZZ.root WZZ VVV
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/ZZZ.root output/output_feasibility_3lep_2016-postVFP/ZZZ.root ZZZ VVV
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/WWW.root output/output_feasibility_3lep_2016-postVFP/WWW.root WWW VVV
hadd -f output/output_feasibility_3lep_2016-postVFP/VVV.root output/output_feasibility_3lep_2016-postVFP/WWW.root output/output_feasibility_3lep_2016-postVFP/WWZ.root output/output_feasibility_3lep_2016-postVFP/WZZ.root output/output_feasibility_3lep_2016-postVFP/ZZZ.root
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/ZG.root output/output_feasibility_3lep_2016-postVFP/ZG.root ZG VG
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/TTG.root output/output_feasibility_3lep_2016-postVFP/TTG.root TTG VG
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/WWG.root output/output_feasibility_3lep_2016-postVFP/WWG.root WWG VG
hadd -f output/output_feasibility_3lep_2016-postVFP/XG_tmp.root output/output_feasibility_3lep_2016-postVFP/ZG.root output/output_feasibility_3lep_2016-postVFP/TTG.root output/output_feasibility_3lep_2016-postVFP/WWG.root
python3 add_thunc.py --input output/output_feasibility_3lep_2016-postVFP/XG_tmp.root --output output/output_feasibility_3lep_2016-postVFP/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_feasibility_3lep_2016-postVFP/XG_tmp.root
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/mpmp_el.root output/output_feasibility_3lep_2016-postVFP/mpmp_el.root mpmp_el signal
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/mpmp_sda.root output/output_feasibility_3lep_2016-postVFP/mpmp_sda.root mpmp_sda signal
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/epmp_el.root output/output_feasibility_3lep_2016-postVFP/epmp_el.root epmp_el signal
Feasibility_3lep 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-postVFP/epmp_sda.root output/output_feasibility_3lep_2016-postVFP/epmp_sda.root epmp_sda signal
hadd -f output/output_feasibility_3lep_2016-postVFP/signal.root output/output_feasibility_3lep_2016-postVFP/mpmp_el.root output/output_feasibility_3lep_2016-postVFP/mpmp_sda.root output/output_feasibility_3lep_2016-postVFP/epmp_el.root output/output_feasibility_3lep_2016-postVFP/epmp_sda.root
python3 Create_fake_3lep.py --year=2016-postVFP --directory=output/output_feasibility_3lep_2016-postVFP
hadd -f datacards/datacard_feasibility_3lep_2016-postVFP.root output/output_feasibility_3lep_2016-postVFP/nonprompt.root output/output_feasibility_3lep_2016-postVFP/Data.root output/output_feasibility_3lep_2016-postVFP/ZZ4L.root output/output_feasibility_3lep_2016-postVFP/WZ3LNu.root output/output_feasibility_3lep_2016-postVFP/XG.root output/output_feasibility_3lep_2016-postVFP/TTV.root output/output_feasibility_3lep_2016-postVFP/VVV.root output/output_feasibility_3lep_2016-postVFP/signal.root
python3 Draw_feasibility_3lep.py --year=2016-postVFP
