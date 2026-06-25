scram b -j 8
Muon_ID_efficiency 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2016-postVFP/Data.root output/output_mu_eff_2016-postVFP/Muon.root Muon data_obs
Muon_ID_efficiency 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2016-postVFP/DY.root output/output_mu_eff_2016-postVFP/DY.root DYmumu DYmumu
python3 Draw_mu_eff.py --year=2016-postVFP
