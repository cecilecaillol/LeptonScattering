scram b -j 8
Muon_ID_efficiency 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2016-preVFP/Data.root output/output_mu_eff_2016-preVFP/Muon.root Muon data_obs
Muon_ID_efficiency 2016-preVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2016-preVFP/DY.root output/output_mu_eff_2016-preVFP/DY.root DYmumu DYmumu
python3 Draw_mu_eff.py --year=2016-preVFP
