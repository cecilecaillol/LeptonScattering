scram b -j 8
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/MuonEG.root output/output_cr_3lep_2018/MuonEG.root MuonEG data_obs
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/SingleMuon.root output/output_cr_3lep_2018/SingleMuon.root SingleMuon data_obs
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/DoubleMuon.root output/output_cr_3lep_2018/DoubleMuon.root DoubleMuon data_obs
hadd -f output/output_cr_3lep_2018/Data.root output/output_cr_3lep_2018/MuonEG.root output/output_cr_3lep_2018/SingleMuon.root output/output_cr_3lep_2018/DoubleMuon.root
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/ZZ4L.root output/output_cr_3lep_2018/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3lep_2018/ZZ4L_tmp.root --output output/output_cr_3lep_2018/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2018/ZZ4L_tmp.root
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WZ3LNu.root output/output_cr_3lep_2018/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3lep_2018/WZ3LNu_tmp.root --output output/output_cr_3lep_2018/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3lep_2018/WZ3LNu_tmp.root
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/TTW.root output/output_cr_3lep_2018/TTW.root TTW TTV
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/TTZ.root output/output_cr_3lep_2018/TTZ.root TTZ TTV
hadd -f output/output_cr_3lep_2018/TTV.root output/output_cr_3lep_2018/TTW.root output/output_cr_3lep_2018/TTZ.root
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WWW.root output/output_cr_3lep_2018/WWW.root WWW VVV
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WWZ.root output/output_cr_3lep_2018/WWZ.root WWZ VVV
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WZZ.root output/output_cr_3lep_2018/WZZ.root WZZ VVV
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/ZZZ.root output/output_cr_3lep_2018/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3lep_2018/VVV.root output/output_cr_3lep_2018/WWW.root output/output_cr_3lep_2018/WWZ.root output/output_cr_3lep_2018/WZZ.root output/output_cr_3lep_2018/ZZZ.root
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/ZG.root output/output_cr_3lep_2018/ZG.root ZG VG
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/TTG.root output/output_cr_3lep_2018/TTG.root TTG VG
CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/WWG.root output/output_cr_3lep_2018/WWG.root WWG VG
hadd -f output/output_cr_3lep_2018/XG_tmp.root output/output_cr_3lep_2018/ZG.root output/output_cr_3lep_2018/TTG.root output/output_cr_3lep_2018/WWG.root
python3 add_thunc.py --input output/output_cr_3lep_2018/XG_tmp.root --output output/output_cr_3lep_2018/XG.root --nominal VG --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qqbar --scale-name QCDscale_Vgamma
rm output/output_cr_3lep_2018/XG_tmp.root
#CR_3lep 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSEM2018/signal_ptl8.root output/output_cr_3lep_2018/signal_ptl8.root llscat_ptl8 llscat
python3 Create_fake_cr3lep.py --year=2018 --directory=output/output_cr_3lep_2018
hadd -f datacards/datacard_cr_3lep_2018.root output/output_cr_3lep_2018/nonprompt.root output/output_cr_3lep_2018/Data.root output/output_cr_3lep_2018/ZZ4L.root output/output_cr_3lep_2018/WZ3LNu.root output/output_cr_3lep_2018/XG.root output/output_cr_3lep_2018/TTV.root output/output_cr_3lep_2018/VVV.root #output/output_cr_3lep_2018/signal_ptl8.root
python3 Draw_cr3lep.py --year=2018
