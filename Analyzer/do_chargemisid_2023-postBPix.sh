FinalSelection_echargemisid 2023-postBPix /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/CHARGEMISID2023-postBPix/Data.root output/output_chargemisid_2023-postBPix/Data.root data_obs data_obs
./Make.sh Fit_el_CMSShape.cc
./Fit_el_CMSShape.exe 2023-postBPix output/output_chargemisid_2023-postBPix/Data.root chargemisid_2023-postBPix_data.root Data
python3 Compute_chargemisid.py --year=2023-postBPix
