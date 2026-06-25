scram b -j 8
Muon_ID_efficiency 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2022-preEE/Data.root output/output_mu_eff_2022-preEE/Muon.root Muon data_obs
Muon_ID_efficiency 2022-preEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2022-preEE/DY.root output/output_mu_eff_2022-preEE/DY.root DYmumu DYmumu
python3 Draw_mu_eff.py --year=2022-preEE
