#CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/DoubleMuon.root output/output_cr_3mu_2016-postVFP/DoubleMuon.root DoubleMuon data_obs
CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/SingleMuon.root output/output_cr_3mu_2016-postVFP/SingleMuon.root SingleMuon data_obs
hadd -f output/output_cr_3mu_2016-postVFP/Data.root output/output_cr_3mu_2016-postVFP/SingleMuon.root #output/output_cr_3mu_2016-postVFP/DoubleMuon.root
CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/ZZ4L.root output/output_cr_3mu_2016-postVFP/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3mu_2016-postVFP/ZZ4L_tmp.root --output output/output_cr_3mu_2016-postVFP/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3mu_2016-postVFP/ZZ4L_tmp.root
CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/WZ3LNu.root output/output_cr_3mu_2016-postVFP/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3mu_2016-postVFP/WZ3LNu_tmp.root --output output/output_cr_3mu_2016-postVFP/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3mu_2016-postVFP/WZ3LNu_tmp.root
CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/WWW.root output/output_cr_3mu_2016-postVFP/WWW.root WWW VVV
CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/WWZ.root output/output_cr_3mu_2016-postVFP/WWZ.root WWZ VVV
CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/WZZ.root output/output_cr_3mu_2016-postVFP/WZZ.root WZZ VVV
CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/ZZZ.root output/output_cr_3mu_2016-postVFP/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3mu_2016-postVFP/VVV.root output/output_cr_3mu_2016-postVFP/WWW.root output/output_cr_3mu_2016-postVFP/WWZ.root output/output_cr_3mu_2016-postVFP/WZZ.root output/output_cr_3mu_2016-postVFP/ZZZ.root
CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/TTW.root output/output_cr_3mu_2016-postVFP/TTW.root TTW TTV
CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/TTZ.root output/output_cr_3mu_2016-postVFP/TTZ.root TTZ TTV
hadd -f output/output_cr_3mu_2016-postVFP/TTV.root output/output_cr_3mu_2016-postVFP/TTW.root output/output_cr_3mu_2016-postVFP/TTZ.root
#CR_3mu 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2016-postVFP/signal_ptl8.root output/output_cr_3mu_2016-postVFP/signal_ptl8.root llscat_ptl8 llscat
python3 Create_fake_cr3mu.py --year=2016-postVFP --directory=output/output_cr_3mu_2016-postVFP
hadd -f datacards/datacard_cr_3mu_2016-postVFP.root output/output_cr_3mu_2016-postVFP/nonprompt.root output/output_cr_3mu_2016-postVFP/Data.root output/output_cr_3mu_2016-postVFP/ZZ4L.root output/output_cr_3mu_2016-postVFP/WZ3LNu.root output/output_cr_3mu_2016-postVFP/VVV.root output/output_cr_3mu_2016-postVFP/TTV.root #output/output_cr_3mu_2016-postVFP/signal_ptl8.root
python3 Draw_cr_3mu.py --year=2016-postVFP
