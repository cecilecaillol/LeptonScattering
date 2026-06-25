FinalSelection_echargemisid 2022-postEE /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2022-postEE/Data.root output/output_chargemisid_2022-postEE/Data.root data_obs data_obs
./Make.sh Fit_el_CMSShape.cc
./Fit_el_CMSShape.exe 2022-postEE output/output_chargemisid_2022-postEE/Data.root chargemisid_2022-postEE_data.root Data
python3 Compute_chargemisid.py --year=2022-postEE
