scram b -j 8
Muon_ID_efficiency 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2023-preBPix/Data.root output/output_mu_eff_2023-preBPix/Muon.root Muon data_obs
Muon_ID_efficiency 2023-preBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/MUEFF2023-preBPix/DY.root output/output_mu_eff_2023-preBPix/DY.root DYmumu DYmumu
python3 Draw_mu_eff.py --year=2023-preBPix
