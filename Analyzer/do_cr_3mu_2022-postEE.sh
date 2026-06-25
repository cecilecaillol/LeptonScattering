CR_3mu 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/Muon.root output/output_cr_3mu_2022-postEE/Muon.root Muon data_obs
hadd -f output/output_cr_3mu_2022-postEE/Data.root output/output_cr_3mu_2022-postEE/Muon.root
CR_3mu 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/ZZ4L.root output/output_cr_3mu_2022-postEE/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3mu_2022-postEE/ZZ4L_tmp.root --output output/output_cr_3mu_2022-postEE/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3mu_2022-postEE/ZZ4L_tmp.root
CR_3mu 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/WZ3LNu.root output/output_cr_3mu_2022-postEE/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3mu_2022-postEE/WZ3LNu_tmp.root --output output/output_cr_3mu_2022-postEE/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3mu_2022-postEE/WZ3LNu_tmp.root
CR_3mu 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/WWW.root output/output_cr_3mu_2022-postEE/WWW.root WWW VVV
CR_3mu 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/WWZ.root output/output_cr_3mu_2022-postEE/WWZ.root WWZ VVV
CR_3mu 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/WZZ.root output/output_cr_3mu_2022-postEE/WZZ.root WZZ VVV
CR_3mu 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/ZZZ.root output/output_cr_3mu_2022-postEE/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3mu_2022-postEE/VVV.root output/output_cr_3mu_2022-postEE/WWW.root output/output_cr_3mu_2022-postEE/WWZ.root output/output_cr_3mu_2022-postEE/WZZ.root output/output_cr_3mu_2022-postEE/ZZZ.root
CR_3mu 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/TTW.root output/output_cr_3mu_2022-postEE/TTW.root TTW TTV
CR_3mu 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/TTZhigh.root output/output_cr_3mu_2022-postEE/TTZhigh.root TTZhigh TTV
CR_3mu 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2022-postEE/TTZlow.root output/output_cr_3mu_2022-postEE/TTZlow.root TTZlow TTV
hadd -f output/output_cr_3mu_2022-postEE/TTV.root output/output_cr_3mu_2022-postEE/TTW.root output/output_cr_3mu_2022-postEE/TTZhigh.root output/output_cr_3mu_2022-postEE/TTZlow.root
python3 Create_fake_cr3mu.py --year=2022-postEE --directory=output/output_cr_3mu_2022-postEE
hadd -f datacards/datacard_cr_3mu_2022-postEE.root output/output_cr_3mu_2022-postEE/nonprompt.root output/output_cr_3mu_2022-postEE/Data.root output/output_cr_3mu_2022-postEE/ZZ4L.root output/output_cr_3mu_2022-postEE/WZ3LNu.root output/output_cr_3mu_2022-postEE/VVV.root output/output_cr_3mu_2022-postEE/TTV.root
python3 Draw_cr_3mu.py --year=2022-postEE
