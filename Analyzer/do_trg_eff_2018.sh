scram b -j 8
Trg_efficiency 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2018/Data.root output/output_trg_eff_2018/JetMET.root JetMET data_obs
Trg_efficiency 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2018/TT2L2Nu.root output/output_trg_eff_2018/TT2L2Nu.root TT2L2Nu TT2L2Nu
Trg_efficiency 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2018/WZ3LNu.root output/output_trg_eff_2018/WZ3LNu.root WZ3LNu WZ3LNu
Trg_efficiency 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2018/ZZ4L.root output/output_trg_eff_2018/ZZ4L.root ZZ4L ZZ4L
hadd -f output/output_trg_eff_2018/VV.root output/output_trg_eff_2018/WZ3LNu.root output/output_trg_eff_2018/ZZ4L.root
python3 Draw_trg_eff.py --year=2018
