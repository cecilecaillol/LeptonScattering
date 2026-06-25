FinalSelection_echargemisid 2016-postVFP /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2016-postVFP/Data.root output/output_chargemisid_2016-postVFP/Data.root data_obs data_obs
./Make.sh Fit_el_CMSShape.cc
./Fit_el_CMSShape.exe 2016-postVFP output/output_chargemisid_2016-postVFP/Data.root chargemisid_2016-postVFP_data.root Data
python3 Compute_chargemisid.py --year=2016-postVFP
