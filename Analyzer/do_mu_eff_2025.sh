scram b -j 8
Muon_ID_efficiency 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2025/Data.root output/output_mu_eff_2025/Muon.root Muon data_obs
Muon_ID_efficiency 2025 /eos/cms/store/cmst3/user/ccaillol/LeptonScattering/MUEFF2024/DY.root output/output_mu_eff_2025/DY.root DYmumu DYmumu
python3 Draw_mu_eff.py --year=2025
