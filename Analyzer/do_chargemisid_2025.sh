FinalSelection_echargemisid 2025 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2025/Data.root output/output_chargemisid_2025/Data.root data_obs data_obs
./Make.sh Fit_el_CMSShape.cc
./Fit_el_CMSShape.exe 2025 output/output_chargemisid_2025/Data.root chargemisid_2025_data.root Data
python3 Compute_chargemisid.py --year=2025
