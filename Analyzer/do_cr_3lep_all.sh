sh do_cr_3lep_2016-preVFP.sh
sh do_cr_3lep_2016-postVFP.sh
sh do_cr_3lep_2017.sh
sh do_cr_3lep_2018.sh
hadd -f datacards/datacard_cr_3lep_run2.root datacards/datacard_cr_3lep_2016-preVFP.root datacards/datacard_cr_3lep_2016-postVFP.root datacards/datacard_cr_3lep_2017.root datacards/datacard_cr_3lep_2018.root
python3 Draw_cr3lep.py --year=run2
python3 Derive_ZG_correction.py --year=run2

sh do_cr_3lep_2022-preEE.sh
sh do_cr_3lep_2022-postEE.sh
sh do_cr_3lep_2023-preBPix.sh
sh do_cr_3lep_2023-postBPix.sh
sh do_cr_3lep_2024.sh
sh do_cr_3lep_2025.sh
sh do_cr_3lep_2026.sh
hadd -f datacards/datacard_cr_3lep_run3.root datacards/datacard_cr_3lep_2022-preEE.root datacards/datacard_cr_3lep_2022-postEE.root datacards/datacard_cr_3lep_2023-preBPix.root datacards/datacard_cr_3lep_2023-postBPix.root datacards/datacard_cr_3lep_2024.root datacards/datacard_cr_3lep_2025.root datacards/datacard_cr_3lep_2026.root

python3 Draw_cr3lep.py --year=run3
python3 Derive_ZG_correction.py --year=run3
