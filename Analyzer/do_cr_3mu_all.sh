sh do_cr_3mu_2016-preVFP.sh
sh do_cr_3mu_2016-postVFP.sh
sh do_cr_3mu_2017.sh
sh do_cr_3mu_2018.sh
hadd -f datacards/datacard_cr_3mu_run2.root datacards/datacard_cr_3mu_2016-preVFP.root datacards/datacard_cr_3mu_2016-postVFP.root datacards/datacard_cr_3mu_2017.root datacards/datacard_cr_3mu_2018.root
sh do_cr_3mu_2022-preEE.sh
sh do_cr_3mu_2022-postEE.sh
sh do_cr_3mu_2023-preBPix.sh
sh do_cr_3mu_2023-postBPix.sh
sh do_cr_3mu_2024.sh
sh do_cr_3mu_2025.sh
sh do_cr_3mu_2026.sh
hadd -f datacards/datacard_cr_3mu_run3.root datacards/datacard_cr_3mu_2022-preEE.root datacards/datacard_cr_3mu_2022-postEE.root datacards/datacard_cr_3mu_2023-preBPix.root datacards/datacard_cr_3mu_2023-postBPix.root datacards/datacard_cr_3mu_2024.root datacards/datacard_cr_3mu_2025.root datacards/datacard_cr_3mu_2026.root 
python3 Draw_cr_3mu.py --year=run2
python3 Draw_cr_3mu.py --year=run3
