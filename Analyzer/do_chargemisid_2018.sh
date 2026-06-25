FinalSelection_echargemisid 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2018/Data.root output/output_chargemisid_2018/Data.root data_obs data_obs
./Make.sh Fit_el_CMSShape.cc
./Fit_el_CMSShape.exe 2018 output/output_chargemisid_2018/Data.root chargemisid_2018_data.root Data
python3 Compute_chargemisid.py --year=2018
