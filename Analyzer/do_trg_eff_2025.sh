scram b -j 8
Trg_efficiency 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2025/Data.root output/output_trg_eff_2025/JetMET.root JetMET data_obs
Trg_efficiency 2025 /eos/cms/store/cmst3/user/ccaillol/LeptonScattering/TRGEFF2024/TT2L2Nu.root output/output_trg_eff_2025/TT2L2Nu.root TT2L2Nu TT2L2Nu
Trg_efficiency 2025 /eos/cms/store/cmst3/user/ccaillol/LeptonScattering/TRGEFF2024/WZ3LNu.root output/output_trg_eff_2025/WZ3LNu.root WZ3LNu WZ3LNu
Trg_efficiency 2025 /eos/cms/store/cmst3/user/ccaillol/LeptonScattering/TRGEFF2024/ZZ4L.root output/output_trg_eff_2025/ZZ4L.root ZZ4L ZZ4L
hadd -f output/output_trg_eff_2025/VV.root output/output_trg_eff_2025/WZ3LNu.root output/output_trg_eff_2025/ZZ4L.root
python3 Draw_trg_eff.py --year=2025
