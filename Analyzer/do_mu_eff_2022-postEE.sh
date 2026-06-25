scram b -j 8
Muon_ID_efficiency 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2022-postEE/Data.root output/output_mu_eff_2022-postEE/Muon.root Muon data_obs
Muon_ID_efficiency 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2022-postEE/DY.root output/output_mu_eff_2022-postEE/DY.root DYmumu DYmumu
python3 Draw_mu_eff.py --year=2022-postEE
