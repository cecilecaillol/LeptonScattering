scram b -j 8
Trg_efficiency 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2016-postVFP/Data.root output/output_trg_eff_2016-postVFP/JetMET.root JetMET data_obs
Trg_efficiency 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2016-postVFP/TT2L2Nu.root output/output_trg_eff_2016-postVFP/TT2L2Nu.root TT2L2Nu TT2L2Nu
Trg_efficiency 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2016-postVFP/WZ3LNu.root output/output_trg_eff_2016-postVFP/WZ3LNu.root WZ3LNu WZ3LNu
Trg_efficiency 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2016-postVFP/ZZ4L.root output/output_trg_eff_2016-postVFP/ZZ4L.root ZZ4L ZZ4L
hadd -f output/output_trg_eff_2016-postVFP/VV.root output/output_trg_eff_2016-postVFP/WZ3LNu.root output/output_trg_eff_2016-postVFP/ZZ4L.root
python3 Draw_trg_eff.py --year=2016-postVFP
