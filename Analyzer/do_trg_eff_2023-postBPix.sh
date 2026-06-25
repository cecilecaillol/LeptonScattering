scram b -j 8
Trg_efficiency 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2023-postBPix/Data.root output/output_trg_eff_2023-postBPix/JetMET.root JetMET data_obs
Trg_efficiency 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2023-postBPix/TT2L2Nu.root output/output_trg_eff_2023-postBPix/TT2L2Nu.root TT2L2Nu TT2L2Nu
Trg_efficiency 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2023-postBPix/WZ3LNu.root output/output_trg_eff_2023-postBPix/WZ3LNu.root WZ3LNu WZ3LNu
Trg_efficiency 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/TRGEFF2023-postBPix/ZZ4L.root output/output_trg_eff_2023-postBPix/ZZ4L.root ZZ4L ZZ4L
hadd -f output/output_trg_eff_2023-postBPix/VV.root output/output_trg_eff_2023-postBPix/WZ3LNu.root output/output_trg_eff_2023-postBPix/ZZ4L.root
python3 Draw_trg_eff.py --year=2023-postBPix
