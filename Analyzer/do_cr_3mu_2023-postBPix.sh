CR_3mu 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/Muon.root output/output_cr_3mu_2023-postBPix/Muon.root Muon data_obs
hadd -f output/output_cr_3mu_2023-postBPix/Data.root output/output_cr_3mu_2023-postBPix/Muon.root
CR_3mu 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/ZZ4L.root output/output_cr_3mu_2023-postBPix/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3mu_2023-postBPix/ZZ4L_tmp.root --output output/output_cr_3mu_2023-postBPix/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3mu_2023-postBPix/ZZ4L_tmp.root
CR_3mu 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/WZ3LNu.root output/output_cr_3mu_2023-postBPix/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3mu_2023-postBPix/WZ3LNu_tmp.root --output output/output_cr_3mu_2023-postBPix/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3mu_2023-postBPix/WZ3LNu_tmp.root
CR_3mu 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/WWW.root output/output_cr_3mu_2023-postBPix/WWW.root WWW VVV
CR_3mu 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/WWZ.root output/output_cr_3mu_2023-postBPix/WWZ.root WWZ VVV
CR_3mu 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/WZZ.root output/output_cr_3mu_2023-postBPix/WZZ.root WZZ VVV
CR_3mu 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/ZZZ.root output/output_cr_3mu_2023-postBPix/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3mu_2023-postBPix/VVV.root output/output_cr_3mu_2023-postBPix/WWW.root output/output_cr_3mu_2023-postBPix/WWZ.root output/output_cr_3mu_2023-postBPix/WZZ.root output/output_cr_3mu_2023-postBPix/ZZZ.root
CR_3mu 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/TTW.root output/output_cr_3mu_2023-postBPix/TTW.root TTW TTV
CR_3mu 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/TTZhigh.root output/output_cr_3mu_2023-postBPix/TTZhigh.root TTZhigh TTV
CR_3mu 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-postBPix/TTZlow.root output/output_cr_3mu_2023-postBPix/TTZlow.root TTZlow TTV
hadd -f output/output_cr_3mu_2023-postBPix/TTV.root output/output_cr_3mu_2023-postBPix/TTW.root output/output_cr_3mu_2023-postBPix/TTZhigh.root output/output_cr_3mu_2023-postBPix/TTZlow.root
python3 Create_fake_cr3mu.py --year=2023-postBPix --directory=output/output_cr_3mu_2023-postBPix
hadd -f datacards/datacard_cr_3mu_2023-postBPix.root output/output_cr_3mu_2023-postBPix/nonprompt.root output/output_cr_3mu_2023-postBPix/Data.root output/output_cr_3mu_2023-postBPix/ZZ4L.root output/output_cr_3mu_2023-postBPix/WZ3LNu.root output/output_cr_3mu_2023-postBPix/VVV.root output/output_cr_3mu_2023-postBPix/TTV.root
python3 Draw_cr_3mu.py --year=2023-postBPix
