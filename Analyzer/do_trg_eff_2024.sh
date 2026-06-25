scram b -j 8
Trg_efficiency 2024 /eos/cms/store/cmst3/user/ccaillol/LeptonScattering/TRGEFF2024/JetMET.root output/output_trg_eff_2024/JetMET.root JetMET data_obs
Trg_efficiency 2024 /eos/cms/store/cmst3/user/ccaillol/LeptonScattering/TRGEFF2024/TT2L2Nu.root output/output_trg_eff_2024/TT2L2Nu.root TT2L2Nu TT2L2Nu
Trg_efficiency 2024 /eos/cms/store/cmst3/user/ccaillol/LeptonScattering/TRGEFF2024/WZ3LNu.root output/output_trg_eff_2024/WZ3LNu.root WZ3LNu WZ3LNu
Trg_efficiency 2024 /eos/cms/store/cmst3/user/ccaillol/LeptonScattering/TRGEFF2024/ZZ4L.root output/output_trg_eff_2024/ZZ4L.root ZZ4L ZZ4L
hadd -f output/output_trg_eff_2024/VV.root output/output_trg_eff_2024/WZ3LNu.root output/output_trg_eff_2024/ZZ4L.root
python3 Draw_trg_eff.py --year=2024
