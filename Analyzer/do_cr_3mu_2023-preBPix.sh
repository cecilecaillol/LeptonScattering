CR_3mu 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/Muon.root output/output_cr_3mu_2023-preBPix/Muon.root Muon data_obs
hadd -f output/output_cr_3mu_2023-preBPix/Data.root output/output_cr_3mu_2023-preBPix/Muon.root
CR_3mu 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/ZZ4L.root output/output_cr_3mu_2023-preBPix/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3mu_2023-preBPix/ZZ4L_tmp.root --output output/output_cr_3mu_2023-preBPix/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3mu_2023-preBPix/ZZ4L_tmp.root
CR_3mu 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/WZ3LNu.root output/output_cr_3mu_2023-preBPix/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3mu_2023-preBPix/WZ3LNu_tmp.root --output output/output_cr_3mu_2023-preBPix/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3mu_2023-preBPix/WZ3LNu_tmp.root
CR_3mu 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/WWW.root output/output_cr_3mu_2023-preBPix/WWW.root WWW VVV
CR_3mu 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/WWZ.root output/output_cr_3mu_2023-preBPix/WWZ.root WWZ VVV
CR_3mu 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/WZZ.root output/output_cr_3mu_2023-preBPix/WZZ.root WZZ VVV
CR_3mu 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/ZZZ.root output/output_cr_3mu_2023-preBPix/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3mu_2023-preBPix/VVV.root output/output_cr_3mu_2023-preBPix/WWW.root output/output_cr_3mu_2023-preBPix/WWZ.root output/output_cr_3mu_2023-preBPix/WZZ.root output/output_cr_3mu_2023-preBPix/ZZZ.root
CR_3mu 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/TTW.root output/output_cr_3mu_2023-preBPix/TTW.root TTW TTV
CR_3mu 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/TTZhigh.root output/output_cr_3mu_2023-preBPix/TTZhigh.root TTZhigh TTV
CR_3mu 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2023-preBPix/TTZlow.root output/output_cr_3mu_2023-preBPix/TTZlow.root TTZlow TTV
hadd -f output/output_cr_3mu_2023-preBPix/TTV.root output/output_cr_3mu_2023-preBPix/TTW.root output/output_cr_3mu_2023-preBPix/TTZhigh.root output/output_cr_3mu_2023-preBPix/TTZlow.root
python3 Create_fake_cr3mu.py --year=2023-preBPix --directory=output/output_cr_3mu_2023-preBPix
hadd -f datacards/datacard_cr_3mu_2023-preBPix.root output/output_cr_3mu_2023-preBPix/nonprompt.root output/output_cr_3mu_2023-preBPix/Data.root output/output_cr_3mu_2023-preBPix/ZZ4L.root output/output_cr_3mu_2023-preBPix/WZ3LNu.root output/output_cr_3mu_2023-preBPix/VVV.root output/output_cr_3mu_2023-preBPix/TTV.root
python3 Draw_cr_3mu.py --year=2023-preBPix
