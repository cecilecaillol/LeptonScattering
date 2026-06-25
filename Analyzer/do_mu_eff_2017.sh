scram b -j 8
Muon_ID_efficiency 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2017/Data.root output/output_mu_eff_2017/Muon.root Muon data_obs
Muon_ID_efficiency 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2017/DY.root output/output_mu_eff_2017/DY.root DYmumu DYmumu
python3 Draw_mu_eff.py --year=2017
