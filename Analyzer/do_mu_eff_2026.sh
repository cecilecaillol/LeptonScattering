scram b -j 8
Muon_ID_efficiency 2026 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2026/Data.root output/output_mu_eff_2026/Muon.root Muon data_obs
Muon_ID_efficiency 2026 /eos/cms/store/cmst3/user/ccaillol/LeptonScattering/MUEFF2024/DY.root output/output_mu_eff_2026/DY.root DYmumu DYmumu
python3 Draw_mu_eff.py --year=2026
