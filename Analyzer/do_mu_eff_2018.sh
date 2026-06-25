scram b -j 8
Muon_ID_efficiency 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2018/Data.root output/output_mu_eff_2018/Muon.root Muon data_obs
Muon_ID_efficiency 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2018/DY.root output/output_mu_eff_2018/DY.root DYmumu DYmumu
python3 Draw_mu_eff.py --year=2018
