FinalSelection_echargemisid 2017 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2017/Data.root output/output_chargemisid_2017/Data.root data_obs data_obs
./Make.sh Fit_el_CMSShape.cc
./Fit_el_CMSShape.exe 2017 output/output_chargemisid_2017/Data.root chargemisid_2017_data.root Data
python3 Compute_chargemisid.py --year=2017
