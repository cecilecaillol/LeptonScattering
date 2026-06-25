scram b -j 8
FinalSelection_echargemisid 2024 /eos/cms/store/group/cmst3/group/slowmuons/LeptonScattering/Chargemisid2024/EGamma.root output/output_chargemisid_2024/Data.root data_obs data_obs
./Make.sh Fit_el_CMSShape.cc
./Fit_el_CMSShape.exe 2024 output/output_chargemisid_2024/Data.root chargemisid_2024_data.root Data
python3 Compute_chargemisid.py --year=2024

