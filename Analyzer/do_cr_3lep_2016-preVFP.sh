CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/MuonEG.root output/output_cr_3lep_2016-preVFP/MuonEG.root MuonEG data_obs
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/SingleMuon.root output/output_cr_3lep_2016-preVFP/SingleMuon.root SingleMuon data_obs
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/DoubleMuon.root output/output_cr_3lep_2016-preVFP/DoubleMuon.root DoubleMuon data_obs
hadd -f output/output_cr_3lep_2016-preVFP/Data.root output/output_cr_3lep_2016-preVFP/MuonEG.root output/output_cr_3lep_2016-preVFP/SingleMuon.root output/output_cr_3lep_2016-preVFP/DoubleMuon.root
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/ZZ4L.root output/output_cr_3lep_2016-preVFP/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3lep_2016-preVFP/ZZ4L_tmp.root --output output/output_cr_3lep_2016-preVFP/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2016-preVFP/ZZ4L_tmp.root
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/WZ3LNu.root output/output_cr_3lep_2016-preVFP/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3lep_2016-preVFP/WZ3LNu_tmp.root --output output/output_cr_3lep_2016-preVFP/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2016-preVFP/WZ3LNu_tmp.root
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/TTW.root output/output_cr_3lep_2016-preVFP/TTW.root TTW TTV
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/TTZ.root output/output_cr_3lep_2016-preVFP/TTZ.root TTZ TTV
hadd -f output/output_cr_3lep_2016-preVFP/TTV.root output/output_cr_3lep_2016-preVFP/TTW.root output/output_cr_3lep_2016-preVFP/TTZ.root
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/WWW.root output/output_cr_3lep_2016-preVFP/WWW.root WWW VVV
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/WWZ.root output/output_cr_3lep_2016-preVFP/WWZ.root WWZ VVV
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/WZZ.root output/output_cr_3lep_2016-preVFP/WZZ.root WZZ VVV
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/ZZZ.root output/output_cr_3lep_2016-preVFP/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3lep_2016-preVFP/VVV.root output/output_cr_3lep_2016-preVFP/WWW.root output/output_cr_3lep_2016-preVFP/WWZ.root output/output_cr_3lep_2016-preVFP/WZZ.root output/output_cr_3lep_2016-preVFP/ZZZ.root
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/ZG.root output/output_cr_3lep_2016-preVFP/ZG.root ZG VG
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/TTG.root output/output_cr_3lep_2016-preVFP/TTG.root TTG VG
CR_3lep 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2016-preVFP/WWG.root output/output_cr_3lep_2016-preVFP/WWG.root WWG VG
hadd -f output/output_cr_3lep_2016-preVFP/XG_tmp.root output/output_cr_3lep_2016-preVFP/ZG.root output/output_cr_3lep_2016-preVFP/TTG.root output/output_cr_3lep_2016-preVFP/WWG.root
python3 add_thunc.py --input output/output_cr_3lep_2016-preVFP/XG_tmp.root --output output/output_cr_3lep_2016-preVFP/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_cr_3lep_2016-preVFP/XG_tmp.root
python3 Create_fake_cr3lep.py --year=2016-preVFP --directory=output/output_cr_3lep_2016-preVFP
hadd -f datacards/datacard_cr_3lep_2016-preVFP.root output/output_cr_3lep_2016-preVFP/nonprompt.root output/output_cr_3lep_2016-preVFP/Data.root output/output_cr_3lep_2016-preVFP/ZZ4L.root output/output_cr_3lep_2016-preVFP/WZ3LNu.root output/output_cr_3lep_2016-preVFP/XG.root output/output_cr_3lep_2016-preVFP/TTV.root output/output_cr_3lep_2016-preVFP/VVV.root #output/output_cr_3lep_2016-preVFP/signal_ptl8.root
python3 Draw_cr3lep.py --year=2016-preVFP
