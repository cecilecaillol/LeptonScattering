CR_3mu 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2025/Muon.root output/output_cr_3mu_2025/Muon.root Muon data_obs
hadd -f output/output_cr_3mu_2025/Data.root output/output_cr_3mu_2025/Muon.root
CR_3mu 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/ZZ4L.root output/output_cr_3mu_2025/ZZ4L_tmp.root ZZ4L ZZ4L
python3 add_thunc.py --input output/output_cr_3mu_2025/ZZ4L_tmp.root --output output/output_cr_3mu_2025/ZZ4L.root --nominal ZZ4L --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3mu_2025/ZZ4L_tmp.root
CR_3mu 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/WZ3LNu.root output/output_cr_3mu_2025/WZ3LNu_tmp.root WZ3LNu WZ3LNu
python3 add_thunc.py --input output/output_cr_3mu_2025/WZ3LNu_tmp.root --output output/output_cr_3mu_2025/WZ3LNu.root --nominal WZ3LNu --pdf-prefix pdf_  --scale-prefix scale_ --pdf-name pdf_qq --scale-name QCDscale_VV
rm output/output_cr_3mu_2025/WZ3LNu_tmp.root
CR_3mu 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/WWW.root output/output_cr_3mu_2025/WWW.root WWW VVV
CR_3mu 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/WWZ.root output/output_cr_3mu_2025/WWZ.root WWZ VVV
CR_3mu 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/WZZ.root output/output_cr_3mu_2025/WZZ.root WZZ VVV
CR_3mu 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/ZZZ.root output/output_cr_3mu_2025/ZZZ.root ZZZ VVV
hadd -f output/output_cr_3mu_2025/VVV.root output/output_cr_3mu_2025/WWW.root output/output_cr_3mu_2025/WWZ.root output/output_cr_3mu_2025/WZZ.root output/output_cr_3mu_2025/ZZZ.root
CR_3mu 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/TTW.root output/output_cr_3mu_2025/TTW.root TTW TTV
CR_3mu 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/TTZhigh.root output/output_cr_3mu_2025/TTZhigh.root TTZhigh TTV
CR_3mu 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/SSMM2024/TTZlow.root output/output_cr_3mu_2025/TTZlow.root TTZlow TTV
hadd -f output/output_cr_3mu_2025/TTV.root output/output_cr_3mu_2025/TTW.root output/output_cr_3mu_2025/TTZhigh.root output/output_cr_3mu_2025/TTZlow.root
python3 Create_fake_cr3mu.py --year=2025 --directory=output/output_cr_3mu_2025
hadd -f datacards/datacard_cr_3mu_2025.root output/output_cr_3mu_2025/nonprompt.root output/output_cr_3mu_2025/Data.root output/output_cr_3mu_2025/ZZ4L.root output/output_cr_3mu_2025/WZ3LNu.root output/output_cr_3mu_2025/VVV.root output/output_cr_3mu_2025/TTV.root
python3 Draw_cr_3mu.py --year=2025
